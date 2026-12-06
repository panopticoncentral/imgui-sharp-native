using System.Reflection;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Text;
using SdlSharp.ImGui;
using static SdlSharp.ImGui.Native;

unsafe class Program
{
    static int checks;
    static bool clipboardCalled;
    static nuint trackedFontData;
    static bool trackedFontFreed;
    static delegate* unmanaged[Cdecl]<nuint, void*, void*> originalAlloc;
    static delegate* unmanaged[Cdecl]<void*, void*, void> originalFree;
    static void* allocatorData;

    static void Check(bool condition, string message)
    {
        if (!condition) throw new Exception(message);
        ++checks;
    }
    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    static void SetClipboard(IGSharp_Context* context, byte* text)
    {
        clipboardCalled = context != null && Marshal.PtrToStringUTF8((nint)text) == "héllo 🌍";
    }
    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    static void* Allocate(nuint size, void* data) => originalAlloc(size, allocatorData);
    [UnmanagedCallersOnly(CallConvs = [typeof(CallConvCdecl)])]
    static void Free(void* pointer, void* data)
    {
        if (trackedFontData != 0 && (nuint)pointer == trackedFontData) trackedFontFreed = true;
        originalFree(pointer, allocatorData);
    }
    static void Main(string[] args)
    {
        if (args.Length != 2) throw new ArgumentException("Usage: PInvokeTests <absolute native library path> <font.ttf>");
        nint library = NativeLibrary.Load(Path.GetFullPath(args[0]));
        NativeLibrary.SetDllImportResolver(typeof(Program).Assembly,
            (name, assembly, path) => name == "imgui_sharp" ? library : 0);
        // Every declaration must resolve in the real shared library, including backends.
        foreach (var method in typeof(Native).GetMethods(BindingFlags.Public | BindingFlags.Static))
        {
            var import = method.GetCustomAttribute<LibraryImportAttribute>();
            if (import != null) Check(NativeLibrary.TryGetExport(library, import.EntryPoint ?? method.Name, out _), method.Name + " export");
        }
        ValidateAbi(); // ABI schema plus every struct size, alignment and field offset.
        Check(IGSharp_GetStructSize("unknown\0"u8) == nuint.MaxValue, "Unknown layout type");
        Check(IGSharp_GetFieldOffset("IGSharp_IO\0"u8, "unknown\0"u8) == nuint.MaxValue, "Unknown layout field");
        Check(IGSharp_GetVersionNumber() == 19300, "Upstream version");
        Check((int)DrawFlags.Closed == 1 << 9 && (int)ColorEditFlags.InputRGB == 1 << 28, "Generated enum values");
        Check(IGSharp_ColorConvertFloat4ToU32(IGSharp_ColorConvertU32ToFloat4(0x80402010)) == 0x80402010, "Vec4 by-value round trip");
        var config = IGSharp_FontConfig_Create();
        IGSharp_FontConfig_SetGlyphOffset(config, new(1.25f, -2.5f));
        var offset = IGSharp_FontConfig_GetGlyphOffset(config);
        Check(offset.X == 1.25f && offset.Y == -2.5f, "Vec2 by-value round trip");
        IGSharp_FontConfig_SetFlags(config, (int)FontFlags.NoLoadError);
        Check(IGSharp_FontConfig_GetFlags(config) == (int)FontFlags.NoLoadError, "Font config flags");
        IGSharp_FontConfig_Destroy(config);
        IGSharp_Style style = default;
        IGSharp_Style_Init(&style);
        Check(style.Alpha == 1 && style.WindowPadding.X > 0, "Independent style defaults");
        CheckStrings();
        var storage = IGSharp_Storage_Create();
        IGSharp_Storage_SetBool(storage, 1, true);
        Check(IGSharp_Storage_GetBool(storage, 1, false), "U1 bool argument/return");
        *IGSharp_Storage_GetBoolRef(storage, 1, false) = false;
        Check(!IGSharp_Storage_GetBool(storage, 1, true), "One-byte bool pointer");
        nint token = unchecked((nint)0x12345678);
        IGSharp_Storage_SetVoidPtr(storage, 2, (void*)token);
        Check((nint)IGSharp_Storage_GetVoidPtr(storage, 2) == token, "Pointer-sized payload");
        IGSharp_Storage_Destroy(storage);

        var alloc = default(delegate* unmanaged[Cdecl]<nuint, void*, void*>);
        var free = default(delegate* unmanaged[Cdecl]<void*, void*, void>);
        void* userData;
        IGSharp_GetAllocatorFunctions(&alloc, &free, &userData);
        originalAlloc = alloc; originalFree = free; allocatorData = userData;
        IGSharp_SetAllocatorFunctions(&Allocate, &Free, null);
        try { CheckContextAndFonts(File.ReadAllBytes(args[1])); }
        finally { IGSharp_SetAllocatorFunctions(originalAlloc, originalFree, allocatorData); }
        Console.WriteLine($"PASS: {checks} P/Invoke checks, {RuntimeInformation.ProcessArchitecture}; all generated layouts validated");
    }
    static void CheckStrings()
    {
        var text = IGSharp_TextBuffer_Create();
        byte[] bytes = "abcDEF"u8.ToArray(); // no terminator: the count must bound reads
        IGSharp_TextBuffer_Append(text, bytes.AsSpan(0, 3));
        Check(IGSharp_TextBuffer_Size(text) == 3, "Span length must bound native reads");
        IGSharp_TextBuffer_Append(text, ReadOnlySpan<byte>.Empty);
        Check(IGSharp_TextBuffer_Size(text) == 3, "Empty span");
        IGSharp_TextBuffer_Append(text, " é🌍"u8);
        Check(Marshal.PtrToStringUTF8((nint)IGSharp_TextBuffer_CStr(text)) == "abc é🌍", "UTF-8 byte counts");
        bool rejected = false;
        try { IGSharp_TextFilter_Create("missing-terminator"u8); }
        catch (ArgumentException) { rejected = true; }
        Check(rejected, "C-string span adapter requires a terminator");
        IGSharp_TextBuffer_Destroy(text);
    }
    static void CheckContextAndFonts(byte[] fontBytes)
    {
        var context = IGSharp_CreateContext(null);
        try
        {
            var io = IGSharp_GetIO();
            io->IniFilename = null;
            io->DisplaySize = new(640, 480);
            io->BackendFlags |= (int)BackendFlags.RendererHasTextures;
            var pio = IGSharp_GetPlatformIO();
            var previous = IGSharp_PlatformIO_GetPlatformSetClipboardTextFn(pio);
            IGSharp_PlatformIO_SetPlatformSetClipboardTextFn(pio, &SetClipboard);
            GC.Collect(); GC.WaitForPendingFinalizers();
            IGSharp_SetClipboardText("héllo 🌍\0"u8);
            Check(clipboardCalled, "Cdecl reverse P/Invoke with UTF-8");
            IGSharp_PlatformIO_SetPlatformSetClipboardTextFn(pio, previous);
            Check((nint)IGSharp_PlatformIO_GetPlatformSetClipboardTextFn(pio) == (nint)previous, "Restore callback");
            Check(IGSharp_ImplSDLGPU3_GetRenderStateDevice() == null, "Backend entry point outside render callback");
            Check(IGSharp_FontAtlas_AddFontFromFileTTF(io->Fonts, "/no/such/font.ttf\0"u8, 16, null, null) == null, "Missing font is recoverable");
            var config = IGSharp_FontConfig_Create();
            // The explicit Copy operation overrides configuration ownership.
            IGSharp_FontConfig_SetFontDataOwnedByAtlas(config, false);
            IGSharp_Font* font;
            byte[] temporary = (byte[])fontBytes.Clone();
            fixed (byte* p = temporary) font = IGSharp_FontAtlas_AddFontFromMemoryTTFCopy(io->Fonts, p, temporary.Length, 16, config, null);
            Check(font != null, "Copy font input");
            IGSharp_FontConfig_Destroy(config);
            Array.Clear(temporary);
            GC.Collect(); // copy and configuration may be discarded before lazy baking
            IGSharp_NewFrame();
            IGSharp_Begin("Interop\0"u8, null, 0);
            IGSharp_TextUnformatted("Lazy font baking: é🌍"u8);
            byte[] iniBytes = "[Window][SliceTest]\nPos=1,2\nEXTRA"u8.ToArray();
            IGSharp_LoadIniSettingsFromMemory(iniBytes.AsSpan(0, 28)); // bounded, no NUL terminator
            IGSharp_LoadIniSettingsFromMemory(iniBytes.AsSpan(0, 0));  // zero-length slice must not strlen
            int comboIdx = 0;
            bool rejectedCombo = false;
            try { IGSharp_ComboStr("Combo\0"u8, &comboIdx, "one\0two\0"u8, -1); }
            catch (ArgumentException) { rejectedCombo = true; }
            Check(rejectedCombo, "ComboStr span adapter requires double NUL terminator");
            IGSharp_ComboStr("Combo\0"u8, &comboIdx, "one\0two\0\0"u8, -1);
            IGSharp_ComboStr("EmptyCombo\0"u8, &comboIdx, "\0"u8, -1);
            nuint remaining;
            IGSharp_Font_CalcTextSizeA(font, 16, float.MaxValue, 0, "abc"u8, &remaining);
            Check(remaining == 3, "Text measurement returns a byte offset");
            nuint wrap = IGSharp_Font_CalcWordWrapPosition(font, 16, "one two three"u8, 40);
            Check(wrap > 0 && wrap <= 13, "Word wrap returns an offset");
            CheckDrawObjects();
            IGSharp_End();
            IGSharp_Render();
            Check(IGSharp_DrawData_GetValid(IGSharp_GetDrawData()), "Frame rendering through P/Invoke");

            foreach (bool transfer in new[] { false, true })
            {
                var atlas = IGSharp_FontAtlas_Create();
                void* data = IGSharp_MemAlloc((nuint)fontBytes.Length);
                fontBytes.CopyTo(new Span<byte>(data, fontBytes.Length));
                trackedFontData = (nuint)data; trackedFontFreed = false;
                config = IGSharp_FontConfig_Create();
                IGSharp_FontConfig_SetFontDataOwnedByAtlas(config, !transfer); // mode must win
                var added = transfer
                    ? IGSharp_FontAtlas_AddFontFromMemoryTTFTransfer(atlas, data, fontBytes.Length, 16, config, null)
                    : IGSharp_FontAtlas_AddFontFromMemoryTTFBorrow(atlas, data, fontBytes.Length, 16, config, null);
                Check(added != null, "Explicit font ownership operation");
                IGSharp_FontConfig_Destroy(config);
                IGSharp_FontAtlas_Destroy(atlas);
                Check(trackedFontFreed == transfer, "Font release matches explicit ownership mode");
                if (!transfer) IGSharp_MemFree(data);
                trackedFontData = 0;
            }
            // ImGui asserts on malformed font contents in Debug unless error recovery
            // is enabled. Exercise the recoverable failure path and verify ownership.
            bool previousAssert = io->ConfigErrorRecoveryEnableAssert;
            bool previousLog = io->ConfigErrorRecoveryEnableDebugLog;
            io->ConfigErrorRecoveryEnableAssert = false;
            io->ConfigErrorRecoveryEnableDebugLog = false;
            try
            {
                foreach (int invalidSize in new[] { 16, 128 })
                {
                    var atlas = IGSharp_FontAtlas_Create();
                    void* invalid = IGSharp_MemAlloc((nuint)invalidSize);
                    new Span<byte>(invalid, invalidSize).Clear();
                    trackedFontData = (nuint)invalid; trackedFontFreed = false;
                    Check(IGSharp_FontAtlas_AddFontFromMemoryTTFTransfer(atlas, invalid, invalidSize, 16, null, null) == null,
                        "Invalid transferred font returns null");
                    Check(trackedFontFreed, "Failed font transfer releases its source");
                    trackedFontData = 0;
                    IGSharp_FontAtlas_Destroy(atlas);
                }
            }
            finally
            {
                io->ConfigErrorRecoveryEnableAssert = previousAssert;
                io->ConfigErrorRecoveryEnableDebugLog = previousLog;
            }
        }
        finally { IGSharp_DestroyContext(context); }
    }
    static void CheckDrawObjects()
    {
        var texture = IGSharp_TextureData_Create();
        IGSharp_TextureData_AllocatePixels(texture, (int)TextureFormat.RGBA32, 2, 2);
        Check(IGSharp_TextureData_GetSizeInBytes(texture) == 16, "Independent texture pixels");
        IGSharp_TextureData_SetQueueUserData(texture, (void*)42);
        Check(IGSharp_TextureData_GetQueueUserData(texture) == (void*)42, "Texture queue retention field");
        var textures = IGSharp_TextureList_Create();
        IGSharp_TextureList_Add(textures, texture);
        var data = IGSharp_DrawData_Create();
        IGSharp_DrawData_SetTextures(data, textures);
        IGSharp_DrawData_SetDisplaySize(data, new(640, 480));
        IGSharp_DrawData_SetFramebufferScale(data, new(2, 2));
        IGSharp_DrawData_SetValid(data, true);
        Check(IGSharp_DrawData_GetTextures(data) == textures && IGSharp_TextureList_Get(textures, 0) == texture, "Typed texture collection");
        var list = IGSharp_DrawList_Create(IGSharp_GetDrawListSharedData());
        IGSharp_DrawList_PushClipRectFullScreen(list);
        IGSharp_TextureRef reference = new(texture);
        IGSharp_DrawList_PushTexture(list, reference);
        IGSharp_DrawList_AddImage(list, reference, new(0, 0), new(50, 50), new(0, 0), new(1, 1), uint.MaxValue);
        var cmd = IGSharp_DrawList_GetCmd(list, 0);
        IGSharp_DrawCmdInfo info;
        IGSharp_DrawCmd_GetInfo(cmd, &info);
        Check(info.Texture.Data == texture && info.Texture.ID == 0 && info.ElemCount == 6, "Deferred texture snapshot");
        const ulong textureID = 0xfedcba9876543210;
        IGSharp_TextureData_SetTexID(texture, textureID);
        Check(IGSharp_DrawCmd_GetTexID(cmd) == textureID, "64-bit texture ID survives deferred resolution");
        IGSharp_DrawList_AddImage(list, new(textureID), new(50, 50), new(100, 100), new(0, 0), new(1, 1), uint.MaxValue);
        IGSharp_DrawData_AddDrawList(data, list);
        Check(IGSharp_DrawData_GetCmdListsCount(data) == 1 && IGSharp_DrawData_GetTotalIdxCount(data) == 12, "Independent draw data");
        IGSharp_DrawData_SetTextures(data, null);
        IGSharp_DrawData_Destroy(data); // borrowed lists and textures remain alive
        IGSharp_DrawList_Destroy(list);
        IGSharp_TextureList_Destroy(textures);
        IGSharp_TextureData_SetQueueUserData(texture, null);
        IGSharp_TextureData_Destroy(texture);
    }
}
