// dear imgui sharp

/*

Index of this file:

// [SECTION] Header mess
// [SECTION] Forward declarations and basic types
// [SECTION] Texture identifiers (ImTextureID, ImTextureRef)
// [SECTION] Dear ImGui end-user API functions
// [SECTION] Flags & Enumerations
// [SECTION] Tables API flags and structures (ImGuiTableFlags, ImGuiTableColumnFlags, ImGuiTableRowFlags, ImGuiTableBgTarget, ImGuiTableSortSpecs, ImGuiTableColumnSortSpecs)
// [SECTION] Helpers: Debug log, memory allocations macros, ImVector<>
// [SECTION] ImGuiStyle
// [SECTION] ImGuiIO
// [SECTION] Misc data structures (ImGuiInputTextCallbackData, ImGuiSizeCallbackData, ImGuiPayload)
// [SECTION] Helpers (ImGuiOnceUponAFrame, ImGuiTextFilter, ImGuiTextBuffer, ImGuiStorage, ImGuiListClipper, Math Operators, ImColor)
// [SECTION] Multi-Select API flags and structures (ImGuiMultiSelectFlags, ImGuiSelectionRequestType, ImGuiSelectionRequest, ImGuiMultiSelectIO, ImGuiSelectionBasicStorage)
// [SECTION] Drawing API (ImDrawCmd, ImDrawIdx, ImDrawVert, ImDrawChannel, ImDrawListSplitter, ImDrawListFlags, ImDrawList, ImDrawData)
// [SECTION] Texture API (ImTextureFormat, ImTextureStatus, ImTextureRect, ImTextureData)
// [SECTION] Font API (ImFontConfig, ImFontGlyph, ImFontAtlasFlags, ImFontAtlas, ImFontGlyphRangesBuilder, ImFont)
// [SECTION] Viewports
// [SECTION] Platform Dependent Interfaces
// [SECTION] Obsolete functions and types

*/

#pragma once

//-----------------------------------------------------------------------------
// [SECTION] Header mess
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif

#ifdef _WIN32
#define IGSHARP_CALL __cdecl
#else
#define IGSHARP_CALL
#endif

// Export macro ("extern \"C\"" is C++-only; plain C consumers get plain extern)
#if defined(__cplusplus)
    #define IGSHARP_EXTERN extern "C"
#else
    #define IGSHARP_EXTERN extern
#endif
#if defined(_WIN32)
    #if defined(IMGUI_SHARP_EXPORT)
        #define IGSHARP_API IGSHARP_EXTERN __declspec(dllexport)
    #else
        #define IGSHARP_API IGSHARP_EXTERN __declspec(dllimport)
    #endif
#else
    #if defined(IMGUI_SHARP_EXPORT)
        #define IGSHARP_API IGSHARP_EXTERN __attribute__((visibility("default")))
    #else
        #define IGSHARP_API IGSHARP_EXTERN
    #endif
#endif



#define IGSHARP_ABI_VERSION 1
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetAbiVersion(void);
IGSHARP_API const char* IGSHARP_CALL IGSharp_GetAbiSchemaHash(void);
IGSHARP_API size_t IGSHARP_CALL IGSharp_GetStructSize(const char* type_name);
IGSHARP_API size_t IGSHARP_CALL IGSharp_GetStructAlignment(const char* type_name);
IGSHARP_API size_t IGSHARP_CALL IGSharp_GetFieldOffset(const char* type_name, const char* field_name);

//-----------------------------------------------------------------------------
// [SECTION] Forward declarations and basic types
//-----------------------------------------------------------------------------

// Forward declarations: POD mirror structs defined later in this file
typedef struct IGSharp_IO              IGSharp_IO;              // mirror of ImGuiIO
typedef struct IGSharp_Style           IGSharp_Style;           // mirror of ImGuiStyle
typedef struct IGSharp_PlatformImeData IGSharp_PlatformImeData; // mirror of ImGuiPlatformImeData

// Opaque handle types (order mirrors the imgui.h forward declarations). Each stands for the
// Dear ImGui type of the same name: inside the library build the handles alias the real C++
// types; consumers see distinct incomplete structs so handles are compile-time type-checked
// instead of interchangeable void*. ABI-wise every handle is a plain pointer.
#if defined(IMGUI_SHARP_EXPORT) && defined(__cplusplus)
struct ImDrawCmd;                     struct ImDrawData;                struct ImDrawList;
struct ImDrawListSharedData;          struct ImDrawListSplitter;        struct ImFont;
struct ImFontAtlas;                   struct ImFontBaked;               struct ImFontConfig;
struct ImFontGlyph;                   struct ImFontGlyphRangesBuilder;  struct ImFontLoader;
struct ImTextureData;                 struct ImGuiContext;              struct ImGuiInputTextCallbackData;
struct ImGuiListClipper;              struct ImGuiMultiSelectIO;        struct ImGuiOnceUponAFrame;
struct ImGuiPayload;                  struct ImGuiPlatformIO;           struct ImGuiSelectionBasicStorage;
struct ImGuiSelectionExternalStorage; struct ImGuiSelectionRequest;     struct ImGuiSizeCallbackData;
struct ImGuiStorage;                  struct ImGuiTableColumnSortSpecs; struct ImGuiTableSortSpecs;
struct ImGuiTextBuffer;               struct ImGuiTextFilter;           struct ImGuiViewport;
template<typename T> struct ImVector;
typedef ImVector<ImTextureData*> IGSharp_TextureList;
typedef ImDrawCmd                     IGSharp_DrawCmd;
typedef ImDrawData                    IGSharp_DrawData;
typedef ImDrawList                    IGSharp_DrawList;
typedef ImDrawListSharedData          IGSharp_DrawListSharedData;
typedef ImDrawListSplitter            IGSharp_DrawListSplitter;
typedef ImFont                        IGSharp_Font;
typedef ImFontAtlas                   IGSharp_FontAtlas;
typedef ImFontBaked                   IGSharp_FontBaked;
typedef ImFontConfig                  IGSharp_FontConfig;
typedef ImFontGlyph                   IGSharp_FontGlyph;
typedef ImFontGlyphRangesBuilder      IGSharp_FontGlyphRangesBuilder;
typedef ImFontLoader                  IGSharp_FontLoader;
typedef ImTextureData                 IGSharp_TextureData;
typedef ImGuiContext                  IGSharp_Context;
typedef ImGuiInputTextCallbackData    IGSharp_InputTextCallbackData;
typedef ImGuiListClipper              IGSharp_ListClipper;
typedef ImGuiMultiSelectIO            IGSharp_MultiSelectIO;
typedef ImGuiOnceUponAFrame           IGSharp_OnceUponAFrame;
typedef ImGuiPayload                  IGSharp_Payload;
typedef ImGuiPlatformIO               IGSharp_PlatformIO;
typedef ImGuiSelectionBasicStorage    IGSharp_SelectionBasicStorage;
typedef ImGuiSelectionExternalStorage IGSharp_SelectionExternalStorage;
typedef ImGuiSelectionRequest         IGSharp_SelectionRequest;
typedef ImGuiSizeCallbackData         IGSharp_SizeCallbackData;
typedef ImGuiStorage                  IGSharp_Storage;
typedef ImGuiTableColumnSortSpecs     IGSharp_TableColumnSortSpecs;
typedef ImGuiTableSortSpecs           IGSharp_TableSortSpecs;
typedef ImGuiTextBuffer               IGSharp_TextBuffer;
typedef ImGuiTextFilter               IGSharp_TextFilter;
typedef ImGuiViewport                 IGSharp_Viewport;
#else
typedef struct IGSharp_TextureList IGSharp_TextureList;
typedef struct IGSharp_DrawCmd                  IGSharp_DrawCmd;
typedef struct IGSharp_DrawData                 IGSharp_DrawData;
typedef struct IGSharp_DrawList                 IGSharp_DrawList;
typedef struct IGSharp_DrawListSharedData       IGSharp_DrawListSharedData;
typedef struct IGSharp_DrawListSplitter         IGSharp_DrawListSplitter;
typedef struct IGSharp_Font                     IGSharp_Font;
typedef struct IGSharp_FontAtlas                IGSharp_FontAtlas;
typedef struct IGSharp_FontBaked                IGSharp_FontBaked;
typedef struct IGSharp_FontConfig               IGSharp_FontConfig;
typedef struct IGSharp_FontGlyph                IGSharp_FontGlyph;
typedef struct IGSharp_FontGlyphRangesBuilder   IGSharp_FontGlyphRangesBuilder;
typedef struct IGSharp_FontLoader               IGSharp_FontLoader;
typedef struct IGSharp_TextureData              IGSharp_TextureData;
typedef struct IGSharp_Context                  IGSharp_Context;
typedef struct IGSharp_InputTextCallbackData    IGSharp_InputTextCallbackData;
typedef struct IGSharp_ListClipper              IGSharp_ListClipper;
typedef struct IGSharp_MultiSelectIO            IGSharp_MultiSelectIO;
typedef struct IGSharp_OnceUponAFrame           IGSharp_OnceUponAFrame;
typedef struct IGSharp_Payload                  IGSharp_Payload;
typedef struct IGSharp_PlatformIO               IGSharp_PlatformIO;
typedef struct IGSharp_SelectionBasicStorage    IGSharp_SelectionBasicStorage;
typedef struct IGSharp_SelectionExternalStorage IGSharp_SelectionExternalStorage;
typedef struct IGSharp_SelectionRequest         IGSharp_SelectionRequest;
typedef struct IGSharp_SizeCallbackData         IGSharp_SizeCallbackData;
typedef struct IGSharp_Storage                  IGSharp_Storage;
typedef struct IGSharp_TableColumnSortSpecs     IGSharp_TableColumnSortSpecs;
typedef struct IGSharp_TableSortSpecs           IGSharp_TableSortSpecs;
typedef struct IGSharp_TextBuffer               IGSharp_TextBuffer;
typedef struct IGSharp_TextFilter               IGSharp_TextFilter;
typedef struct IGSharp_Viewport                 IGSharp_Viewport;
#endif

// Interop contract (ABI 1):
// - All functions and callbacks use cdecl. bool is one byte; bindings must use U1
//   marshalling for by-value bools (or byte at an unmanaged callback boundary).
// - char strings are UTF-8. C strings include a NUL. Pointer/length text ranges
//   exclude a terminator; NULL is accepted only when length is zero. Lengths and
//   returned text offsets count UTF-8 bytes, never UTF-16 characters.
// - Create/Destroy pairs own objects. Get* handles, returned strings, buffer data
//   and callback data are borrowed unless explicitly documented otherwise.
// - Borrowed frame views expire at NewFrame/context destruction. Container data
//   and storage references may be invalidated by any mutation/reallocation.
// - Do not let managed exceptions escape callbacks. Keep callback state and all
//   retained pointers alive until the native registration is removed and queued
//   callbacks finish. Context-affine objects must be released on their owner thread.
// - Font data passed to Borrow and GlyphRanges must outlive the font. Copy owns
//   an independent font-data copy. Transfer consumes ImGui-allocated data even
//   on failure. These modes override FontDataOwnedByAtlas in font_cfg.
// - The config itself is copied by AddFont*. GlyphExcludeRanges is also copied;
//   GlyphRanges is retained. Missing font files return NULL instead of asserting.
// - Validate the ABI version/schema and mirrored sizes/alignments/field offsets
//   before accessing IO/Style. Do not marshal pointer-only mirrors by value.

// Callback typedefs
typedef int32_t   (IGSHARP_CALL *IGSharp_InputTextCallback)(IGSharp_InputTextCallbackData* data); // use IGSharp_InputTextCallbackData_* accessors
typedef void  (IGSHARP_CALL *IGSharp_SizeCallback)(IGSharp_SizeCallbackData* data);           // use IGSharp_SizeCallbackData_* accessors
typedef void* (IGSHARP_CALL *IGSharp_MemAllocFunc)(size_t sz, void* user_data);
typedef void  (IGSHARP_CALL *IGSharp_MemFreeFunc)(void* ptr, void* user_data);

typedef struct {
    float x, y;
} IGSharp_Vec2;

typedef struct {
    float x, y, z, w;
} IGSharp_Vec4;

//-----------------------------------------------------------------------------
// [SECTION] Texture identifiers (ImTextureID, ImTextureRef)
//-----------------------------------------------------------------------------
// A texture reference holds either a 64-bit backend ID or a borrowed texture-data
// pointer. Set the unused member to zero. Data references preserve deferred upload.
typedef struct {
    uint64_t ID;
    IGSharp_TextureData* Data;
} IGSharp_TextureRef;

// Sentinel for "no texture" (mirror of ImTextureID_Invalid). Value pinned by a
// static_assert in imgui_sharp_layout_check.cpp.
#define IGSHARP_TEXTUREID_INVALID 0ULL

//-----------------------------------------------------------------------------
// [SECTION] Dear ImGui end-user API functions
// (Note that ImGui:: being a namespace, you can add extra ImGui:: functions in your own separate file. Please don't modify imgui source files!)
//-----------------------------------------------------------------------------

// Context creation and access
IGSHARP_API IGSharp_Context* IGSHARP_CALL IGSharp_CreateContext(IGSharp_FontAtlas* shared_font_atlas); // shared_font_atlas: ImFontAtlas* (NULL = context creates & owns its own)
IGSHARP_API void             IGSHARP_CALL IGSharp_DestroyContext(IGSharp_Context* ctx);
IGSHARP_API IGSharp_Context* IGSHARP_CALL IGSharp_GetCurrentContext(void);
IGSHARP_API void             IGSHARP_CALL IGSharp_SetCurrentContext(IGSharp_Context* ctx);

// Main
IGSHARP_API IGSharp_IO*         IGSHARP_CALL IGSharp_GetIO(void);
IGSHARP_API IGSharp_PlatformIO* IGSHARP_CALL IGSharp_GetPlatformIO(void);
IGSHARP_API IGSharp_Style*      IGSHARP_CALL IGSharp_GetStyle(void);
IGSHARP_API void                IGSHARP_CALL IGSharp_NewFrame(void);
IGSHARP_API void                IGSHARP_CALL IGSharp_EndFrame(void);
IGSHARP_API void                IGSHARP_CALL IGSharp_Render(void);
IGSHARP_API IGSharp_DrawData*   IGSHARP_CALL IGSharp_GetDrawData(void);

// Demo, Debug, Information
IGSHARP_API void        IGSHARP_CALL IGSharp_ShowDemoWindow(bool* p_open);
IGSHARP_API void        IGSHARP_CALL IGSharp_ShowMetricsWindow(bool* p_open);
IGSHARP_API void        IGSHARP_CALL IGSharp_ShowDebugLogWindow(bool* p_open);
IGSHARP_API void        IGSHARP_CALL IGSharp_ShowIDStackToolWindow(bool* p_open);
IGSHARP_API void        IGSHARP_CALL IGSharp_ShowAboutWindow(bool* p_open);
IGSHARP_API void        IGSHARP_CALL IGSharp_ShowStyleEditor(IGSharp_Style* ref); // ref: reference style to compare/revert/save to (NULL = default style)
IGSHARP_API bool        IGSHARP_CALL IGSharp_ShowStyleSelector(const char* label);
IGSHARP_API void        IGSHARP_CALL IGSharp_ShowFontSelector(const char* label);
IGSHARP_API void        IGSHARP_CALL IGSharp_ShowUserGuide(void);
IGSHARP_API const char* IGSHARP_CALL IGSharp_GetVersion(void);
IGSHARP_API int32_t         IGSHARP_CALL IGSharp_GetVersionNumber(void);

// Styles
// dst (IGSharp_Style*, may be NULL == current style) selects which style the palette is written into.
IGSHARP_API void IGSHARP_CALL IGSharp_StyleColorsDark(IGSharp_Style* dst);
IGSHARP_API void IGSHARP_CALL IGSharp_StyleColorsLight(IGSharp_Style* dst);
IGSHARP_API void IGSHARP_CALL IGSharp_StyleColorsClassic(IGSharp_Style* dst);

// Windows
IGSHARP_API bool IGSHARP_CALL IGSharp_Begin(const char* name, bool* p_open, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_End(void);

// Child Windows
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginChild(const char* str_id, IGSharp_Vec2 size, int32_t child_flags, int32_t window_flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginChildID(uint32_t id, IGSharp_Vec2 size, int32_t child_flags, int32_t window_flags);
IGSHARP_API void IGSHARP_CALL IGSharp_EndChild(void);

// Windows Utilities
IGSHARP_API bool              IGSHARP_CALL IGSharp_IsWindowAppearing(void);
IGSHARP_API bool              IGSHARP_CALL IGSharp_IsWindowCollapsed(void);
IGSHARP_API bool              IGSHARP_CALL IGSharp_IsWindowFocused(int32_t flags);
IGSHARP_API bool              IGSHARP_CALL IGSharp_IsWindowHovered(int32_t flags);
IGSHARP_API IGSharp_DrawList* IGSHARP_CALL IGSharp_GetWindowDrawList(void);
IGSHARP_API IGSharp_Vec2      IGSHARP_CALL IGSharp_GetWindowPos(void);
IGSHARP_API IGSharp_Vec2      IGSHARP_CALL IGSharp_GetWindowSize(void);
IGSHARP_API float             IGSHARP_CALL IGSharp_GetWindowWidth(void);
IGSHARP_API float             IGSHARP_CALL IGSharp_GetWindowHeight(void);

// Window manipulation
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextWindowPos(IGSharp_Vec2 pos, int32_t cond, IGSharp_Vec2 pivot);
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextWindowSize(IGSharp_Vec2 size, int32_t cond);
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextWindowSizeConstraints(IGSharp_Vec2 size_min, IGSharp_Vec2 size_max, IGSharp_SizeCallback custom_callback, void* custom_callback_data);
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextWindowContentSize(IGSharp_Vec2 size);
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextWindowCollapsed(bool collapsed, int32_t cond);
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextWindowFocus(void);
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextWindowScroll(IGSharp_Vec2 scroll);
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextWindowBgAlpha(float alpha);
IGSHARP_API void IGSHARP_CALL IGSharp_SetWindowPos(IGSharp_Vec2 pos, int32_t cond);
IGSHARP_API void IGSHARP_CALL IGSharp_SetWindowSize(IGSharp_Vec2 size, int32_t cond);
IGSHARP_API void IGSHARP_CALL IGSharp_SetWindowCollapsed(bool collapsed, int32_t cond);
IGSHARP_API void IGSHARP_CALL IGSharp_SetWindowFocus(void);
IGSHARP_API void IGSHARP_CALL IGSharp_SetWindowPosNamed(const char* name, IGSharp_Vec2 pos, int32_t cond);
IGSHARP_API void IGSHARP_CALL IGSharp_SetWindowSizeNamed(const char* name, IGSharp_Vec2 size, int32_t cond);
IGSHARP_API void IGSHARP_CALL IGSharp_SetWindowCollapsedNamed(const char* name, bool collapsed, int32_t cond);
IGSHARP_API void IGSHARP_CALL IGSharp_SetWindowFocusNamed(const char* name);

// Windows Scrolling
IGSHARP_API float IGSHARP_CALL IGSharp_GetScrollX(void);
IGSHARP_API float IGSHARP_CALL IGSharp_GetScrollY(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetScrollX(float scroll_x);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetScrollY(float scroll_y);
IGSHARP_API float IGSHARP_CALL IGSharp_GetScrollMaxX(void);
IGSHARP_API float IGSHARP_CALL IGSharp_GetScrollMaxY(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetScrollHereX(float center_x_ratio);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetScrollHereY(float center_y_ratio);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetScrollFromPosX(float local_x, float center_x_ratio);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetScrollFromPosY(float local_y, float center_y_ratio);

// Parameters stacks (font)
IGSHARP_API void               IGSHARP_CALL IGSharp_PushFont(IGSharp_Font* font, float font_size_base_unscaled);
IGSHARP_API void               IGSHARP_CALL IGSharp_PopFont(void);
IGSHARP_API IGSharp_Font*      IGSHARP_CALL IGSharp_GetFont(void);
IGSHARP_API float              IGSHARP_CALL IGSharp_GetFontSize(void);
IGSHARP_API IGSharp_FontBaked* IGSHARP_CALL IGSharp_GetFontBaked(void);

// Parameters stacks (shared)
IGSHARP_API void IGSHARP_CALL IGSharp_PushStyleColorU32(int32_t idx, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_PushStyleColorVec4(int32_t idx, IGSharp_Vec4 col);
IGSHARP_API void IGSHARP_CALL IGSharp_PopStyleColor(int32_t count);
IGSHARP_API void IGSHARP_CALL IGSharp_PushStyleVarFloat(int32_t idx, float val);
IGSHARP_API void IGSHARP_CALL IGSharp_PushStyleVarVec2(int32_t idx, IGSharp_Vec2 val);
IGSHARP_API void IGSHARP_CALL IGSharp_PushStyleVarX(int32_t idx, float val_x);
IGSHARP_API void IGSHARP_CALL IGSharp_PushStyleVarY(int32_t idx, float val_y);
IGSHARP_API void IGSHARP_CALL IGSharp_PopStyleVar(int32_t count);
IGSHARP_API void IGSHARP_CALL IGSharp_PushItemFlag(int32_t option, bool enabled);
IGSHARP_API void IGSHARP_CALL IGSharp_PopItemFlag(void);

// Parameters stacks (current window)
IGSHARP_API void  IGSHARP_CALL IGSharp_PushItemWidth(float item_width);
IGSHARP_API void  IGSHARP_CALL IGSharp_PopItemWidth(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetNextItemWidth(float item_width);
IGSHARP_API float IGSHARP_CALL IGSharp_CalcItemWidth(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_PushTextWrapPos(float wrap_local_pos_x);
IGSHARP_API void  IGSHARP_CALL IGSharp_PopTextWrapPos(void);

// Style read access
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetFontTexUvWhitePixel(void);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetColorU32(int32_t idx, float alpha_mul);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetColorU32Vec4(IGSharp_Vec4 col);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetColorU32Packed(uint32_t col, float alpha_mul);
IGSHARP_API IGSharp_Vec4 IGSHARP_CALL IGSharp_GetStyleColorVec4(int32_t idx);

// Layout cursor positioning
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetCursorScreenPos(void);
IGSHARP_API void         IGSHARP_CALL IGSharp_SetCursorScreenPos(IGSharp_Vec2 screen_pos);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetContentRegionAvail(void);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetCursorPos(void);
IGSHARP_API float        IGSHARP_CALL IGSharp_GetCursorPosX(void);
IGSHARP_API float        IGSHARP_CALL IGSharp_GetCursorPosY(void);
IGSHARP_API void         IGSHARP_CALL IGSharp_SetCursorPos(IGSharp_Vec2 local_pos);
IGSHARP_API void         IGSHARP_CALL IGSharp_SetCursorPosX(float local_x);
IGSHARP_API void         IGSHARP_CALL IGSharp_SetCursorPosY(float local_y);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetCursorStartPos(void);

// Other layout functions
IGSHARP_API void  IGSHARP_CALL IGSharp_Separator(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_SameLine(float offset_from_start_x, float spacing);
IGSHARP_API void  IGSHARP_CALL IGSharp_NewLine(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_Spacing(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_Dummy(IGSharp_Vec2 size);
IGSHARP_API void  IGSHARP_CALL IGSharp_Indent(float indent_w);
IGSHARP_API void  IGSHARP_CALL IGSharp_Unindent(float indent_w);
IGSHARP_API void  IGSHARP_CALL IGSharp_BeginGroup(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_EndGroup(void);
IGSHARP_API void  IGSHARP_CALL IGSharp_AlignTextToFramePadding(void);
IGSHARP_API float IGSHARP_CALL IGSharp_GetTextLineHeight(void);
IGSHARP_API float IGSHARP_CALL IGSharp_GetTextLineHeightWithSpacing(void);
IGSHARP_API float IGSHARP_CALL IGSharp_GetFrameHeight(void);
IGSHARP_API float IGSHARP_CALL IGSharp_GetFrameHeightWithSpacing(void);

// ID stack/scopes
IGSHARP_API void         IGSHARP_CALL IGSharp_PushIDStr(const char* str_id);
IGSHARP_API void         IGSHARP_CALL IGSharp_PushIDStrRange(const char* str_id_begin, size_t str_id_length);
IGSHARP_API void         IGSHARP_CALL IGSharp_PushIDPtr(const void* ptr_id);
IGSHARP_API void         IGSHARP_CALL IGSharp_PushIDInt(int32_t int_id);
IGSHARP_API void         IGSHARP_CALL IGSharp_PopID(void);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetIDStr(const char* str_id);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetIDStrRange(const char* str_id_begin, size_t str_id_length);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetIDPtr(const void* ptr_id);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetIDInt(int32_t int_id);

// Widgets: Text
IGSHARP_API void IGSHARP_CALL IGSharp_TextUnformatted(const char* text, size_t text_length);
IGSHARP_API void IGSHARP_CALL IGSharp_Text(const char* text);
IGSHARP_API void IGSHARP_CALL IGSharp_TextColored(IGSharp_Vec4 col, const char* text);
IGSHARP_API void IGSHARP_CALL IGSharp_TextDisabled(const char* text);
IGSHARP_API void IGSHARP_CALL IGSharp_TextWrapped(const char* text);
IGSHARP_API void IGSHARP_CALL IGSharp_LabelText(const char* label, const char* text);
IGSHARP_API void IGSHARP_CALL IGSharp_BulletText(const char* text);
IGSHARP_API void IGSHARP_CALL IGSharp_SeparatorText(const char* label);

// Widgets: Main
IGSHARP_API bool IGSHARP_CALL IGSharp_Button(const char* label, IGSharp_Vec2 size);
IGSHARP_API bool IGSHARP_CALL IGSharp_SmallButton(const char* label);
IGSHARP_API bool IGSHARP_CALL IGSharp_InvisibleButton(const char* str_id, IGSharp_Vec2 size, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_ArrowButton(const char* str_id, int32_t dir);
IGSHARP_API bool IGSHARP_CALL IGSharp_Checkbox(const char* label, bool* v);
IGSHARP_API bool IGSHARP_CALL IGSharp_CheckboxFlags(const char* label, int32_t* flags, int32_t flags_value);
IGSHARP_API bool IGSHARP_CALL IGSharp_CheckboxFlagsUInt(const char* label, uint32_t* flags, uint32_t flags_value);
IGSHARP_API bool IGSHARP_CALL IGSharp_RadioButton(const char* label, bool active);
IGSHARP_API bool IGSHARP_CALL IGSharp_RadioButtonInt(const char* label, int32_t* v, int32_t v_button);
IGSHARP_API void IGSHARP_CALL IGSharp_ProgressBar(float fraction, IGSharp_Vec2 size_arg, const char* overlay);
IGSHARP_API void IGSHARP_CALL IGSharp_Bullet(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_TextLink(const char* label);
IGSHARP_API bool IGSHARP_CALL IGSharp_TextLinkOpenURL(const char* label, const char* url);

// Widgets: Images
IGSHARP_API void IGSHARP_CALL IGSharp_Image(IGSharp_TextureRef texture, IGSharp_Vec2 image_size, IGSharp_Vec2 uv0, IGSharp_Vec2 uv1);
IGSHARP_API void IGSHARP_CALL IGSharp_ImageWithBg(IGSharp_TextureRef texture, IGSharp_Vec2 image_size, IGSharp_Vec2 uv0, IGSharp_Vec2 uv1, IGSharp_Vec4 bg_col, IGSharp_Vec4 tint_col);
IGSHARP_API bool IGSHARP_CALL IGSharp_ImageButton(const char* str_id, IGSharp_TextureRef texture, IGSharp_Vec2 image_size, IGSharp_Vec2 uv0, IGSharp_Vec2 uv1, IGSharp_Vec4 bg_col, IGSharp_Vec4 tint_col);
// ImTextureData* variants: bind an atlas/backend texture (e.g. from IGSharp_FontAtlas_GetTexData)
// while preserving the deferred ImTextureID resolution (tex_data may be NULL == no texture).

// Widgets: Combo Box (Dropdown)
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginCombo(const char* label, const char* preview_value, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_EndCombo(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_Combo(const char* label, int32_t* current_item, const char* const items[], int32_t items_count, int32_t popup_max_height_in_items);
IGSHARP_API bool IGSHARP_CALL IGSharp_ComboStr(const char* label, int32_t* current_item, const char* items_separated_by_zeros, int32_t popup_max_height_in_items);
IGSHARP_API bool IGSHARP_CALL IGSharp_ComboCallback(const char* label, int32_t* current_item, const char* (IGSHARP_CALL *getter)(void* user_data, int32_t idx), void* user_data, int32_t items_count, int32_t popup_max_height_in_items);

// Widgets: Drag Sliders
IGSHARP_API bool IGSHARP_CALL IGSharp_DragFloat(const char* label, float* v, float v_speed, float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragFloat2(const char* label, float v[2], float v_speed, float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragFloat3(const char* label, float v[3], float v_speed, float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragFloat4(const char* label, float v[4], float v_speed, float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragFloatRange2(const char* label, float* v_current_min, float* v_current_max, float v_speed, float v_min, float v_max, const char* format, const char* format_max, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragInt(const char* label, int32_t* v, float v_speed, int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragInt2(const char* label, int32_t v[2], float v_speed, int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragInt3(const char* label, int32_t v[3], float v_speed, int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragInt4(const char* label, int32_t v[4], float v_speed, int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragIntRange2(const char* label, int32_t* v_current_min, int32_t* v_current_max, float v_speed, int32_t v_min, int32_t v_max, const char* format, const char* format_max, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragScalar(const char* label, int32_t data_type, void* p_data, float v_speed, const void* p_min, const void* p_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_DragScalarN(const char* label, int32_t data_type, void* p_data, int32_t components, float v_speed, const void* p_min, const void* p_max, const char* format, int32_t flags);

// Widgets: Regular Sliders
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderFloat2(const char* label, float v[2], float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderFloat3(const char* label, float v[3], float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderFloat4(const char* label, float v[4], float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderAngle(const char* label, float* v_rad, float v_degrees_min, float v_degrees_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderInt(const char* label, int32_t* v, int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderInt2(const char* label, int32_t v[2], int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderInt3(const char* label, int32_t v[3], int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderInt4(const char* label, int32_t v[4], int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderScalar(const char* label, int32_t data_type, void* p_data, const void* p_min, const void* p_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_SliderScalarN(const char* label, int32_t data_type, void* p_data, int32_t components, const void* p_min, const void* p_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_VSliderFloat(const char* label, IGSharp_Vec2 size, float* v, float v_min, float v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_VSliderInt(const char* label, IGSharp_Vec2 size, int32_t* v, int32_t v_min, int32_t v_max, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_VSliderScalar(const char* label, IGSharp_Vec2 size, int32_t data_type, void* p_data, const void* p_min, const void* p_max, const char* format, int32_t flags);

// Widgets: Input with Keyboard
IGSHARP_API bool IGSHARP_CALL IGSharp_InputText(const char* label, char* buf, size_t buf_size, int32_t flags, IGSharp_InputTextCallback callback, void* user_data);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputTextMultiline(const char* label, char* buf, size_t buf_size, IGSharp_Vec2 size, int32_t flags, IGSharp_InputTextCallback callback, void* user_data);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputTextWithHint(const char* label, const char* hint, char* buf, size_t buf_size, int32_t flags, IGSharp_InputTextCallback callback, void* user_data);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputFloat(const char* label, float* v, float step, float step_fast, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputFloat2(const char* label, float v[2], const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputFloat3(const char* label, float v[3], const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputFloat4(const char* label, float v[4], const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputInt(const char* label, int32_t* v, int32_t step, int32_t step_fast, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputInt2(const char* label, int32_t v[2], int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputInt3(const char* label, int32_t v[3], int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputInt4(const char* label, int32_t v[4], int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputDouble(const char* label, double* v, double step, double step_fast, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputScalar(const char* label, int32_t data_type, void* p_data, const void* p_step, const void* p_step_fast, const char* format, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputScalarN(const char* label, int32_t data_type, void* p_data, int32_t components, const void* p_step, const void* p_step_fast, const char* format, int32_t flags);

// Widgets: Color Editor/Picker (tip: the ColorEdit* functions have a little color square that can be left-clicked to open a picker, and right-clicked to open an option menu.)
IGSHARP_API bool IGSHARP_CALL IGSharp_ColorEdit3(const char* label, float col[3], int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_ColorEdit4(const char* label, float col[4], int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_ColorPicker3(const char* label, float col[3], int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_ColorPicker4(const char* label, float col[4], int32_t flags, const float* ref_col);
IGSHARP_API bool IGSHARP_CALL IGSharp_ColorButton(const char* desc_id, IGSharp_Vec4 col, int32_t flags, IGSharp_Vec2 size);

// Widgets: Trees
IGSHARP_API bool  IGSHARP_CALL IGSharp_TreeNode(const char* label);
IGSHARP_API bool  IGSHARP_CALL IGSharp_TreeNodeStr(const char* str_id, const char* text);              // decorrelate id from displayed text
IGSHARP_API bool  IGSHARP_CALL IGSharp_TreeNodePtr(const void* ptr_id, const char* text);
IGSHARP_API bool  IGSHARP_CALL IGSharp_TreeNodeEx(const char* label, int32_t flags);
IGSHARP_API bool  IGSHARP_CALL IGSharp_TreeNodeExStr(const char* str_id, int32_t flags, const char* text);
IGSHARP_API bool  IGSHARP_CALL IGSharp_TreeNodeExPtr(const void* ptr_id, int32_t flags, const char* text);
IGSHARP_API void  IGSHARP_CALL IGSharp_TreePushStr(const char* str_id);
IGSHARP_API void  IGSHARP_CALL IGSharp_TreePushPtr(const void* ptr_id);
IGSHARP_API void  IGSHARP_CALL IGSharp_TreePop(void);
IGSHARP_API float IGSHARP_CALL IGSharp_GetTreeNodeToLabelSpacing(void);
IGSHARP_API bool  IGSHARP_CALL IGSharp_CollapsingHeader(const char* label, int32_t flags);
IGSHARP_API bool  IGSHARP_CALL IGSharp_CollapsingHeaderClosable(const char* label, bool* p_visible, int32_t flags);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetNextItemOpen(bool is_open, int32_t cond);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetNextItemStorageID(uint32_t storage_id);
IGSHARP_API bool  IGSHARP_CALL IGSharp_TreeNodeGetOpen(uint32_t storage_id);

// Widgets: Selectables
IGSHARP_API bool IGSHARP_CALL IGSharp_Selectable(const char* label, bool selected, int32_t flags, IGSharp_Vec2 size);
IGSHARP_API bool IGSHARP_CALL IGSharp_SelectablePtr(const char* label, bool* p_selected, int32_t flags, IGSharp_Vec2 size);

// Multi-selection system for Selectable(), Checkbox(), TreeNode() functions [BETA]
IGSHARP_API IGSharp_MultiSelectIO* IGSHARP_CALL IGSharp_BeginMultiSelect(int32_t flags, int32_t selection_size, int32_t items_count);
IGSHARP_API IGSharp_MultiSelectIO* IGSHARP_CALL IGSharp_EndMultiSelect(void);
IGSHARP_API void                   IGSHARP_CALL IGSharp_SetNextItemSelectionUserData(int64_t selection_user_data);
IGSHARP_API bool                   IGSHARP_CALL IGSharp_IsItemToggledSelection(void);

// Widgets: List Boxes
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginListBox(const char* label, IGSharp_Vec2 size);
IGSHARP_API void IGSHARP_CALL IGSharp_EndListBox(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_ListBox(const char* label, int32_t* current_item, const char* const items[], int32_t items_count, int32_t height_in_items);
IGSHARP_API bool IGSHARP_CALL IGSharp_ListBoxCallback(const char* label, int32_t* current_item, const char* (IGSHARP_CALL *getter)(void* user_data, int32_t idx), void* user_data, int32_t items_count, int32_t height_in_items);

// Widgets: Data Plotting
IGSHARP_API void IGSHARP_CALL IGSharp_PlotLines(const char* label, const float* values, int32_t values_count, int32_t values_offset, const char* overlay_text, float scale_min, float scale_max, IGSharp_Vec2 graph_size, int32_t stride);
IGSHARP_API void IGSHARP_CALL IGSharp_PlotLinesCallback(const char* label, float (IGSHARP_CALL *values_getter)(void* data, int32_t idx), void* data, int32_t values_count, int32_t values_offset, const char* overlay_text, float scale_min, float scale_max, IGSharp_Vec2 graph_size);
IGSHARP_API void IGSHARP_CALL IGSharp_PlotHistogram(const char* label, const float* values, int32_t values_count, int32_t values_offset, const char* overlay_text, float scale_min, float scale_max, IGSharp_Vec2 graph_size, int32_t stride);
IGSHARP_API void IGSHARP_CALL IGSharp_PlotHistogramCallback(const char* label, float (IGSHARP_CALL *values_getter)(void* data, int32_t idx), void* data, int32_t values_count, int32_t values_offset, const char* overlay_text, float scale_min, float scale_max, IGSharp_Vec2 graph_size);

// Widgets: Value() Helpers. Output single value in "name: value" format
IGSHARP_API void IGSHARP_CALL IGSharp_ValueBool(const char* prefix, bool b);
IGSHARP_API void IGSHARP_CALL IGSharp_ValueInt(const char* prefix, int32_t v);
IGSHARP_API void IGSHARP_CALL IGSharp_ValueUInt(const char* prefix, uint32_t v);
IGSHARP_API void IGSHARP_CALL IGSharp_ValueFloat(const char* prefix, float v, const char* float_format);

// Widgets: Menus
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginMenuBar(void);
IGSHARP_API void IGSHARP_CALL IGSharp_EndMenuBar(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginMainMenuBar(void);
IGSHARP_API void IGSHARP_CALL IGSharp_EndMainMenuBar(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginMenu(const char* label, bool enabled);
IGSHARP_API void IGSHARP_CALL IGSharp_EndMenu(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_MenuItem(const char* label, const char* shortcut, bool selected, bool enabled);
IGSHARP_API bool IGSHARP_CALL IGSharp_MenuItemPtr(const char* label, const char* shortcut, bool* p_selected, bool enabled);

// Tooltips
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginTooltip(void);
IGSHARP_API void IGSHARP_CALL IGSharp_EndTooltip(void);
IGSHARP_API void IGSHARP_CALL IGSharp_SetTooltip(const char* text);

// Tooltips: helpers for showing a tooltip when hovering an item
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginItemTooltip(void);
IGSHARP_API void IGSHARP_CALL IGSharp_SetItemTooltip(const char* text);

// Popups, Modals
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginPopup(const char* str_id, int32_t flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginPopupModal(const char* name, bool* p_open, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_EndPopup(void);

// Popups: open/close functions
IGSHARP_API bool IGSHARP_CALL IGSharp_OpenPopup(const char* str_id, int32_t popup_flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_OpenPopupID(uint32_t id, int32_t popup_flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_OpenPopupOnItemClick(const char* str_id, int32_t popup_flags);
IGSHARP_API void IGSHARP_CALL IGSharp_CloseCurrentPopup(void);

// Popups: Open+Begin popup combined functions helpers to create context menus.
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginPopupContextItem(const char* str_id, int32_t popup_flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginPopupContextWindow(const char* str_id, int32_t popup_flags);
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginPopupContextVoid(const char* str_id, int32_t popup_flags);

// Popups: query functions
IGSHARP_API bool IGSHARP_CALL IGSharp_IsPopupOpen(const char* str_id, int32_t flags);

// Tables
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginTable(const char* str_id, int32_t columns, int32_t flags, IGSharp_Vec2 outer_size, float inner_width);
IGSHARP_API void IGSHARP_CALL IGSharp_EndTable(void);
IGSHARP_API void IGSHARP_CALL IGSharp_TableNextRow(int32_t row_flags, float min_row_height);
IGSHARP_API bool IGSHARP_CALL IGSharp_TableNextColumn(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_TableSetColumnIndex(int32_t column_n);

// Tables: Headers & Columns declaration
IGSHARP_API void IGSHARP_CALL IGSharp_TableSetupColumn(const char* label, int32_t flags, float init_width_or_weight, uint32_t user_id);
IGSHARP_API void IGSHARP_CALL IGSharp_TableSetupScrollFreeze(int32_t cols, int32_t rows);
IGSHARP_API void IGSHARP_CALL IGSharp_TableHeader(const char* label);
IGSHARP_API void IGSHARP_CALL IGSharp_TableHeadersRow(void);
IGSHARP_API void IGSHARP_CALL IGSharp_TableAngledHeadersRow(void);

// Tables: Sorting & Miscellaneous functions
IGSHARP_API IGSharp_TableSortSpecs* IGSHARP_CALL IGSharp_TableGetSortSpecs(void);
IGSHARP_API int32_t                     IGSHARP_CALL IGSharp_TableGetColumnCount(void);
IGSHARP_API int32_t                     IGSHARP_CALL IGSharp_TableGetColumnIndex(void);
IGSHARP_API int32_t                     IGSHARP_CALL IGSharp_TableGetRowIndex(void);
IGSHARP_API const char*             IGSHARP_CALL IGSharp_TableGetColumnName(int32_t column_n);
IGSHARP_API int32_t                     IGSHARP_CALL IGSharp_TableGetColumnFlags(int32_t column_n);
IGSHARP_API void                    IGSHARP_CALL IGSharp_TableSetColumnEnabled(int32_t column_n, bool v);
IGSHARP_API int32_t                     IGSHARP_CALL IGSharp_TableGetHoveredColumn(void);
IGSHARP_API void                    IGSHARP_CALL IGSharp_TableSetBgColor(int32_t target, uint32_t color, int32_t column_n);

// Legacy Columns API (prefer using Tables!)
IGSHARP_API void  IGSHARP_CALL IGSharp_Columns(int32_t count, const char* id, bool borders);
IGSHARP_API void  IGSHARP_CALL IGSharp_NextColumn(void);
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_GetColumnIndex(void);
IGSHARP_API float IGSHARP_CALL IGSharp_GetColumnWidth(int32_t column_index);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetColumnWidth(int32_t column_index, float width);
IGSHARP_API float IGSHARP_CALL IGSharp_GetColumnOffset(int32_t column_index);
IGSHARP_API void  IGSHARP_CALL IGSharp_SetColumnOffset(int32_t column_index, float offset_x);
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_GetColumnsCount(void);

// Tab Bars, Tabs
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginTabBar(const char* str_id, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_EndTabBar(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_BeginTabItem(const char* label, bool* p_open, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_EndTabItem(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_TabItemButton(const char* label, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_SetTabItemClosed(const char* tab_or_docked_window_label);

// Logging/Capture
// - All text output from the interface can be captured into tty/file/clipboard. By default, tree nodes are automatically opened during logging.
IGSHARP_API void IGSHARP_CALL IGSharp_LogToTTY(int32_t auto_open_depth);
IGSHARP_API void IGSHARP_CALL IGSharp_LogToFile(int32_t auto_open_depth, const char* filename);
IGSHARP_API void IGSHARP_CALL IGSharp_LogToClipboard(int32_t auto_open_depth);
IGSHARP_API void IGSHARP_CALL IGSharp_LogFinish(void);
IGSHARP_API void IGSHARP_CALL IGSharp_LogButtons(void);
IGSHARP_API void IGSHARP_CALL IGSharp_LogText(const char* text);

// Drag and Drop
IGSHARP_API bool             IGSHARP_CALL IGSharp_BeginDragDropSource(int32_t flags);
IGSHARP_API bool             IGSHARP_CALL IGSharp_SetDragDropPayload(const char* type, const void* data, size_t sz, int32_t cond);
IGSHARP_API void             IGSHARP_CALL IGSharp_EndDragDropSource(void);
IGSHARP_API bool             IGSHARP_CALL IGSharp_BeginDragDropTarget(void);
IGSHARP_API IGSharp_Payload* IGSHARP_CALL IGSharp_AcceptDragDropPayload(const char* type, int32_t flags);
IGSHARP_API void             IGSHARP_CALL IGSharp_EndDragDropTarget(void);
IGSHARP_API IGSharp_Payload* IGSHARP_CALL IGSharp_GetDragDropPayload(void);

// Disabling [BETA API]
IGSHARP_API void IGSHARP_CALL IGSharp_BeginDisabled(bool disabled);
IGSHARP_API void IGSHARP_CALL IGSharp_EndDisabled(void);

// Clipping
IGSHARP_API void IGSHARP_CALL IGSharp_PushClipRect(IGSharp_Vec2 clip_rect_min, IGSharp_Vec2 clip_rect_max, bool intersect_with_current_clip_rect);
IGSHARP_API void IGSHARP_CALL IGSharp_PopClipRect(void);

// Focus, Activation
IGSHARP_API void IGSHARP_CALL IGSharp_SetItemDefaultFocus(void);
IGSHARP_API void IGSHARP_CALL IGSharp_SetKeyboardFocusHere(int32_t offset);

// Keyboard/Gamepad Navigation
IGSHARP_API void IGSHARP_CALL IGSharp_SetNavCursorVisible(bool visible);

// Overlapping mode
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextItemAllowOverlap(void);

// Item/Widgets Utilities and Query Functions
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemHovered(int32_t flags);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemActive(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemFocused(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemClicked(int32_t mouse_button);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemVisible(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemEdited(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemActivated(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemDeactivated(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemDeactivatedAfterEdit(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsItemToggledOpen(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsAnyItemHovered(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsAnyItemActive(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsAnyItemFocused(void);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_GetItemID(void);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetItemRectMin(void);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetItemRectMax(void);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetItemRectSize(void);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_GetItemFlags(void);
// delay < 0 uses IO.MouseSingleClickDelay. Returns 0, delayed single click (1), or repeated clicks (2+).
IGSHARP_API int32_t IGSHARP_CALL IGSharp_GetItemClickedCountWithSingleClickDelay(int32_t mouse_button, float delay); // ImGuiItemFlags

// Viewports
IGSHARP_API IGSharp_Viewport* IGSHARP_CALL IGSharp_GetMainViewport(void);

// Background/Foreground Draw Lists
IGSHARP_API IGSharp_DrawList* IGSHARP_CALL IGSharp_GetBackgroundDrawList(void);
IGSHARP_API IGSharp_DrawList* IGSHARP_CALL IGSharp_GetForegroundDrawList(void);

// Miscellaneous Utilities
IGSHARP_API bool                        IGSHARP_CALL IGSharp_IsRectVisible(IGSharp_Vec2 size);
IGSHARP_API bool                        IGSHARP_CALL IGSharp_IsRectVisibleRange(IGSharp_Vec2 rect_min, IGSharp_Vec2 rect_max);
IGSHARP_API double                      IGSHARP_CALL IGSharp_GetTime(void);
IGSHARP_API int32_t                         IGSHARP_CALL IGSharp_GetFrameCount(void);
IGSHARP_API IGSharp_DrawListSharedData* IGSHARP_CALL IGSharp_GetDrawListSharedData(void);
IGSHARP_API const char*                 IGSHARP_CALL IGSharp_GetStyleColorName(int32_t idx);
IGSHARP_API void                        IGSHARP_CALL IGSharp_SetStateStorage(IGSharp_Storage* storage);
IGSHARP_API IGSharp_Storage*            IGSHARP_CALL IGSharp_GetStateStorage(void);

// Text Utilities
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_CalcTextSize(const char* text, size_t text_length, bool hide_text_after_double_hash, float wrap_width);

// Color Utilities
IGSHARP_API IGSharp_Vec4 IGSHARP_CALL IGSharp_ColorConvertU32ToFloat4(uint32_t in);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_ColorConvertFloat4ToU32(IGSharp_Vec4 in);
IGSHARP_API void         IGSHARP_CALL IGSharp_ColorConvertRGBtoHSV(float r, float g, float b, float* out_h, float* out_s, float* out_v);
IGSHARP_API void         IGSHARP_CALL IGSharp_ColorConvertHSVtoRGB(float h, float s, float v, float* out_r, float* out_g, float* out_b);

// Inputs Utilities: Raw Keyboard/Mouse/Gamepad Access
IGSHARP_API bool        IGSHARP_CALL IGSharp_IsKeyDown(int32_t key);
IGSHARP_API bool        IGSHARP_CALL IGSharp_IsKeyPressed(int32_t key, bool repeat);
IGSHARP_API bool        IGSHARP_CALL IGSharp_IsKeyReleased(int32_t key);
IGSHARP_API bool        IGSHARP_CALL IGSharp_IsKeyChordPressed(int32_t key_chord);
IGSHARP_API int32_t         IGSHARP_CALL IGSharp_GetKeyPressedAmount(int32_t key, float repeat_delay, float rate);
IGSHARP_API const char* IGSHARP_CALL IGSharp_GetKeyName(int32_t key);
IGSHARP_API void        IGSHARP_CALL IGSharp_SetNextFrameWantCaptureKeyboard(bool want_capture_keyboard);

// Inputs Utilities: Shortcut Testing & Routing
IGSHARP_API bool IGSHARP_CALL IGSharp_Shortcut(int32_t key_chord, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_SetNextItemShortcut(int32_t key_chord, int32_t flags);

// Inputs Utilities: Key/Input Ownership
// Returns true when ownership was requested for the last item.
IGSHARP_API bool IGSHARP_CALL IGSharp_SetItemKeyOwner(int32_t key);

// Inputs Utilities: Mouse
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsMouseDown(int32_t button);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsMouseClicked(int32_t button, bool repeat);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsMouseReleased(int32_t button);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsMouseDoubleClicked(int32_t button);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsMouseReleasedWithDelay(int32_t button, float delay);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_GetMouseClickedCount(int32_t button);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsMouseHoveringRect(IGSharp_Vec2 r_min, IGSharp_Vec2 r_max, bool clip);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsMousePosValid(const IGSharp_Vec2* mouse_pos);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsAnyMouseDown(void);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetMousePos(void);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetMousePosOnOpeningCurrentPopup(void);
IGSHARP_API bool         IGSHARP_CALL IGSharp_IsMouseDragging(int32_t button, float lock_threshold);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_GetMouseDragDelta(int32_t button, float lock_threshold);
IGSHARP_API void         IGSHARP_CALL IGSharp_ResetMouseDragDelta(int32_t button);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_GetMouseCursor(void);
IGSHARP_API void         IGSHARP_CALL IGSharp_SetMouseCursor(int32_t cursor_type);
IGSHARP_API void         IGSHARP_CALL IGSharp_SetNextFrameWantCaptureMouse(bool want_capture_mouse);

// Clipboard Utilities
IGSHARP_API const char* IGSHARP_CALL IGSharp_GetClipboardText(void);
IGSHARP_API void        IGSHARP_CALL IGSharp_SetClipboardText(const char* text);

// Settings/.Ini Utilities
IGSHARP_API void        IGSHARP_CALL IGSharp_LoadIniSettingsFromDisk(const char* ini_filename);
IGSHARP_API void        IGSHARP_CALL IGSharp_LoadIniSettingsFromMemory(const char* ini_data, size_t ini_size);
IGSHARP_API void        IGSHARP_CALL IGSharp_SaveIniSettingsToDisk(const char* ini_filename);
IGSHARP_API const char* IGSHARP_CALL IGSharp_SaveIniSettingsToMemory(size_t* out_ini_size);

// Debug Utilities
IGSHARP_API void IGSHARP_CALL IGSharp_DebugTextEncoding(const char* text);
IGSHARP_API void IGSHARP_CALL IGSharp_DebugFlashStyleColor(int32_t idx); // ImGuiCol
IGSHARP_API void IGSHARP_CALL IGSharp_DebugStartItemPicker(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_DebugCheckVersionAndDataLayout(const char* version_str, size_t sz_io, size_t sz_style, size_t sz_vec2, size_t sz_vec4, size_t sz_drawvert, size_t sz_drawidx);
IGSHARP_API void IGSHARP_CALL IGSharp_DebugLog(const char* text);

// Memory Allocators (see IGSharp_MemAllocFunc/IGSharp_MemFreeFunc typedefs in the forward declarations section)
IGSHARP_API void  IGSHARP_CALL IGSharp_SetAllocatorFunctions(IGSharp_MemAllocFunc alloc_func, IGSharp_MemFreeFunc free_func, void* user_data);
IGSHARP_API void  IGSHARP_CALL IGSharp_GetAllocatorFunctions(IGSharp_MemAllocFunc* p_alloc_func, IGSharp_MemFreeFunc* p_free_func, void** p_user_data);
IGSHARP_API void* IGSHARP_CALL IGSharp_MemAlloc(size_t size);
IGSHARP_API void  IGSHARP_CALL IGSharp_MemFree(void* ptr);

//-----------------------------------------------------------------------------
// [SECTION] Flags & Enumerations
//-----------------------------------------------------------------------------

// Mirrored from upstream Dear ImGui. Values must match upstream exactly —
// validated per-value by static_assert in imgui_sharp_layout_check.cpp.
// Used as array sizes in IGSharp_IO.KeysData and IGSharp_Style.Colors below,
// and exposed so consumers don't need to redefine these enums independently.

// IGSharp_WindowFlags
// Mirrored from upstream ImGuiWindowFlags_. Flags for Begin(), BeginChild().
// Values must match upstream exactly — validated per-value by static_assert in
// imgui_sharp_layout_check.cpp. Passed to functions as plain 'int32_t'.
typedef enum {
    IGSharp_WindowFlags_None                      = 0,
    IGSharp_WindowFlags_NoTitleBar                = 1 << 0,   // Disable title-bar
    IGSharp_WindowFlags_NoResize                  = 1 << 1,   // Disable user resizing with the lower-right grip
    IGSharp_WindowFlags_NoMove                    = 1 << 2,   // Disable user moving the window
    IGSharp_WindowFlags_NoScrollbar               = 1 << 3,   // Disable scrollbars (window can still scroll with mouse or programmatically)
    IGSharp_WindowFlags_NoScrollWithMouse         = 1 << 4,   // Disable user vertically scrolling with mouse wheel. On child window, mouse wheel will be forwarded to the parent unless NoScrollbar is also set.
    IGSharp_WindowFlags_NoCollapse                = 1 << 5,   // Disable user collapsing window by double-clicking on it. Also referred to as Window Menu Button (e.g. within a docking node).
    IGSharp_WindowFlags_AlwaysAutoResize          = 1 << 6,   // Resize every window to its content every frame
    IGSharp_WindowFlags_NoBackground              = 1 << 7,   // Disable drawing background color (WindowBg, etc.) and outside border. Similar as using SetNextWindowBgAlpha(0.0f).
    IGSharp_WindowFlags_NoSavedSettings           = 1 << 8,   // Never load/save settings in .ini file
    IGSharp_WindowFlags_NoMouseInputs             = 1 << 9,   // Disable catching mouse, hovering test with pass through.
    IGSharp_WindowFlags_MenuBar                   = 1 << 10,  // Has a menu-bar
    IGSharp_WindowFlags_HorizontalScrollbar       = 1 << 11,  // Allow horizontal scrollbar to appear (off by default).
    IGSharp_WindowFlags_NoFocusOnAppearing        = 1 << 12,  // Disable taking focus when transitioning from hidden to visible state
    IGSharp_WindowFlags_NoBringToFrontOnFocus     = 1 << 13,  // Disable bringing window to front when taking focus (e.g. clicking on it or programmatically giving it focus)
    IGSharp_WindowFlags_AlwaysVerticalScrollbar   = 1 << 14,  // Always show vertical scrollbar (even if ContentSize.y < Size.y)
    IGSharp_WindowFlags_AlwaysHorizontalScrollbar = 1 << 15,  // Always show horizontal scrollbar (even if ContentSize.x < Size.x)
    IGSharp_WindowFlags_NoNavInputs               = 1 << 16,  // No keyboard/gamepad navigation within the window
    IGSharp_WindowFlags_NoNavFocus                = 1 << 17,  // No focusing toward this window with keyboard/gamepad navigation (e.g. skipped by Ctrl+Tab)
    IGSharp_WindowFlags_UnsavedDocument           = 1 << 18,  // Display a dot next to the title.
    IGSharp_WindowFlags_NoNav                     = IGSharp_WindowFlags_NoNavInputs | IGSharp_WindowFlags_NoNavFocus,
    IGSharp_WindowFlags_NoDecoration              = IGSharp_WindowFlags_NoTitleBar | IGSharp_WindowFlags_NoResize | IGSharp_WindowFlags_NoScrollbar | IGSharp_WindowFlags_NoCollapse,
    IGSharp_WindowFlags_NoInputs                  = IGSharp_WindowFlags_NoMouseInputs | IGSharp_WindowFlags_NoNavInputs | IGSharp_WindowFlags_NoNavFocus,

    // [Internal]
    IGSharp_WindowFlags_ChildWindow               = 1 << 24,  // Don't use! For internal use by BeginChild()
    IGSharp_WindowFlags_Tooltip                   = 1 << 25,  // Don't use! For internal use by BeginTooltip()
    IGSharp_WindowFlags_Popup                     = 1 << 26,  // Don't use! For internal use by BeginPopup()
    IGSharp_WindowFlags_Modal                     = 1 << 27,  // Don't use! For internal use by BeginPopupModal()
    IGSharp_WindowFlags_ChildMenu                 = 1 << 28,  // Don't use! For internal use by BeginMenu()
} IGSharp_WindowFlags;

// IGSharp_ChildFlags
// Flags for ImGui::BeginChild() (-> IGSharp_BeginChild()).
// Mirrored from upstream ImGuiChildFlags_; values validated per-value in imgui_sharp_layout_check.cpp.
// (Obsolete alias ImGuiChildFlags_Border is intentionally omitted.)
typedef enum {
    IGSharp_ChildFlags_None                   = 0,
    IGSharp_ChildFlags_Borders                = 1 << 0,   // Show an outer border and enable WindowPadding. (always == 1 == true for legacy reason)
    IGSharp_ChildFlags_AlwaysUseWindowPadding = 1 << 1,   // Pad with style.WindowPadding even if no border are drawn
    IGSharp_ChildFlags_ResizeX                = 1 << 2,   // Allow resize from right border (layout direction)
    IGSharp_ChildFlags_ResizeY                = 1 << 3,   // Allow resize from bottom border (layout direction)
    IGSharp_ChildFlags_AutoResizeX            = 1 << 4,   // Enable auto-resizing width
    IGSharp_ChildFlags_AutoResizeY            = 1 << 5,   // Enable auto-resizing height
    IGSharp_ChildFlags_AlwaysAutoResize       = 1 << 6,   // Combined with AutoResizeX/AutoResizeY, always measure size even when child is hidden
    IGSharp_ChildFlags_FrameStyle             = 1 << 7,   // Style the child window like a framed item
    IGSharp_ChildFlags_NavFlattened           = 1 << 8,   // [BETA] Share focus scope, allow nav to cross over parent border
} IGSharp_ChildFlags;

// IGSharp_ItemFlags
// Mirrored from upstream Dear ImGui (enum ImGuiItemFlags_). Values must match
// upstream exactly — validated per-value by static_assert in imgui_sharp_layout_check.cpp.
// Flags: for PushItemFlag(), shared by all items. Passed to/returned from functions as plain int32_t.
typedef enum {
    IGSharp_ItemFlags_None                     = 0,        // Default:
    IGSharp_ItemFlags_NoTabStop                = 1 << 0,   // false    // Disable keyboard tabbing. This is a "lighter" version of IGSharp_ItemFlags_NoNav.
    IGSharp_ItemFlags_NoNav                    = 1 << 1,   // false    // Disable any form of focusing: keyboard/gamepad directional navigation and SetKeyboardFocusHere() calls.
    IGSharp_ItemFlags_NoNavDefaultFocus        = 1 << 2,   // false    // Disable item being a candidate for default focus (e.g. used by title bar items).
    IGSharp_ItemFlags_ButtonRepeat             = 1 << 3,   // false    // Any button-like behavior will have repeat mode enabled (based on io.KeyRepeatDelay and io.KeyRepeatRate values). Note that you can also call IsItemActive() after any button to tell if it is being held.
    IGSharp_ItemFlags_AutoClosePopups          = 1 << 4,   // true     // MenuItem()/Selectable() automatically close their parent popup window.
    IGSharp_ItemFlags_AllowDuplicateId         = 1 << 5,   // false    // Allow submitting an item with the same identifier as an item already submitted this frame without triggering a warning tooltip if io.ConfigDebugHighlightIdConflicts is set.
    IGSharp_ItemFlags_Disabled                 = 1 << 6,   // false    // [Internal] Disable interactions. DOES NOT affect visuals. This is used by BeginDisabled()/EndDisabled() and only provided here so you can read back via GetItemFlags().
    IGSharp_ItemFlags_LiveEditOnInputText      = 1 << 7,   // true     // InputText: apply keyboard edits to backing value while typing. Otherwise, edits are applied when validating, tabbing out or losing focus.
    IGSharp_ItemFlags_LiveEditOnInputScalar    = 1 << 8,   // false    // DragXXX, SliderXXX, InputScalar: apply keyboard edits to backing value while typing. Otherwise, edits are applied when validating, tabbing out or losing focus.
    IGSharp_ItemFlags_LiveEditOnInput          = IGSharp_ItemFlags_LiveEditOnInputText | IGSharp_ItemFlags_LiveEditOnInputScalar,
    IGSharp_ItemFlags_MixedValue               = 1 << 9,   // false    // [BETA] Represent a mixed/indeterminate value. Replace value label with "-" and apply edits on validation.
} IGSharp_ItemFlags;

// IGSharp_InputTextFlags
// Flags for InputText(), InputTextMultiline(), InputTextWithHint().
// Mirrored from upstream ImGuiInputTextFlags_; values must match exactly —
// validated per-value by static_assert in imgui_sharp_layout_check.cpp.
// Passed to functions as plain int32_t (see ImGuiInputTextFlags alias below).
typedef enum {
    IGSharp_InputTextFlags_None                = 0,
    // Basic filters (also see IGSharp_InputTextFlags_CallbackCharFilter)
    IGSharp_InputTextFlags_CharsDecimal        = 1 << 0,   // Allow 0123456789.+-*/
    IGSharp_InputTextFlags_CharsHexadecimal    = 1 << 1,   // Allow 0123456789ABCDEFabcdef
    IGSharp_InputTextFlags_CharsScientific     = 1 << 2,   // Allow 0123456789.+-*/eE (Scientific notation input)
    IGSharp_InputTextFlags_CharsUppercase      = 1 << 3,   // Turn a..z into A..Z
    IGSharp_InputTextFlags_CharsNoBlank        = 1 << 4,   // Filter out spaces, tabs
    // Inputs
    IGSharp_InputTextFlags_AllowTabInput       = 1 << 5,   // Pressing TAB input a '\t' character into the text field
    IGSharp_InputTextFlags_EnterReturnsTrue    = 1 << 6,   // Return 'true' when Enter is pressed (as opposed to every time the value was modified)
    IGSharp_InputTextFlags_EscapeClearsAll     = 1 << 7,   // Escape key clears content if not empty, and deactivate otherwise
    IGSharp_InputTextFlags_CtrlEnterForNewLine = 1 << 8,   // In multi-line mode: validate with Enter, add new line with Ctrl+Enter
    // Other options
    IGSharp_InputTextFlags_ReadOnly            = 1 << 9,   // Read-only mode
    IGSharp_InputTextFlags_Password            = 1 << 10,  // Password mode, display all characters as '*', disable copy
    IGSharp_InputTextFlags_AlwaysOverwrite     = 1 << 11,  // Overwrite mode
    IGSharp_InputTextFlags_AutoSelectAll       = 1 << 12,  // Select entire text when first taking mouse focus
    IGSharp_InputTextFlags_ParseEmptyRefVal    = 1 << 13,  // InputFloat(), InputInt(), InputScalar() etc. only: parse empty string as zero value
    IGSharp_InputTextFlags_DisplayEmptyRefVal  = 1 << 14,  // InputFloat(), InputInt(), InputScalar() etc. only: when value is zero, do not display it
    IGSharp_InputTextFlags_NoHorizontalScroll  = 1 << 15,  // Disable following the cursor horizontally
    IGSharp_InputTextFlags_NoUndoRedo          = 1 << 16,  // Disable undo/redo
    // Elide display / Alignment
    IGSharp_InputTextFlags_ElideLeft           = 1 << 17,  // When text doesn't fit, elide left side to ensure right side stays visible. Single-line only!
    // Callback features
    IGSharp_InputTextFlags_CallbackCompletion  = 1 << 18,  // Callback on pressing TAB (for completion handling)
    IGSharp_InputTextFlags_CallbackHistory     = 1 << 19,  // Callback on pressing Up/Down arrows (for history handling)
    IGSharp_InputTextFlags_CallbackAlways      = 1 << 20,  // Callback on each iteration
    IGSharp_InputTextFlags_CallbackCharFilter  = 1 << 21,  // Callback on character inputs to replace or discard them
    IGSharp_InputTextFlags_CallbackResize      = 1 << 22,  // Callback on buffer capacity changes request
    IGSharp_InputTextFlags_CallbackEdit        = 1 << 23,  // Callback on any edit
    // Multi-line Word-Wrapping [BETA]
    IGSharp_InputTextFlags_WordWrap            = 1 << 24,  // InputTextMultiline(): word-wrap lines that are too long
} IGSharp_InputTextFlags;

// IGSharp_TreeNodeFlags
// Flags for ImGui::TreeNodeEx(), ImGui::CollapsingHeader() etc.
// Mirrored from upstream ImGuiTreeNodeFlags_ — values validated per-value by
// static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_TreeNodeFlags_None                 = 0,
    IGSharp_TreeNodeFlags_Selected             = 1 << 0,   // Draw as selected
    IGSharp_TreeNodeFlags_Framed               = 1 << 1,   // Draw frame with background (e.g. for CollapsingHeader)
    IGSharp_TreeNodeFlags_AllowOverlap         = 1 << 2,   // Hit testing will allow subsequent widgets to overlap this one
    IGSharp_TreeNodeFlags_NoTreePushOnOpen     = 1 << 3,   // Don't do a TreePush() when open (e.g. for CollapsingHeader)
    IGSharp_TreeNodeFlags_NoAutoOpenOnLog      = 1 << 4,   // Don't automatically and temporarily open node when Logging is active
    IGSharp_TreeNodeFlags_DefaultOpen          = 1 << 5,   // Default node to be open
    IGSharp_TreeNodeFlags_OpenOnDoubleClick    = 1 << 6,   // Open on double-click instead of simple click
    IGSharp_TreeNodeFlags_OpenOnArrow          = 1 << 7,   // Open when clicking on the arrow part
    IGSharp_TreeNodeFlags_Leaf                 = 1 << 8,   // No collapsing, no arrow (use as a convenience for leaf nodes)
    IGSharp_TreeNodeFlags_Bullet               = 1 << 9,   // Display a bullet instead of arrow
    IGSharp_TreeNodeFlags_FramePadding         = 1 << 10,  // Use FramePadding to vertically align text baseline to regular widget height
    IGSharp_TreeNodeFlags_SpanAvailWidth       = 1 << 11,  // Extend hit box to the right-most edge, even if not framed
    IGSharp_TreeNodeFlags_SpanFullWidth        = 1 << 12,  // Extend hit box to the left-most and right-most edges
    IGSharp_TreeNodeFlags_SpanLabelWidth       = 1 << 13,  // Narrow hit box + narrow hovering highlight, will only cover the label text
    IGSharp_TreeNodeFlags_SpanAllColumns       = 1 << 14,  // Frame will span all columns of its container table
    IGSharp_TreeNodeFlags_LabelSpanAllColumns  = 1 << 15,  // Label will span all columns of its container table
    IGSharp_TreeNodeFlags_NavLeftJumpsToParent = 1 << 17,  // Nav: left arrow moves back to parent
    IGSharp_TreeNodeFlags_CollapsingHeader     = IGSharp_TreeNodeFlags_Framed | IGSharp_TreeNodeFlags_NoTreePushOnOpen | IGSharp_TreeNodeFlags_NoAutoOpenOnLog,
    IGSharp_TreeNodeFlags_DrawLinesNone        = 1 << 18,  // No lines drawn
    IGSharp_TreeNodeFlags_DrawLinesFull        = 1 << 19,  // Horizontal lines to child nodes, vertical line covers full contents
    IGSharp_TreeNodeFlags_DrawLinesToNodes     = 1 << 20,  // Horizontal lines to child nodes, vertical line down to bottom-most child node
} IGSharp_TreeNodeFlags;

// IGSharp_PopupFlags
// Flags for OpenPopup*(), BeginPopupContext*(), IsPopupOpen() -> ImGuiPopupFlags_
typedef enum {
    IGSharp_PopupFlags_None                    = 0,
    IGSharp_PopupFlags_MouseButtonLeft         = 1 << 2,   // For BeginPopupContext*(): open on Left Mouse release. Only one button allowed!
    IGSharp_PopupFlags_MouseButtonRight        = 2 << 2,   // For BeginPopupContext*(): open on Right Mouse release. Only one button allowed! (default)
    IGSharp_PopupFlags_MouseButtonMiddle       = 3 << 2,   // For BeginPopupContext*(): open on Middle Mouse release. Only one button allowed!
    IGSharp_PopupFlags_NoReopen                = 1 << 5,   // For OpenPopup*(), BeginPopupContext*(): don't reopen same popup if already open (won't reposition, won't reinitialize navigation)
    IGSharp_PopupFlags_NoOpenOverExistingPopup = 1 << 7,   // For OpenPopup*(), BeginPopupContext*(): don't open if there's already a popup at the same level of the popup stack
    IGSharp_PopupFlags_NoOpenOverItems         = 1 << 8,   // For BeginPopupContextWindow(): don't return true when hovering items, only when hovering empty space
    IGSharp_PopupFlags_AnyPopupId              = 1 << 10,  // For IsPopupOpen(): ignore the ImGuiID parameter and test for any popup.
    IGSharp_PopupFlags_AnyPopupLevel           = 1 << 11,  // For IsPopupOpen(): search/test at any level of the popup stack (default test in the current level)
    IGSharp_PopupFlags_AnyPopup                = IGSharp_PopupFlags_AnyPopupId | IGSharp_PopupFlags_AnyPopupLevel,
    IGSharp_PopupFlags_MouseButtonShift_       = 2,        // [Internal]
    IGSharp_PopupFlags_MouseButtonMask_        = 0x0C,     // [Internal]
    IGSharp_PopupFlags_InvalidMask_            = 0x03,     // [Internal] Reserve legacy bits 0-1 to detect incorrectly passing 1 or 2 to the function.
} IGSharp_PopupFlags;

// IGSharp_SelectableFlags
// Flags for Selectable(). Mirror of ImGuiSelectableFlags_ — passed to functions as plain int32_t.
// Values validated per-value by static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_SelectableFlags_None              = 0,
    IGSharp_SelectableFlags_NoAutoClosePopups = 1 << 0,   // Clicking this doesn't close parent popup window (overrides ImGuiItemFlags_AutoClosePopups)
    IGSharp_SelectableFlags_SpanAllColumns    = 1 << 1,   // Frame will span all columns of its container table (text will still fit in current column)
    IGSharp_SelectableFlags_AllowDoubleClick  = 1 << 2,   // Generate press events on double clicks too
    IGSharp_SelectableFlags_Disabled          = 1 << 3,   // Cannot be selected, display grayed out text
    IGSharp_SelectableFlags_AllowOverlap      = 1 << 4,   // Hit testing will allow subsequent widgets to overlap this one
    IGSharp_SelectableFlags_Highlight         = 1 << 5,   // Make the item be displayed as if it is hovered
    IGSharp_SelectableFlags_SelectOnNav       = 1 << 6,   // Auto-select when moved into, unless Ctrl is held
} IGSharp_SelectableFlags;

// IGSharp_ComboFlags
typedef enum {
    IGSharp_ComboFlags_None                    = 0,
    IGSharp_ComboFlags_PopupAlignLeft          = 1 << 0,   // Align the popup toward the left by default
    IGSharp_ComboFlags_HeightSmall             = 1 << 1,   // Max ~4 items visible. Tip: If you want your combo popup to be a specific size you can use SetNextWindowSizeConstraints() prior to calling BeginCombo()
    IGSharp_ComboFlags_HeightRegular           = 1 << 2,   // Max ~8 items visible (default)
    IGSharp_ComboFlags_HeightLarge             = 1 << 3,   // Max ~20 items visible
    IGSharp_ComboFlags_HeightLargest           = 1 << 4,   // As many fitting items as possible
    IGSharp_ComboFlags_NoArrowButton           = 1 << 5,   // Display on the preview box without the square arrow button
    IGSharp_ComboFlags_NoPreview               = 1 << 6,   // Display only a square arrow button
    IGSharp_ComboFlags_WidthFitPreview         = 1 << 7,   // Width dynamically calculated from preview contents
    IGSharp_ComboFlags_HeightMask_             = IGSharp_ComboFlags_HeightSmall | IGSharp_ComboFlags_HeightRegular | IGSharp_ComboFlags_HeightLarge | IGSharp_ComboFlags_HeightLargest,
} IGSharp_ComboFlags;

// IGSharp_TabBarFlags
// Flags for IGSharp_BeginTabBar(). Mirrors upstream ImGuiTabBarFlags_.
// Validated per-value by static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_TabBarFlags_None                          = 0,
    IGSharp_TabBarFlags_Reorderable                   = 1 << 0,   // Allow manually dragging tabs to re-order them + New tabs are appended at the end of list
    IGSharp_TabBarFlags_AutoSelectNewTabs             = 1 << 1,   // Automatically select new tabs when they appear
    IGSharp_TabBarFlags_TabListPopupButton            = 1 << 2,   // Disable buttons to open the tab list popup
    IGSharp_TabBarFlags_NoCloseWithMiddleMouseButton  = 1 << 3,   // Disable behavior of closing tabs (that are submitted with p_open != NULL) with middle mouse button.
    IGSharp_TabBarFlags_NoTabListScrollingButtons     = 1 << 4,   // Disable scrolling buttons (apply when fitting policy is IGSharp_TabBarFlags_FittingPolicyScroll)
    IGSharp_TabBarFlags_NoTooltip                     = 1 << 5,   // Disable tooltips when hovering a tab
    IGSharp_TabBarFlags_DrawSelectedOverline          = 1 << 6,   // Draw selected overline markers over selected tab
    IGSharp_TabBarFlags_FittingPolicyMixed            = 1 << 7,   // Shrink down tabs when they don't fit, until width is style.TabMinWidthShrink, then enable scrolling buttons.
    IGSharp_TabBarFlags_FittingPolicyShrink           = 1 << 8,   // Shrink down tabs when they don't fit
    IGSharp_TabBarFlags_FittingPolicyScroll           = 1 << 9,   // Enable scrolling buttons when tabs don't fit
    IGSharp_TabBarFlags_FittingPolicyMask_            = IGSharp_TabBarFlags_FittingPolicyMixed | IGSharp_TabBarFlags_FittingPolicyShrink | IGSharp_TabBarFlags_FittingPolicyScroll,
    IGSharp_TabBarFlags_FittingPolicyDefault_         = IGSharp_TabBarFlags_FittingPolicyMixed,
} IGSharp_TabBarFlags;

// IGSharp_TabItemFlags
// Flags for IGSharp_BeginTabItem() / IGSharp_TabItemButton().
// Mirrored from upstream ImGuiTabItemFlags_ — values validated per-value by
// static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_TabItemFlags_None                         = 0,
    IGSharp_TabItemFlags_UnsavedDocument              = 1 << 0,
    IGSharp_TabItemFlags_SetSelected                  = 1 << 1,
    IGSharp_TabItemFlags_NoCloseWithMiddleMouseButton = 1 << 2,
    IGSharp_TabItemFlags_NoPushId                     = 1 << 3,
    IGSharp_TabItemFlags_NoTooltip                    = 1 << 4,
    IGSharp_TabItemFlags_NoReorder                    = 1 << 5,
    IGSharp_TabItemFlags_Leading                      = 1 << 6,
    IGSharp_TabItemFlags_Trailing                     = 1 << 7,
    IGSharp_TabItemFlags_NoAssumedClosure             = 1 << 8,
} IGSharp_TabItemFlags;

// IGSharp_FocusedFlags
// Flags for IsWindowFocused(). Mirrored from upstream ImGuiFocusedFlags_.
// (Docking-only ImGuiFocusedFlags_DockHierarchy intentionally omitted — not on this branch.)
typedef enum {
    IGSharp_FocusedFlags_None                  = 0,
    IGSharp_FocusedFlags_ChildWindows          = 1 << 0,   // Return true if any children of the window is focused
    IGSharp_FocusedFlags_RootWindow            = 1 << 1,   // Test from root window (top most parent of the current hierarchy)
    IGSharp_FocusedFlags_AnyWindow             = 1 << 2,   // Return true if any window is focused. Important: If you are trying to tell how to dispatch your low-level inputs, do NOT use this. Use 'io.WantCaptureMouse' instead! Please read the FAQ!
    IGSharp_FocusedFlags_NoPopupHierarchy      = 1 << 3,   // Do not consider popup hierarchy (do not treat popup emitter as parent of popup) (when used with _ChildWindows or _RootWindow)
    IGSharp_FocusedFlags_RootAndChildWindows   = IGSharp_FocusedFlags_RootWindow | IGSharp_FocusedFlags_ChildWindows,
} IGSharp_FocusedFlags;

// IGSharp_HoveredFlags
typedef enum {
    IGSharp_HoveredFlags_None                          = 0,        // Return true if directly over the item/window, not obstructed by another window, not obstructed by an active popup or modal blocking inputs under them.
    IGSharp_HoveredFlags_ChildWindows                  = 1 << 0,   // IsWindowHovered() only: Return true if any children of the window is hovered
    IGSharp_HoveredFlags_RootWindow                    = 1 << 1,   // IsWindowHovered() only: Test from root window (top most parent of the current hierarchy)
    IGSharp_HoveredFlags_AnyWindow                     = 1 << 2,   // IsWindowHovered() only: Return true if any window is hovered
    IGSharp_HoveredFlags_NoPopupHierarchy              = 1 << 3,   // IsWindowHovered() only: Do not consider popup hierarchy (do not treat popup emitter as parent of popup) (when used with _ChildWindows or _RootWindow)
    IGSharp_HoveredFlags_AllowWhenBlockedByPopup       = 1 << 5,   // Return true even if a popup window is normally blocking access to this item/window
    IGSharp_HoveredFlags_AllowWhenBlockedByActiveItem  = 1 << 7,   // Return true even if an active item is blocking access to this item/window. Useful for Drag and Drop patterns.
    IGSharp_HoveredFlags_AllowWhenOverlappedByItem     = 1 << 8,   // IsItemHovered() only: Return true even if the item uses AllowOverlap mode and is overlapped by another hoverable item.
    IGSharp_HoveredFlags_AllowWhenOverlappedByWindow   = 1 << 9,   // IsItemHovered() only: Return true even if the position is obstructed or overlapped by another window.
    IGSharp_HoveredFlags_AllowWhenDisabled             = 1 << 10,  // IsItemHovered() only: Return true even if the item is disabled
    IGSharp_HoveredFlags_NoNavOverride                 = 1 << 11,  // IsItemHovered() only: Disable using keyboard/gamepad navigation state when active, always query mouse
    IGSharp_HoveredFlags_AllowWhenOverlapped           = IGSharp_HoveredFlags_AllowWhenOverlappedByItem | IGSharp_HoveredFlags_AllowWhenOverlappedByWindow,
    IGSharp_HoveredFlags_RectOnly                      = IGSharp_HoveredFlags_AllowWhenBlockedByPopup | IGSharp_HoveredFlags_AllowWhenBlockedByActiveItem | IGSharp_HoveredFlags_AllowWhenOverlapped,
    IGSharp_HoveredFlags_RootAndChildWindows           = IGSharp_HoveredFlags_RootWindow | IGSharp_HoveredFlags_ChildWindows,
    IGSharp_HoveredFlags_ForTooltip                    = 1 << 12,  // Shortcut for standard flags when using IsItemHovered() + SetTooltip() sequence.
    IGSharp_HoveredFlags_Stationary                    = 1 << 13,  // Require mouse to be stationary for style.HoverStationaryDelay (~0.15 sec) _at least one time_. After this, can move on same item/window. Using the stationary test tends to reduces the need for a long delay.
    IGSharp_HoveredFlags_DelayNone                     = 1 << 14,  // IsItemHovered() only: Return true immediately (default). As this is the default you generally ignore this.
    IGSharp_HoveredFlags_DelayShort                    = 1 << 15,  // IsItemHovered() only: Return true after style.HoverDelayShort elapsed (~0.15 sec) (shared between items) + requires mouse to be stationary for style.HoverStationaryDelay (once per item).
    IGSharp_HoveredFlags_DelayNormal                   = 1 << 16,  // IsItemHovered() only: Return true after style.HoverDelayNormal elapsed (~0.40 sec) (shared between items) + requires mouse to be stationary for style.HoverStationaryDelay (once per item).
    IGSharp_HoveredFlags_NoSharedDelay                 = 1 << 17,  // IsItemHovered() only: Disable shared delay system where moving from one item to the next keeps the previous timer for a short time (standard for tooltips with long delays)
} IGSharp_HoveredFlags;

// IGSharp_DragDropFlags
// Flags for BeginDragDropSource(), AcceptDragDropPayload() (mirrors ImGuiDragDropFlags_)
typedef enum {
    IGSharp_DragDropFlags_None                     = 0,
    // BeginDragDropSource() flags
    IGSharp_DragDropFlags_SourceNoPreviewTooltip   = 1 << 0,   // Disable preview tooltip. By default, a successful call to BeginDragDropSource opens a tooltip so you can display a preview or description of the source contents. This flag disables this behavior.
    IGSharp_DragDropFlags_SourceNoDisableHover     = 1 << 1,   // By default, when dragging we clear data so that IsItemHovered() will return false, to avoid subsequent user code submitting tooltips. This flag disables this behavior so you can still call IsItemHovered() on the source item.
    IGSharp_DragDropFlags_SourceNoHoldToOpenOthers = 1 << 2,   // Disable the behavior that allows to open tree nodes and collapsing header by holding over them while dragging a source item.
    IGSharp_DragDropFlags_SourceAllowNullID        = 1 << 3,   // Allow items such as Text(), Image() that have no unique identifier to be used as drag source, by manufacturing a temporary identifier based on their window-relative position. This is extremely unusual within the dear imgui ecosystem and so we made it explicit.
    IGSharp_DragDropFlags_SourceExtern             = 1 << 4,   // External source (from outside of dear imgui), won't attempt to read current item/window info. Will always return true. Only one Extern source can be active simultaneously.
    IGSharp_DragDropFlags_PayloadAutoExpire        = 1 << 5,   // Automatically expire the payload if the source cease to be submitted (otherwise payloads are persisting while being dragged)
    IGSharp_DragDropFlags_PayloadNoCrossContext    = 1 << 6,   // Hint to specify that the payload may not be copied outside current dear imgui context.
    IGSharp_DragDropFlags_PayloadNoCrossProcess    = 1 << 7,   // Hint to specify that the payload may not be copied outside current process.
    // AcceptDragDropPayload() flags
    IGSharp_DragDropFlags_AcceptBeforeDelivery     = 1 << 10,  // AcceptDragDropPayload() will returns true even before the mouse button is released. You can then call IsDelivery() to test if the payload needs to be delivered.
    IGSharp_DragDropFlags_AcceptNoDrawDefaultRect  = 1 << 11,  // Do not draw the default highlight rectangle when hovering over target.
    IGSharp_DragDropFlags_AcceptNoPreviewTooltip   = 1 << 12,  // Request hiding the BeginDragDropSource tooltip from the BeginDragDropTarget site.
    IGSharp_DragDropFlags_AcceptDrawAsHovered      = 1 << 13,  // Accepting item will render as if hovered. Useful for e.g. a Button() used as a drop target.
    IGSharp_DragDropFlags_AcceptPeekOnly           = IGSharp_DragDropFlags_AcceptBeforeDelivery | IGSharp_DragDropFlags_AcceptNoDrawDefaultRect, // For peeking ahead and inspecting the payload before delivery.
} IGSharp_DragDropFlags;

// Standard drag-drop payload type strings emitted by the ColorEdit*/ColorPicker* widgets
// (mirror of IMGUI_PAYLOAD_TYPE_COLOR_3F / _4F). Pass to IGSharp_AcceptDragDropPayload.
#define IGSHARP_PAYLOAD_TYPE_COLOR_3F "_COL3F"   // float[3]: Standard type for colors, without alpha. User code may use this type.
#define IGSHARP_PAYLOAD_TYPE_COLOR_4F "_COL4F"   // float[4]: Standard type for colors. User code may use this type.

// IGSharp_DataType
typedef enum {
    IGSharp_DataType_S8,        // signed char / char (with sensible compilers)
    IGSharp_DataType_U8,        // uint8_t
    IGSharp_DataType_S16,       // short
    IGSharp_DataType_U16,       // uint16_t
    IGSharp_DataType_S32,       // int32_t
    IGSharp_DataType_U32,       // uint32_t
    IGSharp_DataType_S64,       // int64_t / __int64
    IGSharp_DataType_U64,       // uint64_t / unsigned __int64
    IGSharp_DataType_Float,     // float
    IGSharp_DataType_Double,    // double
    IGSharp_DataType_Bool,      // bool (provided for user convenience, not supported by scalar widgets)
    IGSharp_DataType_String,    // char* (provided for user convenience, not supported by scalar widgets)
    IGSharp_DataType_COUNT,
} IGSharp_DataType;

// IGSharp_Dir
// A cardinal direction (mirror of ImGuiDir)
typedef enum {
    IGSharp_Dir_None  = -1,
    IGSharp_Dir_Left  = 0,
    IGSharp_Dir_Right  = 1,
    IGSharp_Dir_Up    = 2,
    IGSharp_Dir_Down  = 3,
    IGSharp_Dir_COUNT,
} IGSharp_Dir;

// IGSharp_SortDirection
// A sorting direction (ascending or descending) -> ImGuiSortDirection (upstream backing type ImU8)
typedef enum {
    IGSharp_SortDirection_None        = 0,
    IGSharp_SortDirection_Ascending   = 1,    // Ascending = 0->9, A->Z etc.
    IGSharp_SortDirection_Descending  = 2,    // Descending = 9->0, Z->A etc.
} IGSharp_SortDirection;

// IGSharp_Key
typedef enum {
    IGSharp_Key_None = 0,
    IGSharp_Key_NamedKey_BEGIN = 512,

    IGSharp_Key_Tab = 512,
    IGSharp_Key_LeftArrow,
    IGSharp_Key_RightArrow,
    IGSharp_Key_UpArrow,
    IGSharp_Key_DownArrow,
    IGSharp_Key_PageUp,
    IGSharp_Key_PageDown,
    IGSharp_Key_Home,
    IGSharp_Key_End,
    IGSharp_Key_Insert,
    IGSharp_Key_Delete,
    IGSharp_Key_Backspace,
    IGSharp_Key_Space,
    IGSharp_Key_Enter,
    IGSharp_Key_Escape,
    IGSharp_Key_LeftCtrl, IGSharp_Key_LeftShift, IGSharp_Key_LeftAlt, IGSharp_Key_LeftSuper,
    IGSharp_Key_RightCtrl, IGSharp_Key_RightShift, IGSharp_Key_RightAlt, IGSharp_Key_RightSuper,
    IGSharp_Key_Menu,
    IGSharp_Key_0, IGSharp_Key_1, IGSharp_Key_2, IGSharp_Key_3, IGSharp_Key_4, IGSharp_Key_5, IGSharp_Key_6, IGSharp_Key_7, IGSharp_Key_8, IGSharp_Key_9,
    IGSharp_Key_A, IGSharp_Key_B, IGSharp_Key_C, IGSharp_Key_D, IGSharp_Key_E, IGSharp_Key_F, IGSharp_Key_G, IGSharp_Key_H, IGSharp_Key_I, IGSharp_Key_J,
    IGSharp_Key_K, IGSharp_Key_L, IGSharp_Key_M, IGSharp_Key_N, IGSharp_Key_O, IGSharp_Key_P, IGSharp_Key_Q, IGSharp_Key_R, IGSharp_Key_S, IGSharp_Key_T,
    IGSharp_Key_U, IGSharp_Key_V, IGSharp_Key_W, IGSharp_Key_X, IGSharp_Key_Y, IGSharp_Key_Z,
    IGSharp_Key_F1, IGSharp_Key_F2, IGSharp_Key_F3, IGSharp_Key_F4, IGSharp_Key_F5, IGSharp_Key_F6,
    IGSharp_Key_F7, IGSharp_Key_F8, IGSharp_Key_F9, IGSharp_Key_F10, IGSharp_Key_F11, IGSharp_Key_F12,
    IGSharp_Key_F13, IGSharp_Key_F14, IGSharp_Key_F15, IGSharp_Key_F16, IGSharp_Key_F17, IGSharp_Key_F18,
    IGSharp_Key_F19, IGSharp_Key_F20, IGSharp_Key_F21, IGSharp_Key_F22, IGSharp_Key_F23, IGSharp_Key_F24,
    IGSharp_Key_Apostrophe,
    IGSharp_Key_Comma,
    IGSharp_Key_Minus,
    IGSharp_Key_Period,
    IGSharp_Key_Slash,
    IGSharp_Key_Semicolon,
    IGSharp_Key_Equal,
    IGSharp_Key_LeftBracket,
    IGSharp_Key_Backslash,
    IGSharp_Key_RightBracket,
    IGSharp_Key_GraveAccent,
    IGSharp_Key_CapsLock,
    IGSharp_Key_ScrollLock,
    IGSharp_Key_NumLock,
    IGSharp_Key_PrintScreen,
    IGSharp_Key_Pause,
    IGSharp_Key_Keypad0, IGSharp_Key_Keypad1, IGSharp_Key_Keypad2, IGSharp_Key_Keypad3, IGSharp_Key_Keypad4,
    IGSharp_Key_Keypad5, IGSharp_Key_Keypad6, IGSharp_Key_Keypad7, IGSharp_Key_Keypad8, IGSharp_Key_Keypad9,
    IGSharp_Key_KeypadDecimal,
    IGSharp_Key_KeypadDivide,
    IGSharp_Key_KeypadMultiply,
    IGSharp_Key_KeypadSubtract,
    IGSharp_Key_KeypadAdd,
    IGSharp_Key_KeypadEnter,
    IGSharp_Key_KeypadEqual,
    IGSharp_Key_AppBack,
    IGSharp_Key_AppForward,
    IGSharp_Key_Oem102,

    IGSharp_Key_GamepadStart,
    IGSharp_Key_GamepadBack,
    IGSharp_Key_GamepadFaceLeft,
    IGSharp_Key_GamepadFaceRight,
    IGSharp_Key_GamepadFaceUp,
    IGSharp_Key_GamepadFaceDown,
    IGSharp_Key_GamepadDpadLeft,
    IGSharp_Key_GamepadDpadRight,
    IGSharp_Key_GamepadDpadUp,
    IGSharp_Key_GamepadDpadDown,
    IGSharp_Key_GamepadL1,
    IGSharp_Key_GamepadR1,
    IGSharp_Key_GamepadL2,
    IGSharp_Key_GamepadR2,
    IGSharp_Key_GamepadL3,
    IGSharp_Key_GamepadR3,
    IGSharp_Key_GamepadLStickLeft,
    IGSharp_Key_GamepadLStickRight,
    IGSharp_Key_GamepadLStickUp,
    IGSharp_Key_GamepadLStickDown,
    IGSharp_Key_GamepadRStickLeft,
    IGSharp_Key_GamepadRStickRight,
    IGSharp_Key_GamepadRStickUp,
    IGSharp_Key_GamepadRStickDown,

    IGSharp_Key_MouseLeft, IGSharp_Key_MouseRight, IGSharp_Key_MouseMiddle, IGSharp_Key_MouseX1, IGSharp_Key_MouseX2, IGSharp_Key_MouseWheelX, IGSharp_Key_MouseWheelY,

    IGSharp_Key_ReservedForModCtrl, IGSharp_Key_ReservedForModShift, IGSharp_Key_ReservedForModAlt, IGSharp_Key_ReservedForModSuper,

    IGSharp_Key_NamedKey_END,
    IGSharp_Key_NamedKey_COUNT = IGSharp_Key_NamedKey_END - IGSharp_Key_NamedKey_BEGIN,

    IGSharp_Mod_None  = 0,
    IGSharp_Mod_Ctrl  = 1 << 12,
    IGSharp_Mod_Shift = 1 << 13,
    IGSharp_Mod_Alt   = 1 << 14,
    IGSharp_Mod_Super = 1 << 15,
    IGSharp_Mod_Mask_ = 0xF000,
} IGSharp_Key;

// IGSharp_InputFlags
// Flags for Shortcut(), SetNextItemShortcut().
// Mirrored from upstream ImGuiInputFlags_ — values validated per-value in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_InputFlags_None                 = 0,
    IGSharp_InputFlags_Repeat               = 1 << 0,   // Enable repeat. Return true on successive repeats.

    // Flags for Shortcut(), SetNextItemShortcut()
    // - Default policy is RouteFocused. Can select only 1 policy among all available.
    IGSharp_InputFlags_RouteActive          = 1 << 10,  // Route to active item only.
    IGSharp_InputFlags_RouteFocused         = 1 << 11,  // Route to windows in the focus stack (DEFAULT).
    IGSharp_InputFlags_RouteGlobal          = 1 << 12,  // Global route (unless a focused window or active item registered the route).
    IGSharp_InputFlags_RouteAlways          = 1 << 13,  // Do not register route, poll keys directly.
    // - Routing options
    IGSharp_InputFlags_RouteOverFocused     = 1 << 14,  // Option: global route: higher priority than focused route.
    IGSharp_InputFlags_RouteOverActive      = 1 << 15,  // Option: global route: higher priority than active item.
    IGSharp_InputFlags_RouteUnlessBgFocused = 1 << 16,  // Option: global route: not applied if underlying background/void is focused.
    IGSharp_InputFlags_RouteFromRootWindow  = 1 << 17,  // Option: route evaluated from the point of view of root window rather than current window.

    // Flags for SetNextItemShortcut()
    IGSharp_InputFlags_Tooltip              = 1 << 18,  // Automatically display a tooltip when hovering item [BETA]
} IGSharp_InputFlags;

// IGSharp_ConfigFlags
// Flags for io.ConfigFlags (-> enum ImGuiConfigFlags_)
typedef enum {
    IGSharp_ConfigFlags_None                 = 0,
    IGSharp_ConfigFlags_NavEnableKeyboard    = 1 << 0,   // Master keyboard navigation enable flag.
    IGSharp_ConfigFlags_NavEnableGamepad     = 1 << 1,   // Master gamepad navigation enable flag. Backend also needs to set ImGuiBackendFlags_HasGamepad.
    IGSharp_ConfigFlags_NoMouse              = 1 << 4,   // Instruct dear imgui to disable mouse inputs and interactions.
    IGSharp_ConfigFlags_NoMouseCursorChange  = 1 << 5,   // Instruct backend to not alter mouse cursor shape and visibility.
    IGSharp_ConfigFlags_NoKeyboard           = 1 << 6,   // Instruct dear imgui to disable keyboard inputs and interactions.
    IGSharp_ConfigFlags_IsSRGB               = 1 << 20,  // Application is SRGB-aware.
    IGSharp_ConfigFlags_IsTouchScreen        = 1 << 21,  // Application is using a touch screen instead of a mouse.
} IGSharp_ConfigFlags;

// IGSharp_BackendFlags
// Mirrored from ImGuiBackendFlags_. Values must match upstream exactly —
// validated per-value by static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_BackendFlags_None                 = 0,
    IGSharp_BackendFlags_HasGamepad           = 1 << 0,   // Backend Platform supports gamepad and currently has one connected.
    IGSharp_BackendFlags_HasMouseCursors      = 1 << 1,   // Backend Platform supports honoring GetMouseCursor() value to change the OS cursor shape.
    IGSharp_BackendFlags_HasSetMousePos       = 1 << 2,   // Backend Platform supports io.WantSetMousePos requests to reposition the OS mouse position.
    IGSharp_BackendFlags_RendererHasVtxOffset = 1 << 3,   // Backend Renderer supports ImDrawCmd::VtxOffset. Enables output of large meshes (64K+ vertices) while still using 16-bit indices.
    IGSharp_BackendFlags_RendererHasTextures  = 1 << 4,   // Backend Renderer supports ImTextureData requests to create/update/destroy textures.
} IGSharp_BackendFlags;

// IGSharp_Col
typedef enum {
    IGSharp_Col_Text,
    IGSharp_Col_TextDisabled,
    IGSharp_Col_WindowBg,              // Background of normal windows
    IGSharp_Col_ChildBg,               // Background of child windows
    IGSharp_Col_PopupBg,               // Background of popups, menus, tooltips windows
    IGSharp_Col_Border,
    IGSharp_Col_BorderShadow,
    IGSharp_Col_FrameBg,               // Background of checkbox, radio button, plot, slider, text input
    IGSharp_Col_FrameBgHovered,
    IGSharp_Col_FrameBgActive,
    IGSharp_Col_TitleBg,               // Title bar
    IGSharp_Col_TitleBgActive,         // Title bar when focused
    IGSharp_Col_TitleBgCollapsed,      // Title bar when collapsed
    IGSharp_Col_MenuBarBg,
    IGSharp_Col_ScrollbarBg,
    IGSharp_Col_ScrollbarGrab,
    IGSharp_Col_ScrollbarGrabHovered,
    IGSharp_Col_ScrollbarGrabActive,
    IGSharp_Col_CheckMark,             // Checkbox tick and RadioButton circle
    IGSharp_Col_CheckboxSelectedBg,    // Checkbox background when Selected, otherwise use FrameBg
    IGSharp_Col_SliderGrab,
    IGSharp_Col_SliderGrabActive,
    IGSharp_Col_Button,
    IGSharp_Col_ButtonHovered,
    IGSharp_Col_ButtonActive,
    IGSharp_Col_Header,                // Header* colors are used for CollapsingHeader, TreeNode, Selectable, MenuItem
    IGSharp_Col_HeaderHovered,
    IGSharp_Col_HeaderActive,
    IGSharp_Col_Separator,
    IGSharp_Col_SeparatorHovered,
    IGSharp_Col_SeparatorActive,
    IGSharp_Col_ResizeGrip,            // Resize grip in lower-right and lower-left corners of windows.
    IGSharp_Col_ResizeGripHovered,
    IGSharp_Col_ResizeGripActive,
    IGSharp_Col_InputTextCursor,       // InputText cursor/caret
    IGSharp_Col_TabHovered,            // Tab background, when hovered
    IGSharp_Col_Tab,                   // Tab background, when tab-bar is focused & tab is unselected
    IGSharp_Col_TabSelected,           // Tab background, when tab-bar is focused & tab is selected
    IGSharp_Col_TabSelectedOverline,   // Tab horizontal overline, when tab-bar is focused & tab is selected
    IGSharp_Col_TabDimmed,             // Tab background, when tab-bar is unfocused & tab is unselected
    IGSharp_Col_TabDimmedSelected,     // Tab background, when tab-bar is unfocused & tab is selected
    IGSharp_Col_TabDimmedSelectedOverline,//..horizontal overline, when tab-bar is unfocused & tab is selected
    IGSharp_Col_PlotLines,
    IGSharp_Col_PlotLinesHovered,
    IGSharp_Col_PlotHistogram,
    IGSharp_Col_PlotHistogramHovered,
    IGSharp_Col_TableHeaderBg,         // Table header background
    IGSharp_Col_TableBorderStrong,     // Table outer and header borders (prefer using Alpha=1.0 here)
    IGSharp_Col_TableBorderLight,      // Table inner borders (prefer using Alpha=1.0 here)
    IGSharp_Col_TableRowBg,            // Table row background (even rows)
    IGSharp_Col_TableRowBgAlt,         // Table row background (odd rows)
    IGSharp_Col_TextLink,              // Hyperlink color
    IGSharp_Col_TextSelectedBg,        // Selected text inside an InputText
    IGSharp_Col_TreeLines,             // Tree node hierarchy outlines when using ImGuiTreeNodeFlags_DrawLines
    IGSharp_Col_DragDropTarget,        // Rectangle border highlighting a drop target
    IGSharp_Col_DragDropTargetBg,      // Rectangle background highlighting a drop target
    IGSharp_Col_UnsavedMarker,         // Unsaved Document marker (in window title and tabs)
    IGSharp_Col_NavCursor,             // Color of keyboard/gamepad navigation cursor/rectangle, when visible
    IGSharp_Col_NavWindowingHighlight, // Highlight window when using Ctrl+Tab
    IGSharp_Col_NavWindowingDimBg,     // Darken/colorize entire screen behind the Ctrl+Tab window list, when active
    IGSharp_Col_ModalWindowDimBg,      // Darken/colorize entire screen behind a modal window, when one is active
    IGSharp_Col_COUNT,
} IGSharp_Col;

// IGSharp_StyleVar
// Enum: A variable identifier for styling (mirror of ImGuiStyleVar_)
typedef enum {
    IGSharp_StyleVar_Alpha,                    // float     Alpha
    IGSharp_StyleVar_DisabledAlpha,            // float     DisabledAlpha
    IGSharp_StyleVar_WindowPadding,            // ImVec2    WindowPadding
    IGSharp_StyleVar_WindowRounding,           // float     WindowRounding
    IGSharp_StyleVar_WindowBorderSize,         // float     WindowBorderSize
    IGSharp_StyleVar_WindowMinSize,            // ImVec2    WindowMinSize
    IGSharp_StyleVar_WindowTitleAlign,         // ImVec2    WindowTitleAlign
    IGSharp_StyleVar_ChildRounding,            // float     ChildRounding
    IGSharp_StyleVar_ChildBorderSize,          // float     ChildBorderSize
    IGSharp_StyleVar_PopupRounding,            // float     PopupRounding
    IGSharp_StyleVar_PopupBorderSize,          // float     PopupBorderSize
    IGSharp_StyleVar_FramePadding,             // ImVec2    FramePadding
    IGSharp_StyleVar_FrameRounding,            // float     FrameRounding
    IGSharp_StyleVar_FrameBorderSize,          // float     FrameBorderSize
    IGSharp_StyleVar_ItemSpacing,              // ImVec2    ItemSpacing
    IGSharp_StyleVar_ItemInnerSpacing,         // ImVec2    ItemInnerSpacing
    IGSharp_StyleVar_IndentSpacing,            // float     IndentSpacing
    IGSharp_StyleVar_CellPadding,              // ImVec2    CellPadding
    IGSharp_StyleVar_ScrollbarSize,            // float     ScrollbarSize
    IGSharp_StyleVar_ScrollbarRounding,        // float     ScrollbarRounding
    IGSharp_StyleVar_ScrollbarPadding,         // float     ScrollbarPadding
    IGSharp_StyleVar_GrabMinSize,              // float     GrabMinSize
    IGSharp_StyleVar_GrabRounding,             // float     GrabRounding
    IGSharp_StyleVar_ImageRounding,            // float     ImageRounding
    IGSharp_StyleVar_ImageBorderSize,          // float     ImageBorderSize
    IGSharp_StyleVar_TabRounding,              // float     TabRounding
    IGSharp_StyleVar_TabBorderSize,            // float     TabBorderSize
    IGSharp_StyleVar_TabMinWidthBase,          // float     TabMinWidthBase
    IGSharp_StyleVar_TabMinWidthShrink,        // float     TabMinWidthShrink
    IGSharp_StyleVar_TabBarBorderSize,         // float     TabBarBorderSize
    IGSharp_StyleVar_TabBarOverlineSize,       // float     TabBarOverlineSize
    IGSharp_StyleVar_TableAngledHeadersAngle,  // float     TableAngledHeadersAngle
    IGSharp_StyleVar_TableAngledHeadersTextAlign,// ImVec2  TableAngledHeadersTextAlign
    IGSharp_StyleVar_TreeLinesSize,            // float     TreeLinesSize
    IGSharp_StyleVar_TreeLinesRounding,        // float     TreeLinesRounding
    IGSharp_StyleVar_MenuItemRounding,         // float     MenuItemRounding
    IGSharp_StyleVar_SelectableRounding,       // float     SelectableRounding
    IGSharp_StyleVar_DragDropTargetRounding,   // float     DragDropTargetRounding
    IGSharp_StyleVar_ButtonTextAlign,          // ImVec2    ButtonTextAlign
    IGSharp_StyleVar_SelectableTextAlign,      // ImVec2    SelectableTextAlign
    IGSharp_StyleVar_SeparatorSize,            // float     SeparatorSize
    IGSharp_StyleVar_SeparatorTextBorderSize,  // float     SeparatorTextBorderSize
    IGSharp_StyleVar_SeparatorTextAlign,       // ImVec2    SeparatorTextAlign
    IGSharp_StyleVar_SeparatorTextPadding,     // ImVec2    SeparatorTextPadding
    IGSharp_StyleVar_COUNT
} IGSharp_StyleVar;

// IGSharp_ButtonFlags
// Flags for InvisibleButton() [public subset; extended in imgui_internal.h].
// Passed to functions as plain int32_t. Values validated in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_ButtonFlags_None             = 0,
    IGSharp_ButtonFlags_MouseButtonLeft  = 1 << 0,  // React on left mouse button (default)
    IGSharp_ButtonFlags_MouseButtonRight = 1 << 1,  // React on right mouse button
    IGSharp_ButtonFlags_MouseButtonMiddle= 1 << 2,  // React on center mouse button
    IGSharp_ButtonFlags_MouseButtonMask_ = IGSharp_ButtonFlags_MouseButtonLeft | IGSharp_ButtonFlags_MouseButtonRight | IGSharp_ButtonFlags_MouseButtonMiddle, // [Internal]
    IGSharp_ButtonFlags_EnableNav        = 1 << 3,  // InvisibleButton(): do not disable navigation/tabbing. Otherwise disabled by default.
    IGSharp_ButtonFlags_AllowOverlap     = 1 << 12, // Hit testing will allow subsequent widgets to overlap this one.
} IGSharp_ButtonFlags;

// IGSharp_ColorEditFlags
// Flags for ColorEdit3/4(), ColorPicker3/4(), ColorButton(). ImGuiColorEditFlags.
// Mirrored from upstream Dear ImGui — validated per-value by static_assert in
// imgui_sharp_layout_check.cpp. Includes [Internal] mask values.
typedef enum {
    IGSharp_ColorEditFlags_None            = 0,
    IGSharp_ColorEditFlags_NoAlpha         = 1 << 1,   //              // ColorEdit, ColorPicker, ColorButton: ignore Alpha component (will only read 3 components from the input pointer).
    IGSharp_ColorEditFlags_NoPicker        = 1 << 2,   //              // ColorEdit: disable picker when clicking on color square.
    IGSharp_ColorEditFlags_NoOptions       = 1 << 3,   //              // ColorEdit: disable toggling options menu when right-clicking on inputs/small preview.
    IGSharp_ColorEditFlags_NoSmallPreview  = 1 << 4,   //              // ColorEdit, ColorPicker: disable color square preview next to the inputs. (e.g. to show only the inputs)
    IGSharp_ColorEditFlags_NoInputs        = 1 << 5,   //              // ColorEdit, ColorPicker: disable inputs sliders/text widgets (e.g. to show only the small preview color square).
    IGSharp_ColorEditFlags_NoTooltip       = 1 << 6,   //              // ColorEdit, ColorPicker, ColorButton: disable tooltip when hovering the preview.
    IGSharp_ColorEditFlags_NoLabel         = 1 << 7,   //              // ColorEdit, ColorPicker: disable display of inline text label (the label is still forwarded to the tooltip and picker).
    IGSharp_ColorEditFlags_NoSidePreview   = 1 << 8,   //              // ColorPicker: disable bigger color preview on right side of the picker, use small color square preview instead.
    IGSharp_ColorEditFlags_NoDragDrop      = 1 << 9,   //              // ColorEdit: disable drag and drop target/source. ColorButton: disable drag and drop source.
    IGSharp_ColorEditFlags_NoBorder        = 1 << 10,  //              // ColorButton: disable border (which is enforced by default)
    IGSharp_ColorEditFlags_NoColorMarkers  = 1 << 11,  //              // ColorEdit: disable rendering R/G/B/A color marker. May also be disabled globally by setting style.ColorMarkerSize = 0.
    IGSharp_ColorEditFlags_AlphaOpaque     = 1 << 12,  //              // ColorEdit, ColorPicker, ColorButton: disable alpha in the preview,. Contrary to _NoAlpha it may still be edited when calling ColorEdit4()/ColorPicker4(). For ColorButton() this does the same as _NoAlpha.
    IGSharp_ColorEditFlags_AlphaNoBg       = 1 << 13,  //              // ColorEdit, ColorPicker, ColorButton: disable rendering a checkerboard background behind transparent color.
    IGSharp_ColorEditFlags_AlphaPreviewHalf= 1 << 14,  //              // ColorEdit, ColorPicker, ColorButton: display half opaque / half transparent preview.
    IGSharp_ColorEditFlags_AlphaBar        = 1 << 18,  //              // ColorEdit, ColorPicker: show vertical alpha bar/gradient in picker.
    IGSharp_ColorEditFlags_HDR             = 1 << 19,  //              // (WIP) ColorEdit: Currently only disable 0.0f..1.0f limits in RGBA edition (note: you probably want to use IGSharp_ColorEditFlags_Float flag as well).
    IGSharp_ColorEditFlags_DisplayRGB      = 1 << 20,  // [Display]    // ColorEdit: override _display_ type among RGB/HSV/Hex. ColorPicker: select any combination using one or more of RGB/HSV/Hex.
    IGSharp_ColorEditFlags_DisplayHSV      = 1 << 21,  // [Display]    // "
    IGSharp_ColorEditFlags_DisplayHex      = 1 << 22,  // [Display]    // "
    IGSharp_ColorEditFlags_Uint8           = 1 << 23,  // [DataType]   // ColorEdit, ColorPicker, ColorButton: _display_ values formatted as 0..255.
    IGSharp_ColorEditFlags_Float           = 1 << 24,  // [DataType]   // ColorEdit, ColorPicker, ColorButton: _display_ values formatted as 0.0f..1.0f floats instead of 0..255 integers. No round-trip of value via integers.
    IGSharp_ColorEditFlags_PickerHueBar    = 1 << 25,  // [Picker]     // ColorPicker: bar for Hue, rectangle for Sat/Value.
    IGSharp_ColorEditFlags_PickerHueWheel  = 1 << 26,  // [Picker]     // ColorPicker: wheel for Hue, triangle for Sat/Value.
    IGSharp_ColorEditFlags_PickerNoRotate  = 1 << 27,  // [Picker]     // ColorPicker: disable rotating Sat/Value triangle. Best set in io.ConfigColorEditFlags once.
    IGSharp_ColorEditFlags_InputRGB        = 1 << 28,  // [Input]      // ColorEdit, ColorPicker: input and output data in RGB format.
    IGSharp_ColorEditFlags_InputHSV        = 1 << 29,  // [Input]      // ColorEdit, ColorPicker: input and output data in HSV format.
    IGSharp_ColorEditFlags_DefaultOptions_ = IGSharp_ColorEditFlags_Uint8 | IGSharp_ColorEditFlags_DisplayRGB | IGSharp_ColorEditFlags_InputRGB | IGSharp_ColorEditFlags_PickerHueBar,
    IGSharp_ColorEditFlags_AlphaMask_      = IGSharp_ColorEditFlags_NoAlpha | IGSharp_ColorEditFlags_AlphaOpaque | IGSharp_ColorEditFlags_AlphaNoBg | IGSharp_ColorEditFlags_AlphaPreviewHalf,
    IGSharp_ColorEditFlags_DisplayMask_    = IGSharp_ColorEditFlags_DisplayRGB | IGSharp_ColorEditFlags_DisplayHSV | IGSharp_ColorEditFlags_DisplayHex,
    IGSharp_ColorEditFlags_DataTypeMask_   = IGSharp_ColorEditFlags_Uint8 | IGSharp_ColorEditFlags_Float,
    IGSharp_ColorEditFlags_PickerMask_     = IGSharp_ColorEditFlags_PickerHueWheel | IGSharp_ColorEditFlags_PickerHueBar,
    IGSharp_ColorEditFlags_InputMask_      = IGSharp_ColorEditFlags_InputRGB | IGSharp_ColorEditFlags_InputHSV,
} IGSharp_ColorEditFlags;

// IGSharp_SliderFlags
// Flags for DragFloat(), DragInt(), SliderFloat(), SliderInt() etc.
// Used as 'int32_t' flags in those functions' wrappers. Mirrored from upstream;
// validated per-value by static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_SliderFlags_None            = 0,
    IGSharp_SliderFlags_Logarithmic     = 1 << 5,   // Make the widget logarithmic (linear otherwise).
    IGSharp_SliderFlags_NoRoundToFormat = 1 << 6,   // Disable rounding underlying value to match precision of the display format string.
    IGSharp_SliderFlags_NoInput         = 1 << 7,   // Disable Ctrl+Click or Enter key allowing to input text directly into the widget.
    IGSharp_SliderFlags_WrapAround      = 1 << 8,   // Enable wrapping around from max to min and from min to max (DragXXX() only for now).
    IGSharp_SliderFlags_ClampOnInput    = 1 << 9,   // Clamp value to min/max bounds when input manually with Ctrl+Click.
    IGSharp_SliderFlags_ClampZeroRange  = 1 << 10,  // Clamp even if min==max==0.0f.
    IGSharp_SliderFlags_NoSpeedTweaks   = 1 << 11,  // Disable keyboard modifiers altering tweak speed.
    IGSharp_SliderFlags_ColorMarkers    = 1 << 12,  // DragScalarN(), SliderScalarN(): Draw R/G/B/A color markers on each component.
    IGSharp_SliderFlags_AlwaysClamp     = IGSharp_SliderFlags_ClampOnInput | IGSharp_SliderFlags_ClampZeroRange,
    IGSharp_SliderFlags_InvalidMask_    = 0x7000000F,   // [Internal] Bits used to detect a miscast 'float power' legacy argument.
} IGSharp_SliderFlags;

// IGSharp_MouseButton
typedef enum {
    IGSharp_MouseButton_Left = 0,
    IGSharp_MouseButton_Right = 1,
    IGSharp_MouseButton_Middle = 2,
    IGSharp_MouseButton_COUNT = 5,
} IGSharp_MouseButton;

// IGSharp_MouseCursor
typedef enum {
    IGSharp_MouseCursor_None = -1,
    IGSharp_MouseCursor_Arrow = 0,
    IGSharp_MouseCursor_TextInput,         // When hovering over InputText, etc.
    IGSharp_MouseCursor_ResizeAll,         // (Unused by Dear ImGui functions)
    IGSharp_MouseCursor_ResizeNS,          // When hovering over a horizontal border
    IGSharp_MouseCursor_ResizeEW,          // When hovering over a vertical border or a column
    IGSharp_MouseCursor_ResizeNESW,        // When hovering over the bottom-left corner of a window
    IGSharp_MouseCursor_ResizeNWSE,        // When hovering over the bottom-right corner of a window
    IGSharp_MouseCursor_Hand,              // (Unused by Dear ImGui functions. Use for e.g. hyperlinks)
    IGSharp_MouseCursor_Wait,              // When waiting for something to process/load.
    IGSharp_MouseCursor_Progress,          // When waiting for something to process/load, but application is still interactive.
    IGSharp_MouseCursor_NotAllowed,        // When hovering something with disallowed interaction. Usually a crossed circle.
    IGSharp_MouseCursor_COUNT
} IGSharp_MouseCursor;

// IGSharp_MouseSource
// Enumeration for AddMouseSourceEvent() actual mouse input source (mirror of ImGuiMouseSource).
typedef enum {
    IGSharp_MouseSource_Mouse = 0,      // Input is coming from an actual mouse.
    IGSharp_MouseSource_TouchScreen,    // Input is coming from a touch screen (no hovering prior to initial press, less precise initial press aiming, dual-axis wheeling possible).
    IGSharp_MouseSource_Pen,            // Input is coming from a pressure/magnetic pen (often used in conjunction with high-sampling rates).
    IGSharp_MouseSource_COUNT,
} IGSharp_MouseSource;

// IGSharp_Cond
// Mirrored from upstream ImGuiCond_. A condition for many Set*() functions.
// Treat as a regular enum: do NOT combine values with binary operators.
// Values validated per-value by static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_Cond_None         = 0,        // No condition (always set the variable), same as _Always
    IGSharp_Cond_Always       = 1 << 0,   // No condition (always set the variable), same as _None
    IGSharp_Cond_Once         = 1 << 1,   // Set the variable once per runtime session (only the first call will succeed)
    IGSharp_Cond_FirstUseEver = 1 << 2,   // Set the variable if the object/window has no persistently saved data (no entry in .ini file)
    IGSharp_Cond_Appearing    = 1 << 3,   // Set the variable if the object/window is appearing after being hidden/inactive (or the first time)
} IGSharp_Cond;

//-----------------------------------------------------------------------------
// [SECTION] Tables API flags and structures (ImGuiTableFlags, ImGuiTableColumnFlags, ImGuiTableRowFlags, ImGuiTableBgTarget, ImGuiTableSortSpecs, ImGuiTableColumnSortSpecs)
//-----------------------------------------------------------------------------

// IGSharp_TableFlags
// Flags for IGSharp_BeginTable(). Mirrored from ImGuiTableFlags_.
// Values must match upstream exactly — validated per-value by static_assert
// in imgui_sharp_layout_check.cpp. Passed to functions as plain int32_t.
typedef enum {
    // Features
    IGSharp_TableFlags_None                       = 0,
    IGSharp_TableFlags_Resizable                  = 1 << 0,   // Enable resizing columns.
    IGSharp_TableFlags_Reorderable                = 1 << 1,   // Enable reordering columns in header row.
    IGSharp_TableFlags_Hideable                   = 1 << 2,   // Enable hiding/disabling columns in context menu.
    IGSharp_TableFlags_Sortable                   = 1 << 3,   // Enable sorting. Call TableGetSortSpecs() to obtain sort specs.
    IGSharp_TableFlags_NoSavedSettings            = 1 << 4,   // Disable persisting columns order, width, visibility and sort settings in the .ini file.
    IGSharp_TableFlags_ContextMenuInBody          = 1 << 5,   // Right-click on columns body/contents will also display table context menu.
    // Decorations
    IGSharp_TableFlags_RowBg                      = 1 << 6,   // Set each RowBg color with ImGuiCol_TableRowBg or ImGuiCol_TableRowBgAlt.
    IGSharp_TableFlags_BordersInnerH              = 1 << 7,   // Draw horizontal borders between rows.
    IGSharp_TableFlags_BordersOuterH              = 1 << 8,   // Draw horizontal borders at the top and bottom.
    IGSharp_TableFlags_BordersInnerV              = 1 << 9,   // Draw vertical borders between columns.
    IGSharp_TableFlags_BordersOuterV              = 1 << 10,  // Draw vertical borders on the left and right sides.
    IGSharp_TableFlags_BordersH                   = IGSharp_TableFlags_BordersInnerH | IGSharp_TableFlags_BordersOuterH, // Draw horizontal borders.
    IGSharp_TableFlags_BordersV                   = IGSharp_TableFlags_BordersInnerV | IGSharp_TableFlags_BordersOuterV, // Draw vertical borders.
    IGSharp_TableFlags_BordersInner               = IGSharp_TableFlags_BordersInnerV | IGSharp_TableFlags_BordersInnerH, // Draw inner borders.
    IGSharp_TableFlags_BordersOuter               = IGSharp_TableFlags_BordersOuterV | IGSharp_TableFlags_BordersOuterH, // Draw outer borders.
    IGSharp_TableFlags_Borders                    = IGSharp_TableFlags_BordersInner | IGSharp_TableFlags_BordersOuter,   // Draw all borders.
    IGSharp_TableFlags_NoBordersInBody            = 1 << 11,  // [ALPHA] Disable vertical borders in columns Body (borders will always appear in Headers).
    IGSharp_TableFlags_NoBordersInBodyUntilResize = 1 << 12,  // [ALPHA] Disable vertical borders in columns Body until hovered for resize.
    // Sizing Policy (read above for defaults)
    IGSharp_TableFlags_SizingFixedFit             = 1 << 13,  // Columns default to _WidthFixed or _WidthAuto, matching contents width.
    IGSharp_TableFlags_SizingFixedSame            = 2 << 13,  // Columns default to _WidthFixed or _WidthAuto, matching the maximum contents width of all columns.
    IGSharp_TableFlags_SizingStretchProp          = 3 << 13,  // Columns default to _WidthStretch with default weights proportional to each columns contents widths.
    IGSharp_TableFlags_SizingStretchSame          = 4 << 13,  // Columns default to _WidthStretch with default weights all equal.
    // Sizing Extra Options
    IGSharp_TableFlags_NoHostExtendX              = 1 << 16,  // Make outer width auto-fit to columns, overriding outer_size.x value.
    IGSharp_TableFlags_NoHostExtendY              = 1 << 17,  // Make outer height stop exactly at outer_size.y.
    IGSharp_TableFlags_NoKeepColumnsVisible       = 1 << 18,  // Disable keeping column always minimally visible when ScrollX is off.
    IGSharp_TableFlags_PreciseWidths              = 1 << 19,  // Disable distributing remainder width to stretched columns.
    // Clipping
    IGSharp_TableFlags_NoClip                     = 1 << 20,  // Disable clipping rectangle for every individual columns.
    // Padding
    IGSharp_TableFlags_PadOuterX                  = 1 << 21,  // Default if BordersOuterV is on. Enable outermost padding.
    IGSharp_TableFlags_NoPadOuterX                = 1 << 22,  // Default if BordersOuterV is off. Disable outermost padding.
    IGSharp_TableFlags_NoPadInnerX                = 1 << 23,  // Disable inner padding between columns.
    // Scrolling
    IGSharp_TableFlags_ScrollX                    = 1 << 24,  // Enable horizontal scrolling. Require 'outer_size' parameter of BeginTable() to specify the container size.
    IGSharp_TableFlags_ScrollY                    = 1 << 25,  // Enable vertical scrolling.
    // Sorting
    IGSharp_TableFlags_SortMulti                  = 1 << 26,  // Hold shift when clicking headers to sort on multiple column.
    IGSharp_TableFlags_SortTristate               = 1 << 27,  // Allow no sorting, disable default sorting.
    // Miscellaneous
    IGSharp_TableFlags_HighlightHoveredColumn     = 1 << 28,  // Highlight column headers when hovered.
} IGSharp_TableFlags;

// IGSharp_TableColumnFlags
// Flags for IGSharp_TableSetupColumn(). Mirror of enum ImGuiTableColumnFlags_.
// Internal masks (WidthMask_/IndentMask_/StatusMask_/NoDirectResize_) are omitted.
typedef enum {
    // Input configuration flags
    IGSharp_TableColumnFlags_None                  = 0,
    IGSharp_TableColumnFlags_Disabled              = 1 << 0,   // Overriding/master disable flag: hide column, won't show in context menu (unlike calling TableSetColumnEnabled() which manipulates the user accessible state)
    IGSharp_TableColumnFlags_DefaultHide           = 1 << 1,   // Default as a hidden/disabled column.
    IGSharp_TableColumnFlags_DefaultSort           = 1 << 2,   // Default as a sorting column.
    IGSharp_TableColumnFlags_WidthStretch          = 1 << 3,   // Column will stretch. Preferable with horizontal scrolling disabled (default if table sizing policy is _SizingStretchSame or _SizingStretchProp).
    IGSharp_TableColumnFlags_WidthFixed            = 1 << 4,   // Column will not stretch. Preferable with horizontal scrolling enabled (default if table sizing policy is _SizingFixedFit and table is resizable).
    IGSharp_TableColumnFlags_NoResize              = 1 << 5,   // Disable manual resizing.
    IGSharp_TableColumnFlags_NoReorder             = 1 << 6,   // Disable manual reordering this column, this will also prevent other columns from crossing over this column.
    IGSharp_TableColumnFlags_NoHide                = 1 << 7,   // Disable ability to hide/disable this column.
    IGSharp_TableColumnFlags_NoClip                = 1 << 8,   // Disable clipping for this column (all NoClip columns will render in a same draw command).
    IGSharp_TableColumnFlags_NoSort                = 1 << 9,   // Disable ability to sort on this field (even if ImGuiTableFlags_Sortable is set on the table).
    IGSharp_TableColumnFlags_NoSortAscending       = 1 << 10,  // Disable ability to sort in the ascending direction.
    IGSharp_TableColumnFlags_NoSortDescending      = 1 << 11,  // Disable ability to sort in the descending direction.
    IGSharp_TableColumnFlags_NoHeaderLabel         = 1 << 12,  // TableHeadersRow() will submit an empty label for this column. Convenient for some small columns. Name will still appear in context menu or in angled headers. You may append into this cell by calling TableSetColumnIndex() right after the TableHeadersRow() call.
    IGSharp_TableColumnFlags_NoHeaderWidth         = 1 << 13,  // Disable header text width contribution to automatic column width.
    IGSharp_TableColumnFlags_PreferSortAscending   = 1 << 14,  // Make the initial sort direction Ascending when first sorting on this column (default).
    IGSharp_TableColumnFlags_PreferSortDescending  = 1 << 15,  // Make the initial sort direction Descending when first sorting on this column.
    IGSharp_TableColumnFlags_IndentEnable          = 1 << 16,  // Use current Indent value when entering cell (default for column 0).
    IGSharp_TableColumnFlags_IndentDisable         = 1 << 17,  // Ignore current Indent value when entering cell (default for columns > 0). Indentation changes _within_ the cell will still be honored.
    IGSharp_TableColumnFlags_AngledHeader          = 1 << 18,  // TableHeadersRow() will submit an angled header row for this column. Note this will add an extra row.

    // Output status flags, read-only via IGSharp_TableGetColumnFlags()
    IGSharp_TableColumnFlags_IsEnabled             = 1 << 24,  // Status: is enabled == not hidden by user/api (referred to as "Hide" in _DefaultHide and _NoHide) flags.
    IGSharp_TableColumnFlags_IsVisible             = 1 << 25,  // Status: is visible == is enabled AND not clipped by scrolling.
    IGSharp_TableColumnFlags_IsSorted              = 1 << 26,  // Status: is currently part of the sort specs
    IGSharp_TableColumnFlags_IsHovered             = 1 << 27,  // Status: is hovered by mouse
} IGSharp_TableColumnFlags;

// IGSharp_TableRowFlags
// Flags for IGSharp_TableNextRow(). Mirrored from upstream ImGuiTableRowFlags_.
// Validated per-value by static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_TableRowFlags_None    = 0,
    IGSharp_TableRowFlags_Headers = 1 << 0,  // Identify header row
} IGSharp_TableRowFlags;

// IGSharp_TableBgTarget
// Enum for IGSharp_TableSetBgColor()
typedef enum {
    IGSharp_TableBgTarget_None  = 0,
    IGSharp_TableBgTarget_RowBg0 = 1, // Set row background color 0 (generally used for background, automatically set when ImGuiTableFlags_RowBg is used)
    IGSharp_TableBgTarget_RowBg1 = 2, // Set row background color 1 (generally used for selection marking)
    IGSharp_TableBgTarget_CellBg = 3, // Set cell background color (top-most color)
} IGSharp_TableBgTarget;

// ImGuiTableSortSpecs (opaque; obtain via IGSharp_TableGetSortSpecs())
IGSHARP_API int32_t                           IGSHARP_CALL IGSharp_TableSortSpecs_GetSpecsCount(IGSharp_TableSortSpecs* specs);
IGSHARP_API IGSharp_TableColumnSortSpecs* IGSHARP_CALL IGSharp_TableSortSpecs_GetSpec(IGSharp_TableSortSpecs* specs, int32_t index);
IGSHARP_API bool                          IGSHARP_CALL IGSharp_TableSortSpecs_GetSpecsDirty(IGSharp_TableSortSpecs* specs);
IGSHARP_API void                          IGSHARP_CALL IGSharp_TableSortSpecs_SetSpecsDirty(IGSharp_TableSortSpecs* specs, bool v);

// ImGuiTableColumnSortSpecs (opaque; obtain via IGSharp_TableSortSpecs_GetSpec())
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_TableColumnSortSpecs_GetColumnUserID(IGSharp_TableColumnSortSpecs* spec);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_TableColumnSortSpecs_GetColumnIndex(IGSharp_TableColumnSortSpecs* spec);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_TableColumnSortSpecs_GetSortOrder(IGSharp_TableColumnSortSpecs* spec);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_TableColumnSortSpecs_GetSortDirection(IGSharp_TableColumnSortSpecs* spec);

//-----------------------------------------------------------------------------
// [SECTION] Helpers: Debug log, memory allocations macros, ImVector<>
//-----------------------------------------------------------------------------
// (no C wrappers: IMGUI_DEBUG_LOG/IM_ALLOC macros and ImVector<> are C++-side utilities.
//  ImVector<T> members are expanded inline as _Size/_Capacity/_Data field triplets in
//  mirror structs, or exposed via accessor functions.)
//-----------------------------------------------------------------------------
// [SECTION] ImGuiStyle
//-----------------------------------------------------------------------------
// Layout-compatible C mirror of Dear ImGui's ImGuiStyle. Verified at compile
// time in src/imgui_sharp_layout_check.cpp.
// Obtain a pointer with IGSharp_GetStyle() and read/write fields directly.
// The single member function (ScaleAllSizes) is exported as a free function
// IGSharp_Style_ScaleAllSizes taking IGSharp_Style* as the first argument.
//-----------------------------------------------------------------------------

IGSHARP_API void IGSHARP_CALL IGSharp_Style_Init(IGSharp_Style* style);

struct IGSharp_Style {
    // Font scaling
    float        FontSizeBase;
    float        FontScaleMain;
    float        FontScaleDpi;

    float        Alpha;
    float        DisabledAlpha;
    IGSharp_Vec2 WindowPadding;
    float        WindowRounding;
    float        WindowBorderSize;
    float        WindowBorderHoverPadding;
    IGSharp_Vec2 WindowMinSize;
    IGSharp_Vec2 WindowTitleAlign;
    int32_t          WindowMenuButtonPosition;       // ImGuiDir
    float        ChildRounding;
    float        ChildBorderSize;
    float        PopupRounding;
    float        PopupBorderSize;
    IGSharp_Vec2 FramePadding;
    float        FrameRounding;
    float        FrameBorderSize;
    IGSharp_Vec2 ItemSpacing;
    IGSharp_Vec2 ItemInnerSpacing;
    IGSharp_Vec2 CellPadding;
    IGSharp_Vec2 TouchExtraPadding;
    float        IndentSpacing;
    float        ColumnsMinSpacing;
    float        ScrollbarSize;
    float        ScrollbarRounding;
    float        ScrollbarPadding;
    float        GrabMinSize;
    float        GrabRounding;
    float        LogSliderDeadzone;
    float        ImageRounding;
    float        ImageBorderSize;
    float        TabRounding;
    float        TabBorderSize;
    float        TabMinWidthBase;
    float        TabMinWidthShrink;
    float        TabCloseButtonMinWidthSelected;
    float        TabCloseButtonMinWidthUnselected;
    float        TabBarBorderSize;
    float        TabBarOverlineSize;
    float        TableAngledHeadersAngle;
    IGSharp_Vec2 TableAngledHeadersTextAlign;
    int32_t          TreeLinesFlags;                 // ImGuiTreeNodeFlags
    float        TreeLinesSize;
    float        TreeLinesRounding;
    float        MenuItemRounding;
    float        SelectableRounding;
    float        DragDropTargetRounding;
    float        DragDropTargetBorderSize;
    float        DragDropTargetPadding;
    float        ColorMarkerSize;
    int32_t          ColorButtonPosition;            // ImGuiDir
    IGSharp_Vec2 ButtonTextAlign;
    IGSharp_Vec2 SelectableTextAlign;
    float        InputTextCursorSize;
    float        SeparatorSize;
    float        SeparatorTextBorderSize;
    IGSharp_Vec2 SeparatorTextAlign;
    IGSharp_Vec2 SeparatorTextPadding;
    IGSharp_Vec2 DisplayWindowPadding;
    IGSharp_Vec2 DisplaySafeAreaPadding;
    float        MouseCursorScale;
    bool         AntiAliasedLines;
    bool         AntiAliasedLineEnds;
    bool         AntiAliasedFill;
    float        CurveTessellationMaxError;
    float        CircleTessellationMaxError;

    // Colors
    IGSharp_Vec4 Colors[IGSharp_Col_COUNT];

    // Behaviors
    float        HoverStationaryDelay;
    float        HoverDelayShort;
    float        HoverDelayNormal;
    int32_t          HoverFlagsForTooltipMouse;      // ImGuiHoveredFlags
    int32_t          HoverFlagsForTooltipNav;        // ImGuiHoveredFlags

    // [Internal] Maintained by Dear ImGui — do not rely on layout staying stable across versions.
    float        _MainScale;
    float        _NextFrameFontSizeBase;
};

IGSHARP_API void IGSHARP_CALL IGSharp_Style_ScaleAllSizes(IGSharp_Style* style, float scale);
//-----------------------------------------------------------------------------
// [SECTION] ImGuiIO
//-----------------------------------------------------------------------------
// Layout-compatible C mirror of Dear ImGui's ImGuiIO. Field order, types and
// padding must match upstream exactly; verified at compile time in
// src/imgui_sharp_layout_check.cpp via sizeof + offsetof on every field.
// Obtain a pointer with IGSharp_GetIO() and read/write fields directly. The
// few member functions that ImGuiIO exposes (event queue, ClearInputKeys,
// etc.) are exported as IGSharp_IO_* free functions taking IGSharp_IO* as the
// first argument.
//-----------------------------------------------------------------------------

// IGSharp_KeyData: mirror of upstream ImGuiKeyData (key/analog state, stored in IGSharp_IO.KeysData[]).
typedef struct {
    bool  Down;
    float DownDuration;
    float DownDurationPrev;
    float AnalogValue;
} IGSharp_KeyData;

struct IGSharp_IO {
    // Configuration
    int32_t            ConfigFlags;                 // ImGuiConfigFlags
    int32_t            BackendFlags;                // ImGuiBackendFlags
    IGSharp_Vec2   DisplaySize;
    IGSharp_Vec2   DisplayFramebufferScale;
    float          DeltaTime;
    float          IniSavingRate;
    const char*    IniFilename;
    const char*    LogFilename;
    void*          UserData;

    // Font system
    IGSharp_FontAtlas* Fonts;
    IGSharp_Font*  FontDefault;
    bool           FontAllowUserScaling;

    // Keyboard/Gamepad navigation options
    bool           ConfigNavSwapGamepadButtons;
    bool           ConfigNavMoveSetMousePos;
    bool           ConfigNavCaptureKeyboard;
    bool           ConfigNavEscapeClearFocusItem;
    bool           ConfigNavEscapeClearFocusWindow;
    bool           ConfigNavCursorVisibleAuto;
    bool           ConfigNavCursorVisibleAlways;

    // Widget options
    bool           ConfigMacOSXBehaviors;
    bool           ConfigInputTrickleEventQueue;
    bool           ConfigInputTextCursorBlink;
    bool           ConfigInputTextEnterKeepActive;
    int32_t            ConfigColorEditFlags;           // ImGuiColorEditFlags
    bool           ConfigDragClickToInputText;
    bool           ConfigWindowsResizeFromEdges;
    bool           ConfigWindowsMoveFromTitleBarOnly;
    bool           ConfigWindowsCopyContentsWithCtrlC;
    bool           ConfigScrollbarScrollByPage;

    // Ini settings
    bool           ConfigIniSettingsSaveLastUsedDate;
    int32_t            ConfigIniSettingsAutoDiscardMonths;
    bool           ConfigDebugIniSettings;

    // Miscellaneous options
    bool           MouseDrawCursor;
    float          ConfigMemoryCompactTimer;

    // Inputs behaviors
    float          MouseDoubleClickTime;
    float          MouseDoubleClickMaxDist;
    float          MouseSingleClickDelay;
    float          MouseDragThreshold;
    float          KeyRepeatDelay;
    float          KeyRepeatRate;

    // Debug options
    bool           ConfigErrorRecovery;
    bool           ConfigErrorRecoveryEnableAssert;
    bool           ConfigErrorRecoveryEnableDebugLog;
    bool           ConfigErrorRecoveryEnableTooltip;
    bool           ConfigDebugIsDebuggerPresent;
    bool           ConfigDebugHighlightIdConflicts;
    bool           ConfigDebugHighlightIdConflictsShowItemPicker;
    bool           ConfigDebugBeginReturnValueOnce;
    bool           ConfigDebugBeginReturnValueLoop;
    bool           ConfigDebugIgnoreFocusLoss;
    bool           ConfigDebugDrawListDefaultsToStrokeLegacy;

    // Platform identifiers (set by backend)
    const char*    BackendPlatformName;
    const char*    BackendRendererName;
    void*          BackendPlatformUserData;
    void*          BackendRendererUserData;
    void*          BackendLanguageUserData;

    // Output (updated by NewFrame()/EndFrame()/Render())
    bool           WantCaptureMouse;
    bool           WantCaptureKeyboard;
    bool           WantTextInput;
    bool           WantSetMousePos;
    bool           WantSaveIniSettings;
    bool           NavActive;
    bool           NavVisible;
    float          Framerate;
    int32_t            MetricsRenderVertices;
    int32_t            MetricsRenderIndices;
    int32_t            MetricsRenderWindows;
    int32_t            MetricsActiveWindows;
    IGSharp_Vec2   MouseDelta;

    // [Internal] Maintained by Dear ImGui — forward compatibility not guaranteed.
    IGSharp_Context* Ctx;
    IGSharp_Vec2     MousePos;
    bool             MouseDown[5];
    float            MouseWheel;
    float            MouseWheelH;
    int32_t              MouseSource;                // ImGuiMouseSource
    bool             KeyCtrl;
    bool             KeyShift;
    bool             KeyAlt;
    bool             KeySuper;
    int32_t              KeyMods;                    // ImGuiKeyChord
    IGSharp_KeyData  KeysData[IGSharp_Key_NamedKey_COUNT];
    bool             WantCaptureMouseUnlessPopupClose;
    IGSharp_Vec2     MousePosPrev;
    IGSharp_Vec2     MouseClickedPos[5];
    double           MouseClickedTime[5];
    bool             MouseClicked[5];
    bool             MouseDoubleClicked[5];
    uint16_t   MouseClickedCount[5];       // ImU16
    uint16_t   MouseClickedLastCount[5];   // ImU16
    bool             MouseReleased[5];
    double           MouseReleasedTime[5];
    bool             MouseDownOwned[5];
    bool             MouseDownOwnedUnlessPopupClose[5];
    bool             MouseWheelRequestAxisSwap;
    bool             MouseCtrlLeftAsRightClick;
    float            MouseDownDuration[5];
    float            MouseDownDurationPrev[5];
    float            MouseDragMaxDistanceSqr[5];
    float            PenPressure;
    bool             AppFocusLost;
    bool             AppAcceptingEvents;
    uint16_t   InputQueueSurrogate;        // ImWchar16

    // ImVector<ImWchar> InputQueueCharacters expanded to its three on-disk fields.
    // ImVector<T> layout is { int32_t Size; int32_t Capacity; T* Data; } — verified by static_assert.
    int32_t              InputQueueCharacters_Size;
    int32_t              InputQueueCharacters_Capacity;
    uint16_t*  InputQueueCharacters_Data;
};

// Wrap ImGuiIO's C++ member functions; pass the IGSharp_IO* you got from IGSharp_GetIO().
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddKeyEvent(IGSharp_IO* io, int32_t key, bool down);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddKeyAnalogEvent(IGSharp_IO* io, int32_t key, bool down, float v);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddMousePosEvent(IGSharp_IO* io, float x, float y);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddMouseButtonEvent(IGSharp_IO* io, int32_t button, bool down);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddMouseWheelEvent(IGSharp_IO* io, float wheel_x, float wheel_y);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddMouseSourceEvent(IGSharp_IO* io, int32_t source);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddFocusEvent(IGSharp_IO* io, bool focused);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddInputCharacter(IGSharp_IO* io, uint32_t c);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddInputCharacterUTF16(IGSharp_IO* io, uint16_t c);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_AddInputCharactersUTF8(IGSharp_IO* io, const char* str);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_SetKeyEventNativeData(IGSharp_IO* io, int32_t key, int32_t native_keycode, int32_t native_scancode, int32_t native_legacy_index);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_SetAppAcceptingEvents(IGSharp_IO* io, bool accepting);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_ClearEventsQueue(IGSharp_IO* io);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_ClearInputKeys(IGSharp_IO* io);
IGSHARP_API void IGSHARP_CALL IGSharp_IO_ClearInputMouse(IGSharp_IO* io);

//-----------------------------------------------------------------------------
// [SECTION] Misc data structures (ImGuiInputTextCallbackData, ImGuiSizeCallbackData, ImGuiPayload)
//-----------------------------------------------------------------------------

// ImGuiInputTextCallbackData: Field Accessors
IGSHARP_API IGSharp_Context* IGSHARP_CALL IGSharp_InputTextCallbackData_GetCtx(IGSharp_InputTextCallbackData* data);    // ImGuiContext* (-> IGSharp_Context*; for IGSharp_SetCurrentContext in multi-context apps)
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_InputTextCallbackData_GetEventFlag(IGSharp_InputTextCallbackData* data);
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_InputTextCallbackData_GetFlags(IGSharp_InputTextCallbackData* data);
IGSHARP_API void*            IGSHARP_CALL IGSharp_InputTextCallbackData_GetUserData(IGSharp_InputTextCallbackData* data);
IGSHARP_API uint32_t     IGSHARP_CALL IGSharp_InputTextCallbackData_GetID(IGSharp_InputTextCallbackData* data);
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_InputTextCallbackData_GetEventKey(IGSharp_InputTextCallbackData* data);
IGSHARP_API uint16_t   IGSHARP_CALL IGSharp_InputTextCallbackData_GetEventChar(IGSharp_InputTextCallbackData* data);
IGSHARP_API void             IGSHARP_CALL IGSharp_InputTextCallbackData_SetEventChar(IGSharp_InputTextCallbackData* data, uint16_t c);
IGSHARP_API bool             IGSHARP_CALL IGSharp_InputTextCallbackData_GetEventActivated(IGSharp_InputTextCallbackData* data);
IGSHARP_API bool             IGSHARP_CALL IGSharp_InputTextCallbackData_GetBufDirty(IGSharp_InputTextCallbackData* data);
IGSHARP_API void             IGSHARP_CALL IGSharp_InputTextCallbackData_SetBufDirty(IGSharp_InputTextCallbackData* data, bool v);
IGSHARP_API char*            IGSHARP_CALL IGSharp_InputTextCallbackData_GetBuf(IGSharp_InputTextCallbackData* data);
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_InputTextCallbackData_GetBufTextLen(IGSharp_InputTextCallbackData* data);
IGSHARP_API void             IGSHARP_CALL IGSharp_InputTextCallbackData_SetBufTextLen(IGSharp_InputTextCallbackData* data, int32_t v);
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_InputTextCallbackData_GetBufSize(IGSharp_InputTextCallbackData* data);
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_InputTextCallbackData_GetCursorPos(IGSharp_InputTextCallbackData* data);
IGSHARP_API void             IGSHARP_CALL IGSharp_InputTextCallbackData_SetCursorPos(IGSharp_InputTextCallbackData* data, int32_t v);
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_InputTextCallbackData_GetSelectionStart(IGSharp_InputTextCallbackData* data);
IGSHARP_API void             IGSHARP_CALL IGSharp_InputTextCallbackData_SetSelectionStart(IGSharp_InputTextCallbackData* data, int32_t v);
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_InputTextCallbackData_GetSelectionEnd(IGSharp_InputTextCallbackData* data);
IGSHARP_API void             IGSHARP_CALL IGSharp_InputTextCallbackData_SetSelectionEnd(IGSharp_InputTextCallbackData* data, int32_t v);

// ImGuiInputTextCallbackData: Helper Methods
IGSHARP_API void IGSHARP_CALL IGSharp_InputTextCallbackData_DeleteChars(IGSharp_InputTextCallbackData* data, int32_t pos, int32_t bytes_count);
IGSHARP_API void IGSHARP_CALL IGSharp_InputTextCallbackData_InsertChars(IGSharp_InputTextCallbackData* data, int32_t pos, const char* text, size_t text_length);
IGSHARP_API void IGSHARP_CALL IGSharp_InputTextCallbackData_SelectAll(IGSharp_InputTextCallbackData* data);
IGSHARP_API void IGSHARP_CALL IGSharp_InputTextCallbackData_SetSelection(IGSharp_InputTextCallbackData* data, int32_t s, int32_t e);
IGSHARP_API void IGSHARP_CALL IGSharp_InputTextCallbackData_ClearSelection(IGSharp_InputTextCallbackData* data);
IGSHARP_API bool IGSHARP_CALL IGSharp_InputTextCallbackData_HasSelection(IGSharp_InputTextCallbackData* data);

// ImGuiInputTextCallbackData: Resize Helpers
IGSHARP_API void IGSHARP_CALL IGSharp_InputTextCallbackData_SetBuf(IGSharp_InputTextCallbackData* data, char* buf);
IGSHARP_API void IGSHARP_CALL IGSharp_InputTextCallbackData_SetBufSize(IGSharp_InputTextCallbackData* data, int32_t size);
IGSHARP_API void IGSHARP_CALL IGSharp_InputTextCallbackData_ResizeBuf(IGSharp_InputTextCallbackData* data, char* new_buf, int32_t new_buf_size);

// ImGuiSizeCallbackData accessors
// --- ImGuiSizeCallbackData: Field Accessors ---
// Delivered as a pointer to the SetNextWindowSizeConstraints() callback (accessed via opaque void*).
IGSHARP_API void*        IGSHARP_CALL IGSharp_SizeCallbackData_GetUserData(IGSharp_SizeCallbackData* data);      // Read-only.
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_SizeCallbackData_GetPos(IGSharp_SizeCallbackData* data);          // Read-only.
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_SizeCallbackData_GetCurrentSize(IGSharp_SizeCallbackData* data);  // Read-only.
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_SizeCallbackData_GetDesiredSize(IGSharp_SizeCallbackData* data);  // Read-write.
IGSHARP_API void         IGSHARP_CALL IGSharp_SizeCallbackData_SetDesiredSize(IGSharp_SizeCallbackData* data, IGSharp_Vec2 v);

// ImGuiPayload accessors
IGSHARP_API void*       IGSHARP_CALL IGSharp_Payload_GetData(IGSharp_Payload* payload);
IGSHARP_API int32_t         IGSHARP_CALL IGSharp_Payload_GetDataSize(IGSharp_Payload* payload);
IGSHARP_API const char* IGSHARP_CALL IGSharp_Payload_GetDataType(IGSharp_Payload* payload);
IGSHARP_API bool        IGSHARP_CALL IGSharp_Payload_IsDataType(IGSharp_Payload* payload, const char* type);
IGSHARP_API bool        IGSHARP_CALL IGSharp_Payload_IsPreview(IGSharp_Payload* payload);
IGSHARP_API bool        IGSHARP_CALL IGSharp_Payload_IsDelivery(IGSharp_Payload* payload);

//-----------------------------------------------------------------------------
// [SECTION] Helpers (ImGuiOnceUponAFrame, ImGuiTextFilter, ImGuiTextBuffer, ImGuiStorage, ImGuiListClipper, Math Operators, ImColor)
//-----------------------------------------------------------------------------

// ImGuiOnceUponAFrame
IGSHARP_API IGSharp_OnceUponAFrame* IGSHARP_CALL IGSharp_OnceUponAFrame_Create(void);
IGSHARP_API void                    IGSHARP_CALL IGSharp_OnceUponAFrame_Destroy(IGSharp_OnceUponAFrame* oaf);
IGSHARP_API bool                    IGSHARP_CALL IGSharp_OnceUponAFrame_Check(IGSharp_OnceUponAFrame* oaf);   // invokes operator bool(): true at most once per frame
IGSHARP_API int32_t                     IGSHARP_CALL IGSharp_OnceUponAFrame_GetRefFrame(IGSharp_OnceUponAFrame* oaf);

// ImGuiTextFilter
// Helpers: ImGuiTextFilter (opaque handle; internals not mirrored)
IGSHARP_API bool IGSHARP_CALL IGSharp_TextFilter_Draw(IGSharp_TextFilter* filter, const char* label);
IGSHARP_API IGSharp_TextFilter* IGSHARP_CALL IGSharp_TextFilter_Create(const char* default_filter);
IGSHARP_API void                IGSHARP_CALL IGSharp_TextFilter_Destroy(IGSharp_TextFilter* filter);
IGSHARP_API bool IGSHARP_CALL IGSharp_TextFilter_DrawWithHint(IGSharp_TextFilter* filter, const char* label, const char* hint);
IGSHARP_API bool                IGSHARP_CALL IGSharp_TextFilter_PassFilter(IGSharp_TextFilter* filter, const char* text, size_t text_length);
IGSHARP_API void                IGSHARP_CALL IGSharp_TextFilter_Build(IGSharp_TextFilter* filter);
IGSHARP_API int32_t IGSHARP_CALL IGSharp_TextFilter_GetInputBufSize(IGSharp_TextFilter* filter);
// After editing InputBuf, call Build(). Capacity includes the terminating NUL.
IGSHARP_API char* IGSHARP_CALL IGSharp_TextFilter_GetInputBuf(IGSharp_TextFilter* filter);
IGSHARP_API void                IGSHARP_CALL IGSharp_TextFilter_Clear(IGSharp_TextFilter* filter);
IGSHARP_API bool                IGSHARP_CALL IGSharp_TextFilter_IsActive(IGSharp_TextFilter* filter);

// ImGuiTextBuffer (~string builder over ImVector<char>). Opaque handle.
// appendf/appendfv are variadic and dropped; C# formats at the call site and uses Append.
IGSHARP_API IGSharp_TextBuffer* IGSHARP_CALL IGSharp_TextBuffer_Create(void);
IGSHARP_API void                IGSHARP_CALL IGSharp_TextBuffer_Destroy(IGSharp_TextBuffer* buf);
IGSHARP_API const char*         IGSHARP_CALL IGSharp_TextBuffer_CStr(IGSharp_TextBuffer* buf);
IGSHARP_API int32_t                 IGSHARP_CALL IGSharp_TextBuffer_Size(IGSharp_TextBuffer* buf);
IGSHARP_API bool                IGSHARP_CALL IGSharp_TextBuffer_Empty(IGSharp_TextBuffer* buf);
IGSHARP_API void                IGSHARP_CALL IGSharp_TextBuffer_Clear(IGSharp_TextBuffer* buf);
IGSHARP_API void                IGSHARP_CALL IGSharp_TextBuffer_Resize(IGSharp_TextBuffer* buf, int32_t size);
IGSHARP_API void                IGSHARP_CALL IGSharp_TextBuffer_Reserve(IGSharp_TextBuffer* buf, int32_t capacity);
IGSHARP_API void                IGSHARP_CALL IGSharp_TextBuffer_Append(IGSharp_TextBuffer* buf, const char* str, size_t str_length);

// ImGuiStorage (opaque handle; sorted key->value container, ref-returning methods)
IGSHARP_API IGSharp_Storage* IGSHARP_CALL IGSharp_Storage_Create(void);
IGSHARP_API void             IGSHARP_CALL IGSharp_Storage_Destroy(IGSharp_Storage* storage);
IGSHARP_API void             IGSHARP_CALL IGSharp_Storage_Clear(IGSharp_Storage* storage);
IGSHARP_API int32_t              IGSHARP_CALL IGSharp_Storage_GetInt(IGSharp_Storage* storage, uint32_t key, int32_t default_val);
IGSHARP_API void             IGSHARP_CALL IGSharp_Storage_SetInt(IGSharp_Storage* storage, uint32_t key, int32_t val);
IGSHARP_API bool             IGSHARP_CALL IGSharp_Storage_GetBool(IGSharp_Storage* storage, uint32_t key, bool default_val);
IGSHARP_API void             IGSHARP_CALL IGSharp_Storage_SetBool(IGSharp_Storage* storage, uint32_t key, bool val);
IGSHARP_API float            IGSHARP_CALL IGSharp_Storage_GetFloat(IGSharp_Storage* storage, uint32_t key, float default_val);
IGSHARP_API void             IGSHARP_CALL IGSharp_Storage_SetFloat(IGSharp_Storage* storage, uint32_t key, float val);
IGSHARP_API void*            IGSHARP_CALL IGSharp_Storage_GetVoidPtr(IGSharp_Storage* storage, uint32_t key);
IGSHARP_API void             IGSHARP_CALL IGSharp_Storage_SetVoidPtr(IGSharp_Storage* storage, uint32_t key, void* val);
IGSHARP_API int32_t*             IGSHARP_CALL IGSharp_Storage_GetIntRef(IGSharp_Storage* storage, uint32_t key, int32_t default_val);
IGSHARP_API bool*            IGSHARP_CALL IGSharp_Storage_GetBoolRef(IGSharp_Storage* storage, uint32_t key, bool default_val);
IGSHARP_API float*           IGSHARP_CALL IGSharp_Storage_GetFloatRef(IGSharp_Storage* storage, uint32_t key, float default_val);
IGSHARP_API void**           IGSHARP_CALL IGSharp_Storage_GetVoidPtrRef(IGSharp_Storage* storage, uint32_t key, void* default_val);
IGSHARP_API void             IGSHARP_CALL IGSharp_Storage_BuildSortByKey(IGSharp_Storage* storage);
IGSHARP_API void             IGSHARP_CALL IGSharp_Storage_SetAllInt(IGSharp_Storage* storage, int32_t val);

// ImGuiListClipperFlags: flags for IGSharp_ListClipper_Begin / Flags member.
// Mirrored from upstream; values validated per-value in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_ListClipperFlags_None                  = 0,
    IGSharp_ListClipperFlags_NoSetTableRowCounters = 1 << 0,   // [Internal] Disabled modifying table row counters.
} IGSharp_ListClipperFlags;

// ImGuiListClipper
IGSHARP_API IGSharp_ListClipper* IGSHARP_CALL IGSharp_ListClipper_Create(void);
IGSHARP_API void                 IGSHARP_CALL IGSharp_ListClipper_Destroy(IGSharp_ListClipper* clipper);
IGSHARP_API void                 IGSHARP_CALL IGSharp_ListClipper_Begin(IGSharp_ListClipper* clipper, int32_t items_count, float items_height);
IGSHARP_API void                 IGSHARP_CALL IGSharp_ListClipper_End(IGSharp_ListClipper* clipper);
IGSHARP_API bool                 IGSHARP_CALL IGSharp_ListClipper_Step(IGSharp_ListClipper* clipper);
IGSHARP_API void                 IGSHARP_CALL IGSharp_ListClipper_IncludeItemsByIndex(IGSharp_ListClipper* clipper, int32_t item_begin, int32_t item_end);
IGSHARP_API void                 IGSHARP_CALL IGSharp_ListClipper_SeekCursorForItem(IGSharp_ListClipper* clipper, int32_t item_index);
IGSHARP_API int32_t                  IGSHARP_CALL IGSharp_ListClipper_GetDisplayStart(IGSharp_ListClipper* clipper);
IGSHARP_API int32_t                  IGSHARP_CALL IGSharp_ListClipper_GetDisplayEnd(IGSharp_ListClipper* clipper);
IGSHARP_API int32_t                  IGSHARP_CALL IGSharp_ListClipper_GetUserIndex(IGSharp_ListClipper* clipper);
IGSHARP_API void                 IGSHARP_CALL IGSharp_ListClipper_SetUserIndex(IGSharp_ListClipper* clipper, int32_t user_index);

// Color packing macros (mirror of IM_COL32*). The library is built with Dear ImGui's default
// RGBA packing (IMGUI_USE_BGRA_PACKED_COLOR not defined); shifts and packed results are pinned
// by static_assert in imgui_sharp_layout_check.cpp.
#define IGSHARP_COL32_R_SHIFT 0
#define IGSHARP_COL32_G_SHIFT 8
#define IGSHARP_COL32_B_SHIFT 16
#define IGSHARP_COL32_A_SHIFT 24
#define IGSHARP_COL32_A_MASK  0xFF000000
#define IGSHARP_COL32(R,G,B,A) (((uint32_t)(A)<<IGSHARP_COL32_A_SHIFT) | ((uint32_t)(B)<<IGSHARP_COL32_B_SHIFT) | ((uint32_t)(G)<<IGSHARP_COL32_G_SHIFT) | ((uint32_t)(R)<<IGSHARP_COL32_R_SHIFT))
#define IGSHARP_COL32_WHITE       IGSHARP_COL32(255,255,255,255)  // Opaque white = 0xFFFFFFFF
#define IGSHARP_COL32_BLACK       IGSHARP_COL32(0,0,0,255)        // Opaque black
#define IGSHARP_COL32_BLACK_TRANS IGSHARP_COL32(0,0,0,0)          // Transparent black = 0x00000000

// (Math operators and ImColor are C++ conveniences; no C wrappers needed —
//  pack colors with IGSHARP_COL32() or IGSharp_ColorConvertFloat4ToU32().)

//-----------------------------------------------------------------------------
// [SECTION] Multi-Select API flags and structures (ImGuiMultiSelectFlags, ImGuiSelectionRequestType, ImGuiSelectionRequest, ImGuiMultiSelectIO, ImGuiSelectionBasicStorage)
//-----------------------------------------------------------------------------

// ImGuiMultiSelectFlags
// Flags for BeginMultiSelect() -> mirror of enum ImGuiMultiSelectFlags_ (passed as int32_t)
typedef enum {
    IGSharp_MultiSelectFlags_None                  = 0,
    IGSharp_MultiSelectFlags_SingleSelect          = 1 << 0,   // Disable selecting more than one item.
    IGSharp_MultiSelectFlags_NoSelectAll           = 1 << 1,   // Disable Ctrl+A shortcut to select all.
    IGSharp_MultiSelectFlags_NoRangeSelect         = 1 << 2,   // Disable Shift+selection mouse/keyboard support.
    IGSharp_MultiSelectFlags_NoAutoSelect          = 1 << 3,   // Disable selecting items when navigating.
    IGSharp_MultiSelectFlags_NoAutoClear           = 1 << 4,   // Disable clearing selection when navigating or selecting another one.
    IGSharp_MultiSelectFlags_NoAutoClearOnReselect = 1 << 5,   // Disable clearing selection when clicking/selecting an already selected item.
    IGSharp_MultiSelectFlags_BoxSelect1d           = 1 << 6,   // Enable box-selection with same width and same x pos items.
    IGSharp_MultiSelectFlags_BoxSelect2d           = 1 << 7,   // Enable box-selection with varying width or varying x pos items support.
    IGSharp_MultiSelectFlags_BoxSelectNoScroll     = 1 << 8,   // Disable scrolling when box-selecting and moving mouse near edges of scope.
    IGSharp_MultiSelectFlags_ClearOnEscape         = 1 << 9,   // Clear selection when pressing Escape while scope is focused.
    IGSharp_MultiSelectFlags_ClearOnClickVoid      = 1 << 10,  // Clear selection when clicking on empty location within scope.
    IGSharp_MultiSelectFlags_ScopeWindow           = 1 << 11,  // Scope for _BoxSelect and _ClearOnClickVoid is whole window (Default).
    IGSharp_MultiSelectFlags_ScopeRect             = 1 << 12,  // Scope for _BoxSelect and _ClearOnClickVoid is rectangle encompassing BeginMultiSelect()/EndMultiSelect().
    IGSharp_MultiSelectFlags_SelectOnAuto          = 1 << 13,  // Apply selection on mouse down when clicking on unselected item, on mouse up when clicking on selected item. (Default)
    IGSharp_MultiSelectFlags_SelectOnClickAlways   = 1 << 14,  // Apply selection on mouse down when clicking on any items.
    IGSharp_MultiSelectFlags_SelectOnClickRelease  = 1 << 15,  // Apply selection on mouse release when clicking an unselected item.
    IGSharp_MultiSelectFlags_NavWrapX              = 1 << 16,  // [Temporary] Enable navigation wrapping on X axis.
    IGSharp_MultiSelectFlags_NoSelectOnRightClick  = 1 << 17,  // Disable default right-click processing.
    IGSharp_MultiSelectFlags_SelectOnMask_         = IGSharp_MultiSelectFlags_SelectOnAuto | IGSharp_MultiSelectFlags_SelectOnClickAlways | IGSharp_MultiSelectFlags_SelectOnClickRelease,
} IGSharp_MultiSelectFlags;

// ImGuiMultiSelectIO accessors
IGSHARP_API int32_t                       IGSHARP_CALL IGSharp_MultiSelectIO_GetRequestsCount(IGSharp_MultiSelectIO* io);
IGSHARP_API IGSharp_SelectionRequest* IGSHARP_CALL IGSharp_MultiSelectIO_GetRequest(IGSharp_MultiSelectIO* io, int32_t index);
IGSHARP_API int64_t                 IGSHARP_CALL IGSharp_MultiSelectIO_GetRangeSrcItem(IGSharp_MultiSelectIO* io);
IGSHARP_API int64_t                 IGSHARP_CALL IGSharp_MultiSelectIO_GetNavIdItem(IGSharp_MultiSelectIO* io);
IGSHARP_API bool                      IGSHARP_CALL IGSharp_MultiSelectIO_GetNavIdSelected(IGSharp_MultiSelectIO* io);
IGSHARP_API bool                      IGSHARP_CALL IGSharp_MultiSelectIO_GetRangeSrcReset(IGSharp_MultiSelectIO* io);
IGSHARP_API void                      IGSHARP_CALL IGSharp_MultiSelectIO_SetRangeSrcReset(IGSharp_MultiSelectIO* io, bool v);
IGSHARP_API int32_t                       IGSHARP_CALL IGSharp_MultiSelectIO_GetItemsCount(IGSharp_MultiSelectIO* io);

// ImGuiSelectionRequestType: mirror of ImGuiSelectionRequestType (returned by IGSharp_SelectionRequest_GetType)
typedef enum {
    IGSharp_SelectionRequestType_None = 0,
    IGSharp_SelectionRequestType_SetAll,        // Request app to clear selection (if Selected==false) or select all items (if Selected==true).
    IGSharp_SelectionRequestType_SetRange,      // Request app to select/unselect [RangeFirstItem..RangeLastItem] items (inclusive) based on value of Selected.
} IGSharp_SelectionRequestType;

// ImGuiSelectionRequest accessors
IGSHARP_API int32_t       IGSHARP_CALL IGSharp_SelectionRequest_GetType(IGSharp_SelectionRequest* request);
IGSHARP_API bool      IGSHARP_CALL IGSharp_SelectionRequest_GetSelected(IGSharp_SelectionRequest* request);
IGSHARP_API int32_t       IGSHARP_CALL IGSharp_SelectionRequest_GetRangeDirection(IGSharp_SelectionRequest* request);
IGSHARP_API int64_t IGSHARP_CALL IGSharp_SelectionRequest_GetRangeFirstItem(IGSharp_SelectionRequest* request);
IGSHARP_API int64_t IGSHARP_CALL IGSharp_SelectionRequest_GetRangeLastItem(IGSharp_SelectionRequest* request);

// ImGuiSelectionBasicStorage (opaque handle + accessors)
// NOTE: not mirrored (interleaves ctor/methods, a function-pointer adapter, and internal
// ImGuiStorage). The default index->id adapter (id == idx)
// is kept unless replaced via IGSharp_SelectionBasicStorage_SetAdapterIndexToStorageId.
// Adapter callback: self is an opaque IGSharp_SelectionBasicStorage*; read UserData via IGSharp_SelectionBasicStorage_GetUserData(self).
typedef uint32_t (IGSHARP_CALL *IGSharp_SelectionBasicStorageAdapter)(IGSharp_SelectionBasicStorage* self, int32_t idx);
IGSHARP_API IGSharp_SelectionBasicStorage* IGSHARP_CALL IGSharp_SelectionBasicStorage_Create(void);
IGSHARP_API void                           IGSHARP_CALL IGSharp_SelectionBasicStorage_Destroy(IGSharp_SelectionBasicStorage* storage);
IGSHARP_API void                           IGSHARP_CALL IGSharp_SelectionBasicStorage_ApplyRequests(IGSharp_SelectionBasicStorage* storage, IGSharp_MultiSelectIO* ms_io);
IGSHARP_API bool                           IGSHARP_CALL IGSharp_SelectionBasicStorage_Contains(IGSharp_SelectionBasicStorage* storage, uint32_t id);
IGSHARP_API void                           IGSHARP_CALL IGSharp_SelectionBasicStorage_Clear(IGSharp_SelectionBasicStorage* storage);
IGSHARP_API void IGSHARP_CALL IGSharp_SelectionBasicStorage_Swap(IGSharp_SelectionBasicStorage* storage, IGSharp_SelectionBasicStorage* other);
IGSHARP_API void                           IGSHARP_CALL IGSharp_SelectionBasicStorage_SetItemSelected(IGSharp_SelectionBasicStorage* storage, uint32_t id, bool selected);
IGSHARP_API bool                           IGSHARP_CALL IGSharp_SelectionBasicStorage_GetNextSelectedItem(IGSharp_SelectionBasicStorage* storage, void** opaque_it, uint32_t* out_id);
IGSHARP_API uint32_t                   IGSHARP_CALL IGSharp_SelectionBasicStorage_GetStorageIdFromIndex(IGSharp_SelectionBasicStorage* storage, int32_t idx);
IGSHARP_API int32_t                            IGSHARP_CALL IGSharp_SelectionBasicStorage_GetSize(IGSharp_SelectionBasicStorage* storage);
IGSHARP_API bool                           IGSHARP_CALL IGSharp_SelectionBasicStorage_GetPreserveOrder(IGSharp_SelectionBasicStorage* storage);
IGSHARP_API void                           IGSHARP_CALL IGSharp_SelectionBasicStorage_SetPreserveOrder(IGSharp_SelectionBasicStorage* storage, bool v);
IGSHARP_API void*                          IGSHARP_CALL IGSharp_SelectionBasicStorage_GetUserData(IGSharp_SelectionBasicStorage* storage);
IGSHARP_API void                           IGSHARP_CALL IGSharp_SelectionBasicStorage_SetUserData(IGSharp_SelectionBasicStorage* storage, void* v);
IGSHARP_API void                           IGSHARP_CALL IGSharp_SelectionBasicStorage_SetAdapterIndexToStorageId(IGSharp_SelectionBasicStorage* storage, IGSharp_SelectionBasicStorageAdapter adapter); // NULL restores the default (id == idx) adapter

// ImGuiSelectionExternalStorage (opaque; helper to apply selection requests to your own storage)
// Adapter callback: self is an opaque IGSharp_SelectionExternalStorage*; read UserData via IGSharp_SelectionExternalStorage_GetUserData(self).
typedef void (IGSHARP_CALL *IGSharp_SelectionExternalStorageAdapter)(IGSharp_SelectionExternalStorage* self, int32_t idx, bool selected);
IGSHARP_API IGSharp_SelectionExternalStorage* IGSHARP_CALL IGSharp_SelectionExternalStorage_Create(void);
IGSHARP_API void                              IGSHARP_CALL IGSharp_SelectionExternalStorage_Destroy(IGSharp_SelectionExternalStorage* storage);
IGSHARP_API void*                             IGSHARP_CALL IGSharp_SelectionExternalStorage_GetUserData(IGSharp_SelectionExternalStorage* storage);
IGSHARP_API void                              IGSHARP_CALL IGSharp_SelectionExternalStorage_SetUserData(IGSharp_SelectionExternalStorage* storage, void* user_data);
IGSHARP_API void                              IGSHARP_CALL IGSharp_SelectionExternalStorage_SetAdapterSetItemSelected(IGSharp_SelectionExternalStorage* storage, IGSharp_SelectionExternalStorageAdapter adapter);
IGSHARP_API void                              IGSHARP_CALL IGSharp_SelectionExternalStorage_ApplyRequests(IGSharp_SelectionExternalStorage* storage, IGSharp_MultiSelectIO* ms_io); // ms_io = ImGuiMultiSelectIO*

//-----------------------------------------------------------------------------
// [SECTION] Drawing API (ImDrawCmd, ImDrawIdx, ImDrawVert, ImDrawChannel, ImDrawListSplitter, ImDrawListFlags, ImDrawList, ImDrawData)
//-----------------------------------------------------------------------------

// ImDrawCallback: a draw command can carry a user callback instead of geometry.
// parent_list is an ImDrawList*, cmd is an ImDrawCmd* (use IGSharp_DrawCmd_* accessors).
typedef void (IGSHARP_CALL *IGSharp_DrawCallback)(IGSharp_DrawList* parent_list, IGSharp_DrawCmd* cmd);
// Use actual backend callback pointers from PlatformIO; no integer sentinels.

// ImDrawIdx is the index type used by ImDrawList index buffers. The wrapper bakes in
// the default 16-bit width (uint16_t); pinned by a static_assert in imgui_sharp_layout_check.cpp.

typedef struct {
    IGSharp_Vec4 ClipRect;
    IGSharp_TextureRef Texture;
    uint32_t VtxOffset;
    uint32_t IdxOffset;
    uint32_t ElemCount;
    IGSharp_DrawCallback UserCallback;
    void* UserCallbackData;
    int32_t UserCallbackDataSize;
} IGSharp_DrawCmdInfo;
IGSHARP_API void IGSHARP_CALL IGSharp_DrawCmd_GetInfo(IGSharp_DrawCmd* cmd, IGSharp_DrawCmdInfo* info);

// ImDrawCmd: accessors (not mirrored: contains ImTextureRef and requires the GetTexID() getter)
IGSHARP_API IGSharp_TextureRef IGSHARP_CALL IGSharp_DrawCmd_GetTexRef(IGSharp_DrawCmd* cmd);
IGSHARP_API IGSharp_Vec4         IGSHARP_CALL IGSharp_DrawCmd_GetClipRect(IGSharp_DrawCmd* draw_cmd);
IGSHARP_API uint64_t   IGSHARP_CALL IGSharp_DrawCmd_GetTexID(IGSharp_DrawCmd* draw_cmd);
IGSHARP_API uint32_t         IGSHARP_CALL IGSharp_DrawCmd_GetVtxOffset(IGSharp_DrawCmd* draw_cmd);
IGSHARP_API uint32_t         IGSHARP_CALL IGSharp_DrawCmd_GetIdxOffset(IGSharp_DrawCmd* draw_cmd);
IGSHARP_API uint32_t         IGSHARP_CALL IGSharp_DrawCmd_GetElemCount(IGSharp_DrawCmd* draw_cmd);
IGSHARP_API IGSharp_DrawCallback IGSHARP_CALL IGSharp_DrawCmd_GetUserCallback(IGSharp_DrawCmd* draw_cmd);
IGSHARP_API void*                IGSHARP_CALL IGSharp_DrawCmd_GetUserCallbackData(IGSharp_DrawCmd* draw_cmd);
IGSHARP_API int32_t                  IGSHARP_CALL IGSharp_DrawCmd_GetUserCallbackDataSize(IGSharp_DrawCmd* draw_cmd);

// ImDrawVert: layout-compatible mirror of the default ImDrawVert (20 bytes).
// Only valid when IMGUI_OVERRIDE_DRAWVERT_STRUCT_LAYOUT is NOT defined (the default).
// Lets .NET read ImDrawList vertex buffers (VtxBuffer) for custom rendering.
typedef struct IGSharp_DrawVert {
    IGSharp_Vec2 pos;
    IGSharp_Vec2 uv;
    uint32_t col; // ImU32
} IGSharp_DrawVert;

// ImDrawListSplitter (accessors)
// ImDrawListSplitter (helper to split a draw list into layers; opaque handle)
IGSHARP_API IGSharp_DrawListSplitter* IGSHARP_CALL IGSharp_DrawListSplitter_Create(void);
IGSHARP_API void                      IGSHARP_CALL IGSharp_DrawListSplitter_Destroy(IGSharp_DrawListSplitter* splitter);
IGSHARP_API void                      IGSHARP_CALL IGSharp_DrawListSplitter_Clear(IGSharp_DrawListSplitter* splitter);
IGSHARP_API void                      IGSHARP_CALL IGSharp_DrawListSplitter_ClearFreeMemory(IGSharp_DrawListSplitter* splitter);
IGSHARP_API void                      IGSHARP_CALL IGSharp_DrawListSplitter_Split(IGSharp_DrawListSplitter* splitter, IGSharp_DrawList* draw_list, int32_t count);
IGSHARP_API void                      IGSHARP_CALL IGSharp_DrawListSplitter_Merge(IGSharp_DrawListSplitter* splitter, IGSharp_DrawList* draw_list);
IGSHARP_API void                      IGSHARP_CALL IGSharp_DrawListSplitter_SetCurrentChannel(IGSharp_DrawListSplitter* splitter, IGSharp_DrawList* draw_list, int32_t channel_idx);

// ImDrawFlags_
// Flags for ImDrawList functions (AddRect, AddRectFilled, PathStroke, PathRect, ...).
// Mirrored from upstream Dear ImGui ImDrawFlags_ — values must match upstream
// exactly, validated per-value by static_assert in imgui_sharp_layout_check.cpp.
// Passed to the DrawList wrapper functions as plain int32_t.
typedef enum {
    IGSharp_DrawFlags_None                    = 0,
    IGSharp_DrawFlags_RoundTopLeft            = 1 << 4,   // Round top-left corner only (when 'rounding > 0.0f', we default to all corners).
    IGSharp_DrawFlags_RoundTopRight           = 1 << 5,   // Round top-right corner only (when 'rounding > 0.0f', we default to all corners).
    IGSharp_DrawFlags_RoundBottomLeft         = 1 << 6,   // Round bottom-left corner only (when 'rounding > 0.0f', we default to all corners).
    IGSharp_DrawFlags_RoundBottomRight        = 1 << 7,   // Round bottom-right corner only (when 'rounding > 0.0f', we default to all corners).
    IGSharp_DrawFlags_RoundNone               = 1 << 8,   // Disable rounding even when 'rounding > 0.0f'. This value is NOT zero, it is NOT an implicit flag!
    IGSharp_DrawFlags_RoundAll                = IGSharp_DrawFlags_RoundTopLeft | IGSharp_DrawFlags_RoundTopRight | IGSharp_DrawFlags_RoundBottomLeft | IGSharp_DrawFlags_RoundBottomRight, // Default when rounding is enabled.
    IGSharp_DrawFlags_RoundTop                = IGSharp_DrawFlags_RoundTopLeft | IGSharp_DrawFlags_RoundTopRight,
    IGSharp_DrawFlags_RoundBottom             = IGSharp_DrawFlags_RoundBottomLeft | IGSharp_DrawFlags_RoundBottomRight,
    IGSharp_DrawFlags_RoundLeft               = IGSharp_DrawFlags_RoundBottomLeft | IGSharp_DrawFlags_RoundTopLeft,
    IGSharp_DrawFlags_RoundRight              = IGSharp_DrawFlags_RoundBottomRight | IGSharp_DrawFlags_RoundTopRight,
    IGSharp_DrawFlags_Closed                  = 1 << 9,   // Close PathStroke/AddPolyline shapes.
    IGSharp_DrawFlags_JoinMiter               = 1 << 10,  // PathStroke(), AddPolyline(): use miter joins/corners only. This assumes that the input polyline does not have corners sharper than 90 degrees. Slightly faster.
    IGSharp_DrawFlags_CapSquare               = 1 << 11,  // PathStroke(), AddPolyline(): use square cap line ends.
    IGSharp_DrawFlags_AAFill                  = 1 << 12,  // Enable anti-aliasing for Filled shapes.
    IGSharp_DrawFlags_AALines                 = 1 << 13,  // Enable anti-aliasing for Strokes (lines, borders).
    IGSharp_DrawFlags_AALineEnds              = 1 << 14,  // Enable anti-aliasing for Strokes Ends. Requires AALines to also be enabled. Useful on thick strokes or for precise continuity of multiple lines. A little more costly.
    IGSharp_DrawFlags_StrokeInside            = 1 << 17,  // Draw stroke inside of the shape outline (default for closed shapes and AddLineH, AddLineV functions)
    IGSharp_DrawFlags_StrokeCenter            = 2 << 17,  // Draw stroke at the center of the shape outline (default for paths, bezier, and AddLine functions)
    IGSharp_DrawFlags_StrokeCenterBiased      = 3 << 17,  // Draw stroke at the center of the shape outline, so that half thickness rounded down will be outside, and the rest inside the shape outline. Useful for axis-aligned shapes: AddLineH, AddLineV, AddRect. Does not animate well!
    IGSharp_DrawFlags_StrokeOutside           = 4 << 17,  // Draw stroke outside of the shape outline
    IGSharp_DrawFlags_StrokeLegacy            = 7 << 17,  // Use legacy positioning + enable JoinMiter + disable AALineEnds. Must be all bits set.
    IGSharp_DrawFlags_TextNoPixelSnap         = 1 << 20,  // Disable automatically snapping AddText() calls to pixel boundaries.
    IGSharp_DrawFlags_UseTexForRoundCorners   = 1 << 21,  // Enable using textures instead of strokes to draw rounded corners/circles where possible (faster). Used by default unless 'ImFontAtlasFlags_NoBakedRoundCorners' is enabled in the font atlas.
    IGSharp_DrawFlags_UseVtxOffset            = 1 << 22,  // Can emit 'VtxOffset > 0' to allow large meshes with 16-bit ImDrawIdx. Used by default when 'ImGuiBackendFlags_RendererHasVtxOffset' is enabled by the backend.
    IGSharp_DrawFlags_AllowTexForRoundCorners_= 1 << 23,  // [Internal]
    IGSharp_DrawFlags_RoundMask_              = IGSharp_DrawFlags_RoundAll | IGSharp_DrawFlags_RoundNone, // [Internal]
    IGSharp_DrawFlags_AllowInPushScope_       = IGSharp_DrawFlags_AAFill | IGSharp_DrawFlags_AALines | IGSharp_DrawFlags_AALineEnds | IGSharp_DrawFlags_StrokeLegacy | IGSharp_DrawFlags_TextNoPixelSnap | IGSharp_DrawFlags_UseTexForRoundCorners | IGSharp_DrawFlags_UseVtxOffset | IGSharp_DrawFlags_RoundMask_, // [Internal] Values allowed in PushDrawFlag() scope.
    IGSharp_DrawFlags_AllowInFrameScope_      = IGSharp_DrawFlags_AllowInPushScope_ | IGSharp_DrawFlags_AllowTexForRoundCorners_,
    IGSharp_DrawFlags_StrokeMask_             = 0x07 << 17,              // [Internal]
    IGSharp_DrawFlags_InvalidMask_            = ~0x7FFFFFF0,             // [Internal] == 0x8000000F. Reserved to detect misuses.
    // Compatibility aliases using current flag values.
} IGSharp_DrawFlags;

// Compatibility aliases for the unified IGSharp_DrawFlags (v1.93.0).
// Flags for ImDrawList instance. Used as ImDrawList::Flags. Passed to functions as plain int32_t.

// ImDrawList: Clipping
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PushClipRect(IGSharp_DrawList* draw_list, IGSharp_Vec2 clip_rect_min, IGSharp_Vec2 clip_rect_max, bool intersect_with_current);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PushClipRectFullScreen(IGSharp_DrawList* draw_list);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PopClipRect(IGSharp_DrawList* draw_list);

// ImDrawList: Texture and draw-flag state
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PushTexture(IGSharp_DrawList* draw_list, IGSharp_TextureRef texture);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PopTexture(IGSharp_DrawList* draw_list);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PushDrawFlag(IGSharp_DrawList* draw_list, int32_t flags, bool enabled);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PopDrawFlag(IGSharp_DrawList* draw_list);

// ImDrawList: Clip rect query
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_DrawList_GetClipRectMin(IGSharp_DrawList* draw_list);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_DrawList_GetClipRectMax(IGSharp_DrawList* draw_list);

// ImDrawList: Primitives
// Each operation exposes its complete signature, in upstream parameter order.
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddLine(IGSharp_DrawList* draw_list, IGSharp_Vec2 p1, IGSharp_Vec2 p2, uint32_t col, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddLineH(IGSharp_DrawList* draw_list, float min_x, float max_x, float y, uint32_t col, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddLineV(IGSharp_DrawList* draw_list, float x, float min_y, float max_y, uint32_t col, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddRect(IGSharp_DrawList* draw_list, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, uint32_t col, float rounding, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddRectFilled(IGSharp_DrawList* draw_list, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, uint32_t col, float rounding, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddRectFilledMultiColor(IGSharp_DrawList* draw_list, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, uint32_t col_ul, uint32_t col_ur, uint32_t col_br, uint32_t col_bl);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddQuad(IGSharp_DrawList* draw_list, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, uint32_t col, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddQuadFilled(IGSharp_DrawList* draw_list, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddTriangle(IGSharp_DrawList* draw_list, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, uint32_t col, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddTriangleFilled(IGSharp_DrawList* draw_list, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddCircle(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, float radius, uint32_t col, int32_t num_segments, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddCircleFilled(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, float radius, uint32_t col, int32_t num_segments);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddNgon(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, float radius, uint32_t col, int32_t num_segments, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddNgonFilled(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, float radius, uint32_t col, int32_t num_segments);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddEllipse(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, IGSharp_Vec2 radius, uint32_t col, float rot, int32_t num_segments, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddEllipseFilled(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, IGSharp_Vec2 radius, uint32_t col, float rot, int32_t num_segments);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddText(IGSharp_DrawList* draw_list, IGSharp_Vec2 pos, uint32_t col, const char* text_begin, size_t text_length);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddTextFont(IGSharp_DrawList* draw_list, IGSharp_Font* font, float font_size, IGSharp_Vec2 pos, uint32_t col, const char* text_begin, size_t text_length, float wrap_width, const IGSharp_Vec4* cpu_fine_clip_rect);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddBezierCubic(IGSharp_DrawList* draw_list, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, uint32_t col, float thickness, int32_t num_segments, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddBezierQuadratic(IGSharp_DrawList* draw_list, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, uint32_t col, float thickness, int32_t num_segments, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddPolyline(IGSharp_DrawList* draw_list, const IGSharp_Vec2* points, int32_t num_points, uint32_t col, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddConvexPolyFilled(IGSharp_DrawList* draw_list, const IGSharp_Vec2* points, int32_t num_points, uint32_t col, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddConcavePolyFilled(IGSharp_DrawList* draw_list, const IGSharp_Vec2* points, int32_t num_points, uint32_t col);

// ImDrawList: Images
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddImage(IGSharp_DrawList* draw_list, IGSharp_TextureRef texture, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, IGSharp_Vec2 uv_min, IGSharp_Vec2 uv_max, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddImageQuad(IGSharp_DrawList* draw_list, IGSharp_TextureRef texture, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, IGSharp_Vec2 uv1, IGSharp_Vec2 uv2, IGSharp_Vec2 uv3, IGSharp_Vec2 uv4, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_AddImageRounded(IGSharp_DrawList* draw_list, IGSharp_TextureRef texture, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, IGSharp_Vec2 uv_min, IGSharp_Vec2 uv_max, uint32_t col, float rounding, int32_t flags);
// ImTextureData* variants (preserve deferred ImTextureID resolution for atlas/backend textures; tex_data may be NULL).

// ImDrawList: Path API
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathClear(IGSharp_DrawList* draw_list);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathLineTo(IGSharp_DrawList* draw_list, IGSharp_Vec2 pos);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathLineToMergeDuplicate(IGSharp_DrawList* draw_list, IGSharp_Vec2 pos);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathFillConvex(IGSharp_DrawList* draw_list, uint32_t col, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathFillConcave(IGSharp_DrawList* draw_list, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathStroke(IGSharp_DrawList* draw_list, uint32_t col, float thickness, int32_t flags);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathArcTo(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, float radius, float a_min, float a_max, int32_t num_segments);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathArcToFast(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, float radius, int32_t a_min_of_12, int32_t a_max_of_12);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathEllipticalArcTo(IGSharp_DrawList* draw_list, IGSharp_Vec2 center, IGSharp_Vec2 radius, float rot, float a_min, float a_max, int32_t num_segments);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathBezierCubicCurveTo(IGSharp_DrawList* draw_list, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, int32_t num_segments);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathBezierQuadraticCurveTo(IGSharp_DrawList* draw_list, IGSharp_Vec2 p2, IGSharp_Vec2 p3, int32_t num_segments);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PathRect(IGSharp_DrawList* draw_list, IGSharp_Vec2 rect_min, IGSharp_Vec2 rect_max, float rounding, int32_t flags);

// ImDrawList: Advanced (callbacks, draw commands, cloning)
IGSHARP_API void              IGSHARP_CALL IGSharp_DrawList_AddCallback(IGSharp_DrawList* draw_list, IGSharp_DrawCallback callback, void* userdata, size_t userdata_size);
IGSHARP_API void              IGSHARP_CALL IGSharp_DrawList_AddDrawCmd(IGSharp_DrawList* draw_list);
IGSHARP_API IGSharp_DrawList* IGSHARP_CALL IGSharp_DrawList_CloneOutput(IGSharp_DrawList* draw_list);   // returns a heap ImDrawList*; free with IGSharp_DrawList_Destroy
// Create/destroy a standalone ImDrawList (e.g. to own a CloneOutput result or build a custom list).
// For drawing, pass IGSharp_GetDrawListSharedData() after IGSharp_NewFrame().
// The result is initialized; push a clip rect and texture before adding primitives.
// Destroy the list before its owning context/shared_data. NULL creates an empty
// storage-only list that must not be used for drawing or ResetForNewFrame.
// Reset a standalone drawing list after NewFrame() on each subsequent frame,
// then push its clip rect and texture again. Do not reset window-owned lists or clones.
IGSHARP_API IGSharp_DrawList* IGSHARP_CALL IGSharp_DrawList_Create(IGSharp_DrawListSharedData* shared_data);      // ImDrawListSharedData*
IGSHARP_API void              IGSHARP_CALL IGSharp_DrawList_ResetForNewFrame(IGSharp_DrawList* draw_list);
// Create/reset uses the main viewport's framebuffer scale. Override after reset
// for a custom render target; pixel_density must be positive (e.g. 2 for Retina).
IGSHARP_API void              IGSHARP_CALL IGSharp_DrawList_SetPixelDensity(IGSharp_DrawList* draw_list, float pixel_density);
IGSHARP_API void              IGSHARP_CALL IGSharp_DrawList_Destroy(IGSharp_DrawList* draw_list);

// ImDrawList: Channels splitting/merging
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_ChannelsSplit(IGSharp_DrawList* draw_list, int32_t count);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_ChannelsMerge(IGSharp_DrawList* draw_list);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_ChannelsSetCurrent(IGSharp_DrawList* draw_list, int32_t n);

// ImDrawList: Advanced - Primitives allocations (for custom mesh generation)
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PrimReserve(IGSharp_DrawList* draw_list, int32_t idx_count, int32_t vtx_count);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PrimUnreserve(IGSharp_DrawList* draw_list, int32_t idx_count, int32_t vtx_count);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PrimRect(IGSharp_DrawList* draw_list, IGSharp_Vec2 a, IGSharp_Vec2 b, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PrimRectUV(IGSharp_DrawList* draw_list, IGSharp_Vec2 a, IGSharp_Vec2 b, IGSharp_Vec2 uv_a, IGSharp_Vec2 uv_b, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PrimQuadUV(IGSharp_DrawList* draw_list, IGSharp_Vec2 a, IGSharp_Vec2 b, IGSharp_Vec2 c, IGSharp_Vec2 d, IGSharp_Vec2 uv_a, IGSharp_Vec2 uv_b, IGSharp_Vec2 uv_c, IGSharp_Vec2 uv_d, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PrimWriteVtx(IGSharp_DrawList* draw_list, IGSharp_Vec2 pos, IGSharp_Vec2 uv, uint32_t col);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PrimWriteIdx(IGSharp_DrawList* draw_list, uint16_t idx);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawList_PrimVtx(IGSharp_DrawList* draw_list, IGSharp_Vec2 pos, IGSharp_Vec2 uv, uint32_t col);

// ImDrawList: Buffer / flag access (ImDrawList is not mirrored; required for a .NET renderer)
IGSHARP_API int32_t               IGSHARP_CALL IGSharp_DrawList_GetFlags(IGSharp_DrawList* draw_list);                 // ImDrawFlags
IGSHARP_API void              IGSHARP_CALL IGSharp_DrawList_SetFlags(IGSharp_DrawList* draw_list, int32_t flags);      // ImDrawFlags
IGSHARP_API int32_t               IGSHARP_CALL IGSharp_DrawList_GetCmdBufferSize(IGSharp_DrawList* draw_list);
IGSHARP_API IGSharp_DrawCmd*  IGSHARP_CALL IGSharp_DrawList_GetCmdBufferData(IGSharp_DrawList* draw_list);         // ImDrawCmd* (base; element stride is opaque — use IGSharp_DrawList_GetCmd to index)
IGSHARP_API IGSharp_DrawCmd*  IGSHARP_CALL IGSharp_DrawList_GetCmd(IGSharp_DrawList* draw_list, int32_t index);        // ImDrawCmd* at index (feed to IGSharp_DrawCmd_* accessors)
IGSHARP_API int32_t               IGSHARP_CALL IGSharp_DrawList_GetIdxBufferSize(IGSharp_DrawList* draw_list);
IGSHARP_API uint16_t*   IGSHARP_CALL IGSharp_DrawList_GetIdxBufferData(IGSharp_DrawList* draw_list);         // ImDrawIdx* (uint16_t)
IGSHARP_API int32_t               IGSHARP_CALL IGSharp_DrawList_GetVtxBufferSize(IGSharp_DrawList* draw_list);
IGSHARP_API IGSharp_DrawVert* IGSHARP_CALL IGSharp_DrawList_GetVtxBufferData(IGSharp_DrawList* draw_list);         // ImDrawVert*

IGSHARP_API IGSharp_TextureList* IGSHARP_CALL IGSharp_TextureList_Create(void);

IGSHARP_API void IGSHARP_CALL IGSharp_TextureList_Destroy(IGSharp_TextureList* list);

IGSHARP_API void IGSHARP_CALL IGSharp_TextureList_Clear(IGSharp_TextureList* list);

IGSHARP_API void IGSHARP_CALL IGSharp_TextureList_Add(IGSharp_TextureList* list, IGSharp_TextureData* data);

IGSHARP_API int32_t IGSHARP_CALL IGSharp_TextureList_GetCount(IGSharp_TextureList* list);

IGSHARP_API IGSharp_TextureData* IGSHARP_CALL IGSharp_TextureList_Get(IGSharp_TextureList* list, int32_t index);

// ImDrawData: GetDrawData() is a borrowed frame view. Create()/Destroy() manage
// independent containers; draw lists, texture lists and viewport pointers remain borrowed.
IGSHARP_API void IGSHARP_CALL IGSharp_DrawData_SetFrameCount(IGSharp_DrawData* data, int32_t value);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawData_SetValid(IGSharp_DrawData* data, bool value);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawData_SetOwnerViewport(IGSharp_DrawData* data, IGSharp_Viewport* value);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawData_SetFramebufferScale(IGSharp_DrawData* data, IGSharp_Vec2 value);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawData_SetDisplaySize(IGSharp_DrawData* data, IGSharp_Vec2 value);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawData_SetDisplayPos(IGSharp_DrawData* data, IGSharp_Vec2 value);
IGSHARP_API void IGSHARP_CALL IGSharp_DrawData_Destroy(IGSharp_DrawData* data);
IGSHARP_API IGSharp_DrawData* IGSHARP_CALL IGSharp_DrawData_Create(void);
IGSHARP_API bool              IGSHARP_CALL IGSharp_DrawData_GetValid(IGSharp_DrawData* draw_data);
IGSHARP_API int32_t IGSHARP_CALL IGSharp_DrawData_GetFrameCount(IGSharp_DrawData* draw_data);
IGSHARP_API int32_t               IGSHARP_CALL IGSharp_DrawData_GetCmdListsCount(IGSharp_DrawData* draw_data);
IGSHARP_API int32_t               IGSHARP_CALL IGSharp_DrawData_GetTotalIdxCount(IGSharp_DrawData* draw_data);
IGSHARP_API int32_t               IGSHARP_CALL IGSharp_DrawData_GetTotalVtxCount(IGSharp_DrawData* draw_data);
IGSHARP_API IGSharp_DrawList* IGSHARP_CALL IGSharp_DrawData_GetCmdList(IGSharp_DrawData* draw_data, int32_t index); // -> ImDrawList*
IGSHARP_API IGSharp_Vec2      IGSHARP_CALL IGSharp_DrawData_GetDisplayPos(IGSharp_DrawData* draw_data);
IGSHARP_API IGSharp_Vec2      IGSHARP_CALL IGSharp_DrawData_GetDisplaySize(IGSharp_DrawData* draw_data);
IGSHARP_API IGSharp_Vec2      IGSHARP_CALL IGSharp_DrawData_GetFramebufferScale(IGSharp_DrawData* draw_data);
IGSHARP_API IGSharp_Viewport* IGSHARP_CALL IGSharp_DrawData_GetOwnerViewport(IGSharp_DrawData* draw_data); // -> ImGuiViewport*
// Texture lists contain borrowed texture pointers. A list created by the caller must
// outlive every DrawData referencing it. Never destroy a list borrowed from GetTextures().
IGSHARP_API int32_t                   IGSHARP_CALL IGSharp_DrawData_GetTexturesCount(IGSharp_DrawData* draw_data);
IGSHARP_API IGSharp_TextureData** IGSHARP_CALL IGSharp_DrawData_GetTexturesData(IGSharp_DrawData* draw_data);  // -> ImTextureData**
IGSHARP_API IGSharp_TextureList*  IGSHARP_CALL IGSharp_DrawData_GetTextures(IGSharp_DrawData* draw_data);                 // borrowed collection (may be NULL)
IGSHARP_API void                  IGSHARP_CALL IGSharp_DrawData_SetTextures(IGSharp_DrawData* draw_data, IGSharp_TextureList* textures); // override or set NULL to manage textures yourself
IGSHARP_API void                  IGSHARP_CALL IGSharp_DrawData_Clear(IGSharp_DrawData* draw_data);
IGSHARP_API void                  IGSHARP_CALL IGSharp_DrawData_AddDrawList(IGSharp_DrawData* draw_data, IGSharp_DrawList* draw_list);
IGSHARP_API void                  IGSHARP_CALL IGSharp_DrawData_DeIndexAllBuffers(IGSharp_DrawData* draw_data);
IGSHARP_API void                  IGSHARP_CALL IGSharp_DrawData_ScaleClipRects(IGSharp_DrawData* draw_data, IGSharp_Vec2 fb_scale);

//-----------------------------------------------------------------------------
// [SECTION] Texture API (ImTextureFormat, ImTextureStatus, ImTextureRect, ImTextureData)
//-----------------------------------------------------------------------------

// ImTextureFormat
typedef enum {
    IGSharp_TextureFormat_RGBA32,   // 4 components per pixel, each is unsigned 8-bit. Total size = TexWidth * TexHeight * 4
    IGSharp_TextureFormat_Alpha8,   // 1 component per pixel, each is unsigned 8-bit. Total size = TexWidth * TexHeight
} IGSharp_TextureFormat;

// ImTextureStatus
// Status of a texture to communicate with Renderer Backend.
// Mirrored from upstream Dear ImGui. Values must match upstream exactly —
// validated per-value by static_assert in imgui_sharp_layout_check.cpp.
typedef enum {
    IGSharp_TextureStatus_OK,
    IGSharp_TextureStatus_Destroyed,
    IGSharp_TextureStatus_WantCreate,
    IGSharp_TextureStatus_WantUpdates,
    IGSharp_TextureStatus_WantDestroy,
} IGSharp_TextureStatus;

// ImTextureRect: coordinates of a rectangle within a texture. Pure POD mirror.
typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t w;
    uint16_t h;
} IGSharp_TextureRect;

// ImTextureData accessors
// ImTextureData (accessors; not mirrored — backend-facing struct with behavioral members)
// tex_data is an opaque ImTextureData* (e.g. from a renderer backend or ImFontAtlas).
IGSHARP_API IGSharp_TextureRef IGSHARP_CALL IGSharp_TextureData_GetTexRef(IGSharp_TextureData* data);
IGSHARP_API void IGSHARP_CALL IGSharp_TextureData_SetQueueUserData(IGSharp_TextureData* data, void* user_data);
IGSHARP_API void* IGSHARP_CALL IGSharp_TextureData_GetQueueUserData(IGSharp_TextureData* data);
IGSHARP_API void IGSHARP_CALL IGSharp_TextureData_Destroy(IGSharp_TextureData* data);
IGSHARP_API IGSharp_TextureData* IGSHARP_CALL IGSharp_TextureData_Create(void);
IGSHARP_API int32_t                IGSHARP_CALL IGSharp_TextureData_GetUniqueID(IGSharp_TextureData* tex_data);
IGSHARP_API int32_t                IGSHARP_CALL IGSharp_TextureData_GetStatus(IGSharp_TextureData* tex_data);          // ImTextureStatus
IGSHARP_API void*              IGSHARP_CALL IGSharp_TextureData_GetBackendUserData(IGSharp_TextureData* tex_data);
IGSHARP_API void               IGSHARP_CALL IGSharp_TextureData_SetBackendUserData(IGSharp_TextureData* tex_data, void* backend_user_data);
IGSHARP_API uint64_t IGSHARP_CALL IGSharp_TextureData_GetTexID(IGSharp_TextureData* tex_data);           // ImTextureID
IGSHARP_API int32_t                IGSHARP_CALL IGSharp_TextureData_GetFormat(IGSharp_TextureData* tex_data);          // ImTextureFormat
IGSHARP_API int32_t                IGSHARP_CALL IGSharp_TextureData_GetWidth(IGSharp_TextureData* tex_data);
IGSHARP_API int32_t                IGSHARP_CALL IGSharp_TextureData_GetHeight(IGSharp_TextureData* tex_data);
IGSHARP_API int32_t                IGSHARP_CALL IGSharp_TextureData_GetBytesPerPixel(IGSharp_TextureData* tex_data);
IGSHARP_API uint8_t*     IGSHARP_CALL IGSharp_TextureData_GetPixels(IGSharp_TextureData* tex_data);
IGSHARP_API void               IGSHARP_CALL IGSharp_TextureData_GetUsedRect(IGSharp_TextureData* tex_data, uint16_t* x, uint16_t* y, uint16_t* w, uint16_t* h);
IGSHARP_API void               IGSHARP_CALL IGSharp_TextureData_GetUpdateRect(IGSharp_TextureData* tex_data, uint16_t* x, uint16_t* y, uint16_t* w, uint16_t* h);
// Individual update rectangles a backend must apply when Status == WantUpdates (the GetUpdateRect above is their bounding box).
IGSHARP_API int32_t            IGSHARP_CALL IGSharp_TextureData_GetUpdatesCount(IGSharp_TextureData* tex_data);
IGSHARP_API void           IGSHARP_CALL IGSharp_TextureData_GetUpdate(IGSharp_TextureData* tex_data, int32_t index, uint16_t* x, uint16_t* y, uint16_t* w, uint16_t* h);
IGSHARP_API int32_t            IGSHARP_CALL IGSharp_TextureData_GetUnusedFrames(IGSharp_TextureData* tex_data);
IGSHARP_API uint16_t IGSHARP_CALL IGSharp_TextureData_GetRefCount(IGSharp_TextureData* tex_data);
IGSHARP_API bool           IGSHARP_CALL IGSharp_TextureData_GetUseColors(IGSharp_TextureData* tex_data);
// Methods
IGSHARP_API void  IGSHARP_CALL IGSharp_TextureData_AllocatePixels(IGSharp_TextureData* tex_data, int32_t format, int32_t w, int32_t h); // format = ImTextureFormat
IGSHARP_API void  IGSHARP_CALL IGSharp_TextureData_DestroyPixels(IGSharp_TextureData* tex_data);
IGSHARP_API void* IGSHARP_CALL IGSharp_TextureData_GetPixelsPtr(IGSharp_TextureData* tex_data);
IGSHARP_API void* IGSHARP_CALL IGSharp_TextureData_GetPixelsAt(IGSharp_TextureData* tex_data, int32_t x, int32_t y);
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_TextureData_GetSizeInBytes(IGSharp_TextureData* tex_data);
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_TextureData_GetPitch(IGSharp_TextureData* tex_data);
IGSHARP_API void  IGSHARP_CALL IGSharp_TextureData_SetTexID(IGSharp_TextureData* tex_data, uint64_t tex_id); // tex_id = ImTextureID
IGSHARP_API void  IGSHARP_CALL IGSharp_TextureData_SetStatus(IGSharp_TextureData* tex_data, int32_t status);               // status = ImTextureStatus

//-----------------------------------------------------------------------------
// [SECTION] Font API (ImFontConfig, ImFontGlyph, ImFontAtlasFlags, ImFontAtlas, ImFontGlyphRangesBuilder, ImFont)
//-----------------------------------------------------------------------------

// ImFontConfig (accessors)
// ImFontConfig (accessors; not mirrored — interleaves [Internal] members and has a non-trivial ctor)
IGSHARP_API void IGSHARP_CALL IGSharp_FontConfig_SetFlags(IGSharp_FontConfig* cfg, int32_t flags);
IGSHARP_API int32_t IGSHARP_CALL IGSharp_FontConfig_GetFlags(IGSharp_FontConfig* cfg);
IGSHARP_API IGSharp_FontConfig* IGSHARP_CALL IGSharp_FontConfig_Create(void);
IGSHARP_API void                IGSHARP_CALL IGSharp_FontConfig_Destroy(IGSharp_FontConfig* cfg);

IGSHARP_API const char*           IGSHARP_CALL IGSharp_FontConfig_GetName(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetName(IGSharp_FontConfig* cfg, const char* name);
IGSHARP_API void*                 IGSHARP_CALL IGSharp_FontConfig_GetFontData(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetFontData(IGSharp_FontConfig* cfg, void* font_data);
IGSHARP_API int32_t                   IGSHARP_CALL IGSharp_FontConfig_GetFontDataSize(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetFontDataSize(IGSharp_FontConfig* cfg, int32_t font_data_size);
IGSHARP_API bool                  IGSHARP_CALL IGSharp_FontConfig_GetFontDataOwnedByAtlas(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetFontDataOwnedByAtlas(IGSharp_FontConfig* cfg, bool value);
IGSHARP_API bool                  IGSHARP_CALL IGSharp_FontConfig_GetMergeMode(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetMergeMode(IGSharp_FontConfig* cfg, bool value);
IGSHARP_API bool                  IGSHARP_CALL IGSharp_FontConfig_GetPixelSnapH(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetPixelSnapH(IGSharp_FontConfig* cfg, bool value);
IGSHARP_API int32_t                   IGSHARP_CALL IGSharp_FontConfig_GetOversampleH(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetOversampleH(IGSharp_FontConfig* cfg, int32_t value);
IGSHARP_API int32_t                   IGSHARP_CALL IGSharp_FontConfig_GetOversampleV(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetOversampleV(IGSharp_FontConfig* cfg, int32_t value);
IGSHARP_API uint16_t        IGSHARP_CALL IGSharp_FontConfig_GetEllipsisChar(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetEllipsisChar(IGSharp_FontConfig* cfg, uint16_t value);
IGSHARP_API float                 IGSHARP_CALL IGSharp_FontConfig_GetSizePixels(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetSizePixels(IGSharp_FontConfig* cfg, float value);
IGSHARP_API const uint16_t* IGSHARP_CALL IGSharp_FontConfig_GetGlyphRanges(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetGlyphRanges(IGSharp_FontConfig* cfg, const uint16_t* ranges);
IGSHARP_API const uint16_t* IGSHARP_CALL IGSharp_FontConfig_GetGlyphExcludeRanges(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetGlyphExcludeRanges(IGSharp_FontConfig* cfg, const uint16_t* ranges);
IGSHARP_API IGSharp_Vec2          IGSHARP_CALL IGSharp_FontConfig_GetGlyphOffset(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetGlyphOffset(IGSharp_FontConfig* cfg, IGSharp_Vec2 value);
IGSHARP_API float                 IGSHARP_CALL IGSharp_FontConfig_GetGlyphMinAdvanceX(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetGlyphMinAdvanceX(IGSharp_FontConfig* cfg, float value);
IGSHARP_API float                 IGSHARP_CALL IGSharp_FontConfig_GetGlyphMaxAdvanceX(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetGlyphMaxAdvanceX(IGSharp_FontConfig* cfg, float value);
IGSHARP_API float                 IGSHARP_CALL IGSharp_FontConfig_GetGlyphExtraAdvanceX(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetGlyphExtraAdvanceX(IGSharp_FontConfig* cfg, float value);
IGSHARP_API uint32_t          IGSHARP_CALL IGSharp_FontConfig_GetFontNo(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetFontNo(IGSharp_FontConfig* cfg, uint32_t value);
IGSHARP_API uint32_t          IGSHARP_CALL IGSharp_FontConfig_GetFontLoaderFlags(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetFontLoaderFlags(IGSharp_FontConfig* cfg, uint32_t value);
IGSHARP_API float                 IGSHARP_CALL IGSharp_FontConfig_GetRasterizerMultiply(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetRasterizerMultiply(IGSharp_FontConfig* cfg, float value);
IGSHARP_API float                 IGSHARP_CALL IGSharp_FontConfig_GetRasterizerDensity(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetRasterizerDensity(IGSharp_FontConfig* cfg, float value);
IGSHARP_API float                 IGSHARP_CALL IGSharp_FontConfig_GetExtraSizeScale(IGSharp_FontConfig* cfg);
IGSHARP_API void                  IGSHARP_CALL IGSharp_FontConfig_SetExtraSizeScale(IGSharp_FontConfig* cfg, float value);

// ImFontGlyph (accessors)
// ImFontGlyph (accessors; leading members are bitfields so not mirrored)
IGSHARP_API bool         IGSHARP_CALL IGSharp_FontGlyph_GetColored(IGSharp_FontGlyph* glyph);
IGSHARP_API bool         IGSHARP_CALL IGSharp_FontGlyph_GetVisible(IGSharp_FontGlyph* glyph);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_FontGlyph_GetSourceIdx(IGSharp_FontGlyph* glyph);
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_FontGlyph_GetCodepoint(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetAdvanceX(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetX0(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetY0(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetX1(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetY1(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetU0(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetV0(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetU1(IGSharp_FontGlyph* glyph);
IGSHARP_API float        IGSHARP_CALL IGSharp_FontGlyph_GetV1(IGSharp_FontGlyph* glyph);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_FontGlyph_GetPackId(IGSharp_FontGlyph* glyph);   // ImFontAtlasRectId (-1 if none); pass to IGSharp_FontAtlas_GetCustomRect to refresh UVs

// ImFontGlyphRangesBuilder
// --- ImFontGlyphRangesBuilder (opaque helper; ImWchar passed as uint16_t) ---
IGSHARP_API IGSharp_FontGlyphRangesBuilder* IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_Create(void);
IGSHARP_API void                            IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_Destroy(IGSharp_FontGlyphRangesBuilder* builder);
IGSHARP_API void                            IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_Clear(IGSharp_FontGlyphRangesBuilder* builder);
IGSHARP_API bool                            IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_GetBit(IGSharp_FontGlyphRangesBuilder* builder, size_t n);
IGSHARP_API void                            IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_SetBit(IGSharp_FontGlyphRangesBuilder* builder, size_t n);
IGSHARP_API void                            IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_AddChar(IGSharp_FontGlyphRangesBuilder* builder, uint16_t c);
IGSHARP_API void                            IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_AddText(IGSharp_FontGlyphRangesBuilder* builder, const char* text, size_t text_length);
IGSHARP_API void                            IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_AddRanges(IGSharp_FontGlyphRangesBuilder* builder, const uint16_t* ranges);
// Returns the required entry count, including the trailing 0. Call first with
// out_ranges=NULL/capacity=0, allocate that many entries, then call again.
// Copies up to out_ranges_capacity entries. If the return value exceeds capacity,
// the output is an incomplete prefix: it may lack a terminator or complete pairs
// and MUST NOT be used as glyph ranges. Retry with the returned capacity.
IGSHARP_API int32_t IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_BuildRanges(IGSharp_FontGlyphRangesBuilder* builder, uint16_t* out_ranges, int32_t out_ranges_capacity);

// ImFontAtlas custom rectangles
// ImFontAtlasRect: layout-compatible mirror of upstream ImFontAtlasRect.
// Output of GetCustomRect()/AddCustomRect(). Do not cache (only valid for current texture).
// Note: ImFontAtlasRectId is just a typedef for int32_t; pass/return it as plain int32_t.
typedef struct IGSharp_FontAtlasRect {
    uint16_t x, y;        // Position (in current texture)
    uint16_t w, h;        // Size
    IGSharp_Vec2   uv0, uv1;    // UV coordinates (in current texture)
} IGSharp_FontAtlasRect;

// ImFontAtlasFlags_
// Flags for ImFontAtlas build (passed to functions as plain int32_t).
typedef enum {
    IGSharp_FontAtlasFlags_None               = 0,
    IGSharp_FontAtlasFlags_NoPowerOfTwoHeight = 1 << 0,   // Don't round the height to next power of two
    IGSharp_FontAtlasFlags_NoMouseCursors     = 1 << 1,   // Don't build software mouse cursors into the atlas (save a little texture memory)
    IGSharp_FontAtlasFlags_NoBakedLines       = 1 << 2,   // Don't build anti-aliased line textures into the atlas (save a little texture memory). SINCE 1.93.0 THIS PREVENTS ANTI-ALIASED LINES FROM WORKING AND WILL DISABLE THEM.
    IGSharp_FontAtlasFlags_NoBakedRoundCorners= 1 << 3,   // Don't build round corners into the atlas.
} IGSharp_FontAtlasFlags;

// ImFontAtlas
// Construct a standalone atlas (contexts normally create & own their own — reach that one via
// the IGSharp_IO.Fonts field). Create one here only to share it across contexts by passing it to
// IGSharp_CreateContext(); you then own it and must call IGSharp_FontAtlas_Destroy after the
// sharing contexts are destroyed.
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryTTFTransfer(IGSharp_FontAtlas* atlas, void* font_data, int32_t font_data_size, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges);
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryTTFBorrow(IGSharp_FontAtlas* atlas, const void* font_data, int32_t font_data_size, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges);
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryTTFCopy(IGSharp_FontAtlas* atlas, const void* font_data, int32_t font_data_size, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges);
IGSHARP_API IGSharp_TextureRef IGSHARP_CALL IGSharp_FontAtlas_GetTexRef(IGSharp_FontAtlas* atlas);
IGSHARP_API IGSharp_FontAtlas* IGSHARP_CALL IGSharp_FontAtlas_Create(void);
IGSHARP_API void               IGSHARP_CALL IGSharp_FontAtlas_Destroy(IGSharp_FontAtlas* atlas);
// font_cfg (const ImFontConfig*, may be NULL) and glyph_ranges (const ImWchar*/uint16_t*, may be
// NULL) mirror the upstream optional parameters: pass them to merge fonts, set oversampling, restrict
// glyph ranges, etc. Build a config with IGSharp_FontConfig_Create()/IGSharp_FontConfig_Set*().
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFont(IGSharp_FontAtlas* atlas, const IGSharp_FontConfig* font_cfg); // font_cfg: const ImFontConfig*
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontDefault(IGSharp_FontAtlas* atlas, const IGSharp_FontConfig* font_cfg);
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontDefaultVector(IGSharp_FontAtlas* atlas, const IGSharp_FontConfig* font_cfg);
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontDefaultBitmap(IGSharp_FontAtlas* atlas, const IGSharp_FontConfig* font_cfg);
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromFileTTF(IGSharp_FontAtlas* atlas, const char* filename, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges);
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryCompressedTTF(IGSharp_FontAtlas* atlas, const void* compressed_data, int32_t compressed_size, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges);
IGSHARP_API IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryCompressedBase85TTF(IGSharp_FontAtlas* atlas, const char* compressed_data_base85, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges);
IGSHARP_API void          IGSHARP_CALL IGSharp_FontAtlas_RemoveFont(IGSharp_FontAtlas* atlas, IGSharp_Font* font);
IGSHARP_API void          IGSHARP_CALL IGSharp_FontAtlas_Clear(IGSharp_FontAtlas* atlas);
IGSHARP_API void          IGSHARP_CALL IGSharp_FontAtlas_CompactCache(IGSharp_FontAtlas* atlas);
IGSHARP_API void          IGSHARP_CALL IGSharp_FontAtlas_SetFontLoader(IGSharp_FontAtlas* atlas, const IGSharp_FontLoader* font_loader); // font_loader: const ImFontLoader*
IGSHARP_API void          IGSHARP_CALL IGSharp_FontAtlas_ClearInputData(IGSharp_FontAtlas* atlas);
IGSHARP_API void          IGSHARP_CALL IGSharp_FontAtlas_ClearFonts(IGSharp_FontAtlas* atlas);
IGSHARP_API void          IGSHARP_CALL IGSharp_FontAtlas_ClearTexData(IGSharp_FontAtlas* atlas);

// --- Glyph Ranges ---
IGSHARP_API const uint16_t* IGSHARP_CALL IGSharp_FontAtlas_GetGlyphRangesDefault(IGSharp_FontAtlas* atlas); // const ImWchar*

// --- Fonts: Custom rectangles (ImFontAtlasRectId is int32_t; -1 == invalid) ---
IGSHARP_API int32_t  IGSHARP_CALL IGSharp_FontAtlas_AddCustomRect(IGSharp_FontAtlas* atlas, int32_t width, int32_t height, IGSharp_FontAtlasRect* out_r);
IGSHARP_API void IGSHARP_CALL IGSharp_FontAtlas_RemoveCustomRect(IGSharp_FontAtlas* atlas, int32_t id);
IGSHARP_API bool IGSHARP_CALL IGSharp_FontAtlas_GetCustomRect(IGSharp_FontAtlas* atlas, int32_t id, IGSharp_FontAtlasRect* out_r);

// ImFontAtlas member field accessors
// ImFontAtlas field accessors (ImFontAtlas is a behavioral struct, not mirrored)
// Input
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_FontAtlas_GetFlags(IGSharp_FontAtlas* atlas);                 // ImFontAtlasFlags
IGSHARP_API void  IGSHARP_CALL IGSharp_FontAtlas_SetFlags(IGSharp_FontAtlas* atlas, int32_t flags);      // ImFontAtlasFlags
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_FontAtlas_GetTexDesiredFormat(IGSharp_FontAtlas* atlas);      // ImTextureFormat
IGSHARP_API void  IGSHARP_CALL IGSharp_FontAtlas_SetTexDesiredFormat(IGSharp_FontAtlas* atlas, int32_t format); // ImTextureFormat
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_FontAtlas_GetTexGlyphPadding(IGSharp_FontAtlas* atlas);
IGSHARP_API void  IGSHARP_CALL IGSharp_FontAtlas_SetTexGlyphPadding(IGSharp_FontAtlas* atlas, int32_t padding);
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_FontAtlas_GetTexMinWidth(IGSharp_FontAtlas* atlas);
IGSHARP_API void  IGSHARP_CALL IGSharp_FontAtlas_SetTexMinWidth(IGSharp_FontAtlas* atlas, int32_t width);
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_FontAtlas_GetTexMinHeight(IGSharp_FontAtlas* atlas);
IGSHARP_API void  IGSHARP_CALL IGSharp_FontAtlas_SetTexMinHeight(IGSharp_FontAtlas* atlas, int32_t height);
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_FontAtlas_GetTexMaxWidth(IGSharp_FontAtlas* atlas);
IGSHARP_API void  IGSHARP_CALL IGSharp_FontAtlas_SetTexMaxWidth(IGSharp_FontAtlas* atlas, int32_t width);
IGSHARP_API int32_t   IGSHARP_CALL IGSharp_FontAtlas_GetTexMaxHeight(IGSharp_FontAtlas* atlas);
IGSHARP_API void  IGSHARP_CALL IGSharp_FontAtlas_SetTexMaxHeight(IGSharp_FontAtlas* atlas, int32_t height);
IGSHARP_API void* IGSHARP_CALL IGSharp_FontAtlas_GetUserData(IGSharp_FontAtlas* atlas);
IGSHARP_API void  IGSHARP_CALL IGSharp_FontAtlas_SetUserData(IGSharp_FontAtlas* atlas, void* user_data);
// Output
// Resolved low-level ImTextureID. Lossy: returns IGSHARP_TEXTUREID_INVALID until the
// renderer backend has uploaded the atlas texture. To bind the atlas into draw commands
// before/across uploads, use GetTexData below with the *TextureData image variants.
IGSHARP_API uint64_t   IGSHARP_CALL IGSharp_FontAtlas_GetTexID(IGSharp_FontAtlas* atlas);
IGSHARP_API IGSharp_TextureData* IGSHARP_CALL IGSharp_FontAtlas_GetTexData(IGSharp_FontAtlas* atlas);               // ImTextureData* (preserves deferred resolution)
IGSHARP_API bool                 IGSHARP_CALL IGSharp_FontAtlas_GetTexPixelsUseColors(IGSharp_FontAtlas* atlas);
IGSHARP_API void                 IGSHARP_CALL IGSharp_FontAtlas_SetTexPixelsUseColors(IGSharp_FontAtlas* atlas, bool v); // set true when rendering colored output into custom rects
IGSHARP_API IGSharp_Vec2         IGSHARP_CALL IGSharp_FontAtlas_GetTexUvScale(IGSharp_FontAtlas* atlas);
IGSHARP_API IGSharp_Vec2         IGSHARP_CALL IGSharp_FontAtlas_GetTexUvWhitePixel(IGSharp_FontAtlas* atlas);
IGSHARP_API int32_t                  IGSHARP_CALL IGSharp_FontAtlas_GetFontCount(IGSharp_FontAtlas* atlas);              // == Fonts.Size
IGSHARP_API IGSharp_Font*        IGSHARP_CALL IGSharp_FontAtlas_GetFont(IGSharp_FontAtlas* atlas, int32_t index);        // -> ImFont* (Fonts[index])
IGSHARP_API bool                 IGSHARP_CALL IGSharp_FontAtlas_GetTexIsBuilt(IGSharp_FontAtlas* atlas);
IGSHARP_API bool                 IGSHARP_CALL IGSharp_FontAtlas_GetLocked(IGSharp_FontAtlas* atlas);
IGSHARP_API bool                 IGSHARP_CALL IGSharp_FontAtlas_GetRendererHasTextures(IGSharp_FontAtlas* atlas);
IGSHARP_API const char*          IGSHARP_CALL IGSharp_FontAtlas_GetFontLoaderName(IGSharp_FontAtlas* atlas);     // == FontLoader->Name
IGSHARP_API uint32_t         IGSHARP_CALL IGSharp_FontAtlas_GetFontLoaderFlags(IGSharp_FontAtlas* atlas);            // shared font-loader flags (e.g. FreeType) for all fonts
IGSHARP_API void                 IGSHARP_CALL IGSharp_FontAtlas_SetFontLoaderFlags(IGSharp_FontAtlas* atlas, uint32_t flags);

// ImFontBaked accessors & methods
// ImFontBaked (runtime per-size data; pointers valid only for the current frame).
// Most members are [Internal]; exposed as accessor functions rather than a mirror struct.
IGSHARP_API IGSharp_FontGlyph* IGSHARP_CALL IGSharp_FontBaked_FindGlyph(IGSharp_FontBaked* baked, uint16_t c);            // ImWchar; returns ImFontGlyph* (U+FFFD fallback glyph if missing)
IGSHARP_API IGSharp_FontGlyph* IGSHARP_CALL IGSharp_FontBaked_FindGlyphNoFallback(IGSharp_FontBaked* baked, uint16_t c);  // ImWchar; returns ImFontGlyph*, NULL if glyph doesn't exist
IGSHARP_API float              IGSHARP_CALL IGSharp_FontBaked_GetCharAdvance(IGSharp_FontBaked* baked, uint16_t c);        // ImWchar
IGSHARP_API bool               IGSHARP_CALL IGSharp_FontBaked_IsGlyphLoaded(IGSharp_FontBaked* baked, uint16_t c);         // ImWchar
IGSHARP_API float              IGSHARP_CALL IGSharp_FontBaked_GetSize(IGSharp_FontBaked* baked);
IGSHARP_API float              IGSHARP_CALL IGSharp_FontBaked_GetAscent(IGSharp_FontBaked* baked);
IGSHARP_API float              IGSHARP_CALL IGSharp_FontBaked_GetDescent(IGSharp_FontBaked* baked);
IGSHARP_API float              IGSHARP_CALL IGSharp_FontBaked_GetFallbackAdvanceX(IGSharp_FontBaked* baked);
IGSHARP_API float              IGSHARP_CALL IGSharp_FontBaked_GetRasterizerDensity(IGSharp_FontBaked* baked);   // density this baked size is baked at
IGSHARP_API int32_t                IGSHARP_CALL IGSharp_FontBaked_GetGlyphsCount(IGSharp_FontBaked* baked);                  // enumerate all baked glyphs (Glyphs[])
IGSHARP_API IGSharp_FontGlyph* IGSHARP_CALL IGSharp_FontBaked_GetGlyph(IGSharp_FontBaked* baked, int32_t index);             // ImFontGlyph* at index
IGSHARP_API void               IGSHARP_CALL IGSharp_FontBaked_ClearOutputData(IGSharp_FontBaked* baked);                 // [Internal] Don't use unless you know what you're doing

// ImFontFlags_
typedef enum {
    IGSharp_FontFlags_None           = 0,
    IGSharp_FontFlags_NoLoadError    = 1 << 1,  // Disable throwing an error/assert when calling AddFontXXX() with missing file/data. Calling code is expected to check AddFontXXX() return value.
    IGSharp_FontFlags_NoLoadGlyphs   = 1 << 2,  // [Internal] Disable loading new glyphs.
    IGSharp_FontFlags_LockBakedSizes = 1 << 3,  // [Internal] Disable loading new baked sizes, disable garbage collecting current ones.
} IGSharp_FontFlags;

// ImFont accessors & methods
// ImFont (behavioral struct: 'font' is ImFont*)
IGSHARP_API bool               IGSHARP_CALL IGSharp_Font_IsGlyphInFont(IGSharp_Font* font, uint16_t c);
IGSHARP_API bool               IGSHARP_CALL IGSharp_Font_IsLoaded(IGSharp_Font* font);
IGSHARP_API const char*        IGSHARP_CALL IGSharp_Font_GetDebugName(IGSharp_Font* font);
IGSHARP_API IGSharp_FontBaked* IGSHARP_CALL IGSharp_Font_GetFontBaked(IGSharp_Font* font, float font_size, float density); // returns ImFontBaked*
IGSHARP_API IGSharp_Vec2       IGSHARP_CALL IGSharp_Font_CalcTextSizeA(IGSharp_Font* font, float size, float max_width, float wrap_width, const char* text_begin, size_t text_length, size_t* out_remaining);
IGSHARP_API size_t             IGSHARP_CALL IGSharp_Font_CalcWordWrapPosition(IGSharp_Font* font, float size, const char* text, size_t text_length, float wrap_width);
IGSHARP_API void               IGSHARP_CALL IGSharp_Font_RenderChar(IGSharp_Font* font, IGSharp_DrawList* draw_list, float size, IGSharp_Vec2 pos, uint32_t col, uint16_t c, const IGSharp_Vec4* cpu_fine_clip);
IGSHARP_API void               IGSHARP_CALL IGSharp_Font_RenderText(IGSharp_Font* font, IGSharp_DrawList* draw_list, float size, IGSharp_Vec2 pos, uint32_t col, IGSharp_Vec4 clip_rect, const char* text_begin, size_t text_length, float wrap_width, int32_t flags); // flags: ImDrawTextFlags
IGSHARP_API void IGSHARP_CALL IGSharp_Font_AddRemapCodepointToGlyphIndex(IGSharp_Font* font, uint16_t from_codepoint, int32_t font_src_idx, int32_t glyph_idx);
IGSHARP_API void IGSHARP_CALL IGSharp_Font_AddRemapCodepoint(IGSharp_Font* font, uint16_t from_codepoint, uint16_t to_codepoint);
IGSHARP_API bool               IGSHARP_CALL IGSharp_Font_IsGlyphRangeUnused(IGSharp_Font* font, uint32_t c_begin, uint32_t c_last);
IGSHARP_API void               IGSHARP_CALL IGSharp_Font_ClearOutputData(IGSharp_Font* font);               // [Internal] Don't use unless you know what you're doing
// ImFont field accessors
IGSHARP_API IGSharp_FontAtlas* IGSHARP_CALL IGSharp_Font_GetOwnerAtlas(IGSharp_Font* font);   // ImFontAtlas* this font was loaded into
IGSHARP_API int32_t                IGSHARP_CALL IGSharp_Font_GetFlags(IGSharp_Font* font); // ImFontFlags
IGSHARP_API void               IGSHARP_CALL IGSharp_Font_SetFlags(IGSharp_Font* font, int32_t flags); // ImFontFlags
IGSHARP_API uint16_t     IGSHARP_CALL IGSharp_Font_GetFallbackChar(IGSharp_Font* font);
IGSHARP_API void               IGSHARP_CALL IGSharp_Font_SetFallbackChar(IGSharp_Font* font, uint16_t c);
IGSHARP_API uint16_t     IGSHARP_CALL IGSharp_Font_GetEllipsisChar(IGSharp_Font* font);
IGSHARP_API void               IGSHARP_CALL IGSharp_Font_SetEllipsisChar(IGSharp_Font* font, uint16_t c);
// When swapping EllipsisChar to a custom char, clear EllipsisAutoBake so the "..." glyph isn't re-baked over it.
IGSHARP_API bool  IGSHARP_CALL IGSharp_Font_GetEllipsisAutoBake(IGSharp_Font* font);
IGSHARP_API void  IGSHARP_CALL IGSharp_Font_SetEllipsisAutoBake(IGSharp_Font* font, bool v);
IGSHARP_API float IGSHARP_CALL IGSharp_Font_GetLegacySize(IGSharp_Font* font);
IGSHARP_API void  IGSHARP_CALL IGSharp_Font_SetLegacySize(IGSharp_Font* font, float size);

//-----------------------------------------------------------------------------
// [SECTION] Viewports
//-----------------------------------------------------------------------------

// ImGuiViewportFlags_
// Flags stored in ImGuiViewport::Flags
typedef enum IGSharp_ViewportFlags
{
    IGSharp_ViewportFlags_None              = 0,
    IGSharp_ViewportFlags_IsPlatformWindow  = 1 << 0,   // Represent a Platform Window
    IGSharp_ViewportFlags_IsPlatformMonitor = 1 << 1,   // Represent a Platform Monitor (unused yet)
    IGSharp_ViewportFlags_OwnedByApp        = 1 << 2,   // Platform Window: Is created/managed by the application (rather than a dear imgui backend)
} IGSharp_ViewportFlags;

// ImGuiViewport
// Core fields (ID/Flags/Pos/Size/FramebufferScale/WorkPos/WorkSize) are intentionally read-only:
// Dear ImGui rewrites them every frame from io.DisplaySize etc., so a setter would have no lasting
// effect. Only the backend-owned PlatformHandle/PlatformHandleRaw fields below have setters.
IGSHARP_API uint32_t IGSHARP_CALL IGSharp_Viewport_GetID(IGSharp_Viewport* viewport);
IGSHARP_API int32_t          IGSHARP_CALL IGSharp_Viewport_GetFlags(IGSharp_Viewport* viewport); // ImGuiViewportFlags
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetPos(IGSharp_Viewport* viewport);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetSize(IGSharp_Viewport* viewport);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetFramebufferScale(IGSharp_Viewport* viewport);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetWorkPos(IGSharp_Viewport* viewport);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetWorkSize(IGSharp_Viewport* viewport);
IGSHARP_API void*        IGSHARP_CALL IGSharp_Viewport_GetPlatformHandle(IGSharp_Viewport* viewport);
IGSHARP_API void         IGSHARP_CALL IGSharp_Viewport_SetPlatformHandle(IGSharp_Viewport* viewport, void* handle);
IGSHARP_API void*        IGSHARP_CALL IGSharp_Viewport_GetPlatformHandleRaw(IGSharp_Viewport* viewport);
IGSHARP_API void         IGSHARP_CALL IGSharp_Viewport_SetPlatformHandleRaw(IGSharp_Viewport* viewport, void* handle);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetCenter(IGSharp_Viewport* viewport);
IGSHARP_API IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetWorkCenter(IGSharp_Viewport* viewport);

//-----------------------------------------------------------------------------
// [SECTION] Platform Dependent Interfaces
//-----------------------------------------------------------------------------

// ImGuiPlatformIO (accessors)
// ImGuiPlatformIO is downgraded to accessors: it interleaves raw C function pointers
// (Platform_GetClipboardTextFn/Platform_SetClipboardTextFn/Platform_OpenInShellFn/
// Platform_SetImeDataFn) taking ImGuiContext*/ImGuiViewport*/ImGuiPlatformImeData* and an
// ImVector<ImTextureData*> Textures (backend-internal), so it is NOT a faithful POD mirror.
// The struct is opaque; obtain a pointer via IGSharp_GetPlatformIO() (declared above).

// Function-pointer typedefs for the clipboard/open-in-shell/IME override setters.
// viewport/ime_data are opaque (ImGuiViewport* / ImGuiPlatformImeData*).
typedef const char* (IGSHARP_CALL *IGSharp_Platform_GetClipboardTextFn)(IGSharp_Context* ctx);
typedef void        (IGSHARP_CALL *IGSharp_Platform_SetClipboardTextFn)(IGSharp_Context* ctx, const char* text);
typedef bool        (IGSHARP_CALL *IGSharp_Platform_OpenInShellFn)(IGSharp_Context* ctx, const char* path);
typedef void        (IGSHARP_CALL *IGSharp_Platform_SetImeDataFn)(IGSharp_Context* ctx, IGSharp_Viewport* viewport, IGSharp_PlatformImeData* ime_data);

// Override setters for the platform handler function pointers, each followed by the
// accessors for its user-data field (mirroring the upstream field interleaving).
IGSHARP_API IGSharp_Platform_SetImeDataFn IGSHARP_CALL IGSharp_PlatformIO_GetPlatformSetImeDataFn(IGSharp_PlatformIO* pio);
IGSHARP_API IGSharp_Platform_OpenInShellFn IGSHARP_CALL IGSharp_PlatformIO_GetPlatformOpenInShellFn(IGSharp_PlatformIO* pio);
IGSHARP_API IGSharp_Platform_SetClipboardTextFn IGSHARP_CALL IGSharp_PlatformIO_GetPlatformSetClipboardTextFn(IGSharp_PlatformIO* pio);
IGSHARP_API IGSharp_Platform_GetClipboardTextFn IGSHARP_CALL IGSharp_PlatformIO_GetPlatformGetClipboardTextFn(IGSharp_PlatformIO* pio);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformGetClipboardTextFn(IGSharp_PlatformIO* pio, IGSharp_Platform_GetClipboardTextFn fn);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformSetClipboardTextFn(IGSharp_PlatformIO* pio, IGSharp_Platform_SetClipboardTextFn fn);
IGSHARP_API void*          IGSHARP_CALL IGSharp_PlatformIO_GetPlatformClipboardUserData(IGSharp_PlatformIO* pio);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformClipboardUserData(IGSharp_PlatformIO* pio, void* user_data);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformOpenInShellFn(IGSharp_PlatformIO* pio, IGSharp_Platform_OpenInShellFn fn);
IGSHARP_API void*          IGSHARP_CALL IGSharp_PlatformIO_GetPlatformOpenInShellUserData(IGSharp_PlatformIO* pio);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformOpenInShellUserData(IGSharp_PlatformIO* pio, void* user_data);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformSetImeDataFn(IGSharp_PlatformIO* pio, IGSharp_Platform_SetImeDataFn fn);
IGSHARP_API void*          IGSHARP_CALL IGSharp_PlatformIO_GetPlatformImeUserData(IGSharp_PlatformIO* pio);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformImeUserData(IGSharp_PlatformIO* pio, void* user_data);
IGSHARP_API uint16_t IGSHARP_CALL IGSharp_PlatformIO_GetPlatformLocaleDecimalPoint(IGSharp_PlatformIO* pio); // ImWchar
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformLocaleDecimalPoint(IGSharp_PlatformIO* pio, uint16_t c); // ImWchar
// Session start date as YYYYMMDD; zero disables date-based ini cleanup.
IGSHARP_API int32_t            IGSHARP_CALL IGSharp_PlatformIO_GetPlatformSessionDate(IGSharp_PlatformIO* pio);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetPlatformSessionDate(IGSharp_PlatformIO* pio, int32_t date);
IGSHARP_API int32_t            IGSHARP_CALL IGSharp_PlatformIO_GetRendererTextureMaxWidth(IGSharp_PlatformIO* pio);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetRendererTextureMaxWidth(IGSharp_PlatformIO* pio, int32_t v);
IGSHARP_API int32_t            IGSHARP_CALL IGSharp_PlatformIO_GetRendererTextureMaxHeight(IGSharp_PlatformIO* pio);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetRendererTextureMaxHeight(IGSharp_PlatformIO* pio, int32_t v);
IGSHARP_API void*          IGSHARP_CALL IGSharp_PlatformIO_GetRendererRenderState(IGSharp_PlatformIO* pio);
IGSHARP_API void           IGSHARP_CALL IGSharp_PlatformIO_SetRendererRenderState(IGSharp_PlatformIO* pio, void* render_state);

// Standard renderer callbacks may be NULL when unsupported. Use with DrawList_AddCallback.
// Custom renderers may install these; keep callback delegates alive until cleared.
IGSHARP_API IGSharp_DrawCallback IGSHARP_CALL IGSharp_PlatformIO_GetDrawCallbackResetRenderState(IGSharp_PlatformIO* pio);
IGSHARP_API void IGSHARP_CALL IGSharp_PlatformIO_SetDrawCallbackResetRenderState(IGSharp_PlatformIO* pio, IGSharp_DrawCallback callback);
IGSHARP_API IGSharp_DrawCallback IGSHARP_CALL IGSharp_PlatformIO_GetDrawCallbackSetSamplerLinear(IGSharp_PlatformIO* pio);
IGSHARP_API void IGSHARP_CALL IGSharp_PlatformIO_SetDrawCallbackSetSamplerLinear(IGSharp_PlatformIO* pio, IGSharp_DrawCallback callback);
IGSHARP_API IGSharp_DrawCallback IGSHARP_CALL IGSharp_PlatformIO_GetDrawCallbackSetSamplerNearest(IGSharp_PlatformIO* pio);
IGSHARP_API void IGSHARP_CALL IGSharp_PlatformIO_SetDrawCallbackSetSamplerNearest(IGSharp_PlatformIO* pio, IGSharp_DrawCallback callback);
IGSHARP_API IGSharp_DrawCallback IGSHARP_CALL IGSharp_PlatformIO_GetDrawCallbackSetSamplerFromTex(IGSharp_PlatformIO* pio);
IGSHARP_API void IGSHARP_CALL IGSharp_PlatformIO_SetDrawCallbackSetSamplerFromTex(IGSharp_PlatformIO* pio, IGSharp_DrawCallback callback);

// Textures list (ImVector<ImTextureData*>). Needed by a renderer backend to destroy textures at shutdown,
// when no ImDrawData is available. GetTexture returns the ImTextureData* at index.
IGSHARP_API int32_t                  IGSHARP_CALL IGSharp_PlatformIO_GetTexturesCount(IGSharp_PlatformIO* pio);
IGSHARP_API IGSharp_TextureData* IGSHARP_CALL IGSharp_PlatformIO_GetTexture(IGSharp_PlatformIO* pio, int32_t index);

// Member functions.
IGSHARP_API void IGSHARP_CALL IGSharp_PlatformIO_ClearPlatformHandlers(IGSharp_PlatformIO* pio);
IGSHARP_API void IGSHARP_CALL IGSharp_PlatformIO_ClearRendererHandlers(IGSharp_PlatformIO* pio);

// ImGuiPlatformImeData
// Platform IME data for the platform_io.Platform_SetImeDataFn() callback.
// Pure POD — layout-compatible MIRROR of ImGuiPlatformImeData. The C# side
// reads this via the ImGuiPlatformImeData* pointer passed into that callback.
struct IGSharp_PlatformImeData {
    bool          WantVisible;       // A widget wants the IME to be visible.
    bool          WantTextInput;     // A widget wants text input, not necessarily IME to be visible.
    IGSharp_Vec2  InputPos;          // Position of input cursor (for IME).
    float         InputLineHeight;   // Line height (for IME).
    uint32_t  ViewportId;        // ImGuiID — ID of platform window/viewport.
};

//-----------------------------------------------------------------------------
// [SECTION] Obsolete functions and types
//-----------------------------------------------------------------------------
// (none — built with IMGUI_DISABLE_OBSOLETE_FUNCTIONS; obsolete upstream APIs are not exposed)
