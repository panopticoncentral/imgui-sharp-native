#include "imgui_sharp.h"
#include "imgui.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

static void Check(bool ok, const char* message)
{
    if (!ok) { std::fprintf(stderr, "%s\n", message); std::exit(1); }
}

static void DrawLine(IGSharp_DrawList* list)
{
    IGSharp_DrawList_PushClipRectFullScreen(list);
    IGSharp_DrawList_PushTexture(list, {1, nullptr});
    IGSharp_DrawList_AddLine(list, {0, 0}, {100, 100}, 0xffffffffu, 1, 0);
    Check(IGSharp_DrawList_GetVtxBufferSize(list) > 0, "Line generated no vertices");
    Check(IGSharp_DrawList_GetIdxBufferSize(list) > 0, "Line generated no indices");
}


static void ResetCallback(const ImDrawList*, const ImDrawCmd*) {}
static void LinearCallback(const ImDrawList*, const ImDrawCmd*) {}
static void NearestCallback(const ImDrawList*, const ImDrawCmd*) {}

static void CheckGeometry(ImDrawList* actual, ImDrawList* expected)
{
    Check(actual->VtxBuffer.Size == expected->VtxBuffer.Size, "Drawing upgrade: wrong vertex count");
    Check(actual->IdxBuffer.Size == expected->IdxBuffer.Size, "Drawing upgrade: wrong index count");
    Check(actual->VtxBuffer.Size > 0, "Drawing upgrade: no geometry");
    Check(std::memcmp(actual->VtxBuffer.Data, expected->VtxBuffer.Data,
        actual->VtxBuffer.Size * sizeof(ImDrawVert)) == 0, "Drawing upgrade: vertex/flag mismatch");
    Check(std::memcmp(actual->IdxBuffer.Data, expected->IdxBuffer.Data,
        actual->IdxBuffer.Size * sizeof(ImDrawIdx)) == 0, "Drawing upgrade: index mismatch");
}

static void CheckDrawingUpgrade()
{
    auto actual = IGSharp_DrawList_Create(IGSharp_GetDrawListSharedData());
    ImDrawList expected(ImGui::GetDrawListSharedData());
    expected._ResetForNewFrame();
    expected._SetPixelDensity(2.0f);
    Check(actual->_FringeScale == 0.5f && actual->_InvFringeScale == 2.0f,
        "Standalone list did not inherit Retina pixel density");
    IGSharp_DrawList_ResetForNewFrame(actual);
    Check(actual->_FringeScale == 0.5f, "Reset lost Retina pixel density");
    IGSharp_DrawList_SetPixelDensity(actual, 1.0f);
    Check(actual->_FringeScale == 1.0f, "Custom pixel density was ignored");
    IGSharp_DrawList_SetPixelDensity(actual, 2.0f);
    IGSharp_DrawList_PushClipRectFullScreen(actual);
    IGSharp_DrawList_PushTexture(actual, {1, nullptr});
    expected.PushClipRectFullScreen();
    expected.PushTexture((ImTextureID)1);
    const int original_flags = IGSharp_DrawList_GetFlags(actual);
    IGSharp_DrawList_PushDrawFlag(actual, IGSharp_DrawFlags_AALineEnds, true);
    Check((IGSharp_DrawList_GetFlags(actual) & IGSharp_DrawFlags_AALineEnds) != 0, "PushDrawFlag ignored flag");
    IGSharp_DrawList_PushDrawFlag(actual, IGSharp_DrawFlags_AALines, false);
    Check((IGSharp_DrawList_GetFlags(actual) & IGSharp_DrawFlags_AALines) == 0, "PushDrawFlag could not disable flag");
    IGSharp_DrawList_PopDrawFlag(actual);
    IGSharp_DrawList_PopDrawFlag(actual);
    Check(IGSharp_DrawList_GetFlags(actual) == original_flags, "PopDrawFlag lost original flags");

    const IGSharp_Vec2 a = {10, 10}, b = {80, 15}, d = {15, 90}, e = {85, 85};
    const ImVec2 ia(a.x,a.y), ib(b.x,b.y), id(d.x,d.y), ie(e.x,e.y);
    const unsigned int col = 0xffabcdef;
    const int flags = IGSharp_DrawFlags_StrokeOutside | IGSharp_DrawFlags_AALineEnds;
    IGSharp_DrawList_AddLine(actual, a, b, col, 4.5f, flags);
    expected.AddLine(ia, ib, col, 4.5f, flags);
    CheckGeometry(actual, &expected);
    IGSharp_DrawList_AddLineH(actual, 10, 80, 20, col, 3, flags);
    expected.AddLineH(10, 80, 20, col, 3, flags);
    IGSharp_DrawList_AddLineV(actual, 30, 10, 90, col, 3, flags);
    expected.AddLineV(30, 10, 90, col, 3, flags);
    CheckGeometry(actual, &expected);
    // Native signature follows the upstream thickness/flags order.
    IGSharp_DrawList_AddRect(actual, a, e, col, 0, 3.5f, flags);
    expected.AddRect(ia, ie, col, 0, 3.5f, flags);
    CheckGeometry(actual, &expected);
    IGSharp_DrawList_AddQuad(actual, a, b, e, d, col, 3.5f, flags);
    expected.AddQuad(ia, ib, ie, id, col, 3.5f, flags);
    IGSharp_DrawList_AddTriangle(actual, a, b, d, col, 3.5f, flags);
    expected.AddTriangle(ia, ib, id, col, 3.5f, flags);
    IGSharp_DrawList_AddCircle(actual, a, 10, col, 16, 3.5f, flags);
    expected.AddCircle(ia, 10, col, 16, 3.5f, flags);
    IGSharp_DrawList_AddNgon(actual, a, 10, col, 6, 3.5f, flags);
    expected.AddNgon(ia, 10, col, 6, 3.5f, flags);
    IGSharp_DrawList_AddEllipse(actual, a, b, col, 0.25f, 16, 3.5f, flags);
    expected.AddEllipse(ia, ib, col, 0.25f, 16, 3.5f, flags);
    CheckGeometry(actual, &expected);
    IGSharp_DrawList_AddBezierCubic(actual, a, b, d, e, col, 3.5f, 8, flags);
    expected.AddBezierCubic(ia, ib, id, ie, col, 3.5f, 8, flags);
    IGSharp_DrawList_AddBezierQuadratic(actual, a, b, d, col, 3.5f, 8, flags);
    expected.AddBezierQuadratic(ia, ib, id, col, 3.5f, 8, flags);
    const IGSharp_Vec2 points[] = {a,b,e,d};
    const ImVec2 ipoints[] = {ia,ib,ie,id};
    IGSharp_DrawList_AddPolyline(actual, points, 4, col, 3.5f, flags | IGSharp_DrawFlags_Closed);
    expected.AddPolyline(ipoints, 4, col, 3.5f, flags | ImDrawFlags_Closed);
    CheckGeometry(actual, &expected);
    const int fill_flags = IGSharp_DrawFlags_JoinMiter;
    IGSharp_DrawList_AddConvexPolyFilled(actual, points, 4, col, fill_flags);
    expected.AddConvexPolyFilled(ipoints, 4, col, fill_flags);
    for (int i = 0; i < 4; ++i)
    {
        IGSharp_DrawList_PathLineTo(actual, points[i]);
        expected.PathLineTo(ipoints[i]);
    }
    IGSharp_DrawList_PathFillConvex(actual, col, fill_flags);
    expected.PathFillConvex(col, fill_flags);
    for (int i = 0; i < 4; ++i)
    {
        IGSharp_DrawList_PathLineTo(actual, points[i]);
        expected.PathLineTo(ipoints[i]);
    }
    IGSharp_DrawList_PathStroke(actual, col, 3.5f, flags | IGSharp_DrawFlags_Closed);
    expected.PathStroke(col, 3.5f, flags | ImDrawFlags_Closed);
    CheckGeometry(actual, &expected);

    auto sharp_pio = IGSharp_GetPlatformIO();
    IGSharp_PlatformIO_SetDrawCallbackResetRenderState(sharp_pio, (IGSharp_DrawCallback)ResetCallback);
    IGSharp_PlatformIO_SetDrawCallbackSetSamplerLinear(sharp_pio, (IGSharp_DrawCallback)LinearCallback);
    IGSharp_PlatformIO_SetDrawCallbackSetSamplerNearest(sharp_pio, (IGSharp_DrawCallback)NearestCallback);
    Check(IGSharp_PlatformIO_GetDrawCallbackResetRenderState(sharp_pio) == (IGSharp_DrawCallback)ResetCallback, "Reset callback missing");
    Check(IGSharp_PlatformIO_GetDrawCallbackSetSamplerLinear(sharp_pio) == (IGSharp_DrawCallback)LinearCallback, "Linear callback missing");
    Check(IGSharp_PlatformIO_GetDrawCallbackSetSamplerNearest(sharp_pio) == (IGSharp_DrawCallback)NearestCallback, "Nearest callback missing");
    Check(IGSharp_PlatformIO_GetDrawCallbackSetSamplerFromTex(sharp_pio) == nullptr, "Unsupported callback should be NULL");
    IGSharp_DrawList_AddCallback(actual, IGSharp_PlatformIO_GetDrawCallbackResetRenderState(sharp_pio), nullptr, 0);
    Check(actual->CmdBuffer[actual->CmdBuffer.Size-2].UserCallback == ResetCallback,
        "Backend reset callback was not preserved");
    IGSharp_DrawList_Destroy(actual);
}

static void CheckWidgetUpgrade()
{
    auto pio = IGSharp_GetPlatformIO();
    IGSharp_PlatformIO_SetPlatformSessionDate(pio, 20261017);
    Check(IGSharp_PlatformIO_GetPlatformSessionDate(pio) == 20261017, "Session date roundtrip failed");
    auto filter = IGSharp_TextFilter_Create("");
    Check(IGSharp_TextFilter_GetInputBufSize(filter) == 256, "Wrong filter input capacity");
    std::strcpy(IGSharp_TextFilter_GetInputBuf(filter), "apple -banana");
    IGSharp_TextFilter_Build(filter);
    Check(IGSharp_TextFilter_PassFilter(filter, "apple pie", 9), "Filter did not accept match");
    Check(!IGSharp_TextFilter_PassFilter(filter, "apple banana", 12), "Filter did not exclude match");
    IGSharp_Begin("Upgrade regression", nullptr, 0);
    Check(IGSharp_OpenPopup("test", IGSharp_PopupFlags_NoReopen), "OpenPopup lost success return");
    Check(!IGSharp_OpenPopup("test", IGSharp_PopupFlags_NoReopen), "OpenPopup lost blocked return");
    Check(IGSharp_OpenPopupID(123, 0), "OpenPopupID lost success return");
    Check(!IGSharp_OpenPopupOnItemClick("no-click", IGSharp_PopupFlags_MouseButtonRight), "OpenPopupOnItemClick ignored input state");
    IGSharp_SetNextItemWidth(123.0f);
    IGSharp_TextFilter_Draw(filter, "Filter");
    IGSharp_TextFilter_DrawWithHint(filter, "New filter", "search");
    IGSharp_Button("no input", {0,0});
    Check(!IGSharp_SetItemKeyOwner(IGSharp_Key_A), "Unhovered item claimed a key");
    Check(IGSharp_GetItemClickedCountWithSingleClickDelay(0, -1) == 0, "Unclicked item reported click");
    IGSharp_End();
    IGSharp_TextFilter_Destroy(filter);
    auto one = IGSharp_SelectionBasicStorage_Create();
    auto two = IGSharp_SelectionBasicStorage_Create();
    IGSharp_SelectionBasicStorage_SetItemSelected(one, 42, true);
    IGSharp_SelectionBasicStorage_Swap(one, two);
    Check(!IGSharp_SelectionBasicStorage_Contains(one, 42) && IGSharp_SelectionBasicStorage_Contains(two, 42), "Selection swap failed");
    IGSharp_SelectionBasicStorage_Destroy(one);
    IGSharp_SelectionBasicStorage_Destroy(two);
}

int main()
{
    Check(IGSharp_GetVersionNumber() == IMGUI_VERSION_NUM, "Version number export mismatch");

    IGSharp_Context* context = IGSharp_CreateContext(nullptr);
    IGSharp_IO* io = IGSharp_GetIO();
    io->DisplaySize = {640, 480};
    io->IniFilename = nullptr;
    io->DisplayFramebufferScale = {2, 2};
    io->BackendFlags |= IGSharp_BackendFlags_RendererHasTextures;
    IGSharp_NewFrame();
    CheckDrawingUpgrade();
    CheckWidgetUpgrade();
    IGSharp_DrawList* list = IGSharp_DrawList_Create(IGSharp_GetDrawListSharedData());
    Check(IGSharp_DrawList_GetCmdBufferSize(list) == 1, "New list has no initial command");
    Check((IGSharp_DrawList_GetFlags(list) & IGSharp_DrawFlags_AALines) != 0,
        "New list did not inherit anti-aliasing settings");
    DrawLine(list);
    const int vertices = IGSharp_DrawList_GetVtxBufferSize(list);
    const int indices = IGSharp_DrawList_GetIdxBufferSize(list);
    int callback_payload = 42;
    IGSharp_DrawList_AddCallback(list, (IGSharp_DrawCallback)ResetCallback, &callback_payload, sizeof(callback_payload));
    IGSharp_DrawList* clone = IGSharp_DrawList_CloneOutput(list);
    Check(IGSharp_DrawList_GetVtxBufferSize(clone) == vertices, "Clone lost geometry");
    IGSharp_DrawCmd* copied_command = IGSharp_DrawList_GetCmd(clone, IGSharp_DrawList_GetCmdBufferSize(clone) - 1);
    auto copied_payload = static_cast<int*>(IGSharp_DrawCmd_GetUserCallbackData(copied_command));
    Check(copied_payload && *copied_payload == 42, "Clone lost copied callback payload");
    auto submission = IGSharp_DrawData_Create();
    IGSharp_DrawData_AddDrawList(submission, clone);
    Check(IGSharp_DrawData_GetTotalVtxCount(submission) == vertices, "Clone could not be submitted");
    IGSharp_DrawList_ResetForNewFrame(list);
    callback_payload = 99;
    IGSharp_DrawList_AddCallback(list, (IGSharp_DrawCallback)ResetCallback, &callback_payload, sizeof(callback_payload));
    Check(*copied_payload == 42, "Clone callback payload aliases its source");
    IGSharp_DrawData_Destroy(submission);
    IGSharp_DrawList_Destroy(clone);
    IGSharp_EndFrame();

    IGSharp_NewFrame();
    IGSharp_DrawList_ResetForNewFrame(list);
    Check(IGSharp_DrawList_GetCmdBufferSize(list) == 1, "Reset lost initial command");
    Check(IGSharp_DrawList_GetVtxBufferSize(list) == 0, "Reset kept old vertices");
    Check(IGSharp_DrawList_GetIdxBufferSize(list) == 0, "Reset kept old indices");
    DrawLine(list);
    Check(IGSharp_DrawList_GetVtxBufferSize(list) == vertices, "Geometry changed after reset");
    Check(IGSharp_DrawList_GetIdxBufferSize(list) == indices, "Indices changed after reset");
    IGSharp_DrawList_Destroy(list);
    // Out-of-bounds and null-buffer safety on indexed accessors.
    Check(IGSharp_DrawList_GetCmd(nullptr, 0) == nullptr, "DrawList_GetCmd accepted null list");
    IGSharp_DrawList* empty_list = IGSharp_DrawList_Create(nullptr);
    Check(IGSharp_DrawList_GetCmd(empty_list, -1) == nullptr, "DrawList_GetCmd accepted negative index");
    Check(IGSharp_DrawList_GetCmd(empty_list, 0) == nullptr, "DrawList_GetCmd accepted out-of-bounds index");
    IGSharp_DrawList_Destroy(empty_list);
    Check(IGSharp_PlatformIO_GetTexture(IGSharp_GetPlatformIO(), -1) == nullptr, "PlatformIO_GetTexture accepted negative index");
    Check(IGSharp_PlatformIO_GetTexture(IGSharp_GetPlatformIO(), 9999) == nullptr, "PlatformIO_GetTexture accepted out-of-bounds index");
    Check(IGSharp_FontBaked_GetGlyph(IGSharp_GetFontBaked(), -1) == nullptr, "FontBaked_GetGlyph accepted negative index");
    Check(IGSharp_FontBaked_GetGlyph(IGSharp_GetFontBaked(), 999999) == nullptr, "FontBaked_GetGlyph accepted out-of-bounds index");
    IGSharp_TextureData* tex = IGSharp_TextureData_Create();
    uint16_t ux = 1, uy = 2, uw = 3, uh = 4;
    IGSharp_TextureData_GetUpdate(tex, 0, &ux, &uy, &uw, &uh);
    Check(ux == 0 && uy == 0 && uw == 0 && uh == 0, "TextureData_GetUpdate did not zero out-of-bounds rect");
    IGSharp_TextureData_Destroy(tex);
    // LoadIniSettingsFromMemory must respect explicit byte length, including zero-length slices.
    const char unterminated_ini[] = "[Window][Bounds]\nPos=12,34\nSize=100,200\nTRAILING_GARBAGE";
    IGSharp_LoadIniSettingsFromMemory(unterminated_ini, 40);
    size_t saved_ini_len = 0;
    const char* saved_ini = IGSharp_SaveIniSettingsToMemory(&saved_ini_len);
    Check(saved_ini && std::strstr(saved_ini, "[Window][Bounds]") != nullptr, "LoadIniSettingsFromMemory ignored bounded buffer");
    IGSharp_LoadIniSettingsFromMemory(unterminated_ini, 0); // must NOT strlen unterminated_ini
    IGSharp_LoadIniSettingsFromMemory(nullptr, 0);
    IGSharp_EndFrame();
    IGSharp_Render();
    Check(IGSharp_DrawData_GetFrameCount(IGSharp_GetDrawData()) == IGSharp_GetFrameCount(), "Draw data frame count mismatch");
    IGSharp_DestroyContext(context);

    IGSharp_FontGlyphRangesBuilder* builder = IGSharp_FontGlyphRangesBuilder_Create();
    IGSharp_FontGlyphRangesBuilder_AddText(builder, "AC", 2);
    const int count = IGSharp_FontGlyphRangesBuilder_BuildRanges(builder, nullptr, 0);
    Check(count == 5, "Wrong required glyph-range size");
    Check(IGSharp_FontGlyphRangesBuilder_BuildRanges(builder, nullptr, 10) == count,
        "Null buffer with positive capacity did not return required size");
    unsigned short short_buffer[4] = {0, 0, 0, 0xbeef};
    Check(IGSharp_FontGlyphRangesBuilder_BuildRanges(builder, short_buffer, 3) == count,
        "Truncation did not return required capacity");
    Check(short_buffer[3] == 0xbeef, "Range copy exceeded capacity");
    unsigned short ranges[5] = {};
    Check(IGSharp_FontGlyphRangesBuilder_BuildRanges(builder, ranges, count) == count,
        "Full range copy returned wrong size");
    Check(ranges[0] == 'A' && ranges[1] == 'A' && ranges[2] == 'C' &&
        ranges[3] == 'C' && ranges[4] == 0, "Full copy is not complete terminated ranges");
    IGSharp_FontGlyphRangesBuilder_Clear(builder);
    IGSharp_FontGlyphRangesBuilder_AddRanges(builder, ranges);
    Check(IGSharp_FontGlyphRangesBuilder_GetBit(builder, 'A') &&
        !IGSharp_FontGlyphRangesBuilder_GetBit(builder, 'B') &&
        IGSharp_FontGlyphRangesBuilder_GetBit(builder, 'C'), "Range roundtrip failed");
    IGSharp_FontGlyphRangesBuilder_Destroy(builder);
}
