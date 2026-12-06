#include "imgui_sharp.h"
#include "imgui.h"

// Helper: cast between our Vec2/Vec4 and ImGui's (layout-compatible)
static inline ImVec2 ToImVec2(IGSharp_Vec2 v) { return ImVec2(v.x, v.y); }
static inline ImVec4 ToImVec4(IGSharp_Vec4 v) { return ImVec4(v.x, v.y, v.z, v.w); }
static inline IGSharp_Vec2 FromImVec2(ImVec2 v) { return { v.x, v.y }; }

// The wrapper owns this POD layout; it does not alias upstream ImTextureRef.
static inline ImTextureRef ToTexRef(IGSharp_TextureRef texture)
{
    IM_ASSERT(texture.Data == nullptr || texture.ID == 0);
    return texture.Data ? texture.Data->GetTexRef() : ImTextureRef((ImTextureID)texture.ID);
}
static inline IGSharp_TextureRef FromTexRef(ImTextureRef texture)
{ return { (uint64_t)texture._TexID, texture._TexData }; }
static inline const char* TextBegin(const char* text, size_t length)
{ IM_ASSERT(text || length == 0); return text ? text : ""; }
static inline const char* TextEnd(const char* text, size_t length)
{ return TextBegin(text, length) + length; }

// --- Cast helpers (hoisted so definitions below can be reordered freely) ---
static inline ImDrawList* DL(void* p) { return (ImDrawList*)p; }
static inline ImGuiIO* AsIO(IGSharp_IO* io) { return reinterpret_cast<ImGuiIO*>(io); }
static inline ImDrawData* DD(void* p) { return (ImDrawData*)p; }
static inline ImDrawCmd* DC(void* p) { return (ImDrawCmd*)p; }
static inline ImDrawListSplitter* DLS(void* p) { return (ImDrawListSplitter*)p; }
static inline ImTextureData* TD(void* p) { return (ImTextureData*)p; }
static inline ImFontConfig* FC(void* p) { return (ImFontConfig*)p; }
static inline ImFont* FONT(void* p) { return (ImFont*)p; }
static inline ImGuiPlatformIO* PIO(IGSharp_PlatformIO* p) { return reinterpret_cast<ImGuiPlatformIO*>(p); }
static inline const ImGuiPayload* PL(void* p) { return (const ImGuiPayload*)(p); }
static inline ImGuiMultiSelectIO* MS(void* p) { return (ImGuiMultiSelectIO*)(p); }
static inline ImGuiSelectionRequest* SR(void* p) { return (ImGuiSelectionRequest*)(p); }
static inline ImGuiTableSortSpecs* TSS(void* p) { return (ImGuiTableSortSpecs*)(p); }
static inline const ImGuiTableColumnSortSpecs* TCS(void* p) { return (const ImGuiTableColumnSortSpecs*)(p); }
static inline ImGuiInputTextCallbackData* CBD(void* p) { return (ImGuiInputTextCallbackData*)(p); }
static inline ImGuiSizeCallbackData* SCBD(void* p) { return (ImGuiSizeCallbackData*)(p); }
static inline ImGuiSelectionBasicStorage* SBS(void* p) { return (ImGuiSelectionBasicStorage*)(p); }
static inline ImGuiSelectionExternalStorage* SES(void* p) { return (ImGuiSelectionExternalStorage*)(p); }

//-----------------------------------------------------------------------------
// [SECTION] Header mess
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// [SECTION] Dear ImGui end-user API functions
//-----------------------------------------------------------------------------

// Context creation and access

IGSharp_Context* IGSHARP_CALL IGSharp_CreateContext(IGSharp_FontAtlas* shared_font_atlas) { return reinterpret_cast<IGSharp_Context*>(ImGui::CreateContext((ImFontAtlas*)shared_font_atlas)); }
void IGSHARP_CALL IGSharp_DestroyContext(IGSharp_Context* ctx) { ImGui::DestroyContext(reinterpret_cast<ImGuiContext*>(ctx)); }
IGSharp_Context* IGSHARP_CALL IGSharp_GetCurrentContext(void)   { return reinterpret_cast<IGSharp_Context*>(ImGui::GetCurrentContext()); }
void IGSHARP_CALL IGSharp_SetCurrentContext(IGSharp_Context* ctx) { ImGui::SetCurrentContext(reinterpret_cast<ImGuiContext*>(ctx)); }

// Main

IGSharp_IO* IGSHARP_CALL IGSharp_GetIO(void)    { return reinterpret_cast<IGSharp_IO*>(&ImGui::GetIO()); }
IGSharp_Style* IGSHARP_CALL IGSharp_GetStyle(void) { return reinterpret_cast<IGSharp_Style*>(&ImGui::GetStyle()); }
IGSharp_PlatformIO* IGSHARP_CALL IGSharp_GetPlatformIO(void) { return reinterpret_cast<IGSharp_PlatformIO*>(&ImGui::GetPlatformIO()); }
void IGSHARP_CALL IGSharp_NewFrame(void)            { ImGui::NewFrame(); }
void IGSHARP_CALL IGSharp_EndFrame(void)            { ImGui::EndFrame(); }
void IGSHARP_CALL IGSharp_Render(void)              { ImGui::Render(); }
IGSharp_DrawData* IGSHARP_CALL IGSharp_GetDrawData(void)         { return ImGui::GetDrawData(); }

// Demo, Debug, Information

void IGSHARP_CALL IGSharp_ShowDemoWindow(bool* p_open)       { ImGui::ShowDemoWindow(p_open); }
void IGSHARP_CALL IGSharp_ShowMetricsWindow(bool* p_open)    { ImGui::ShowMetricsWindow(p_open); }
void IGSHARP_CALL IGSharp_ShowDebugLogWindow(bool* p_open)                   { ImGui::ShowDebugLogWindow(p_open); }
void IGSHARP_CALL IGSharp_ShowIDStackToolWindow(bool* p_open)                { ImGui::ShowIDStackToolWindow(p_open); }
void IGSHARP_CALL IGSharp_ShowAboutWindow(bool* p_open)                      { ImGui::ShowAboutWindow(p_open); }
void IGSHARP_CALL IGSharp_ShowStyleEditor(IGSharp_Style* ref)                { ImGui::ShowStyleEditor(reinterpret_cast<ImGuiStyle*>(ref)); }
bool IGSHARP_CALL IGSharp_ShowStyleSelector(const char* label)               { return ImGui::ShowStyleSelector(label); }
void IGSHARP_CALL IGSharp_ShowFontSelector(const char* label)                { ImGui::ShowFontSelector(label); }
void IGSHARP_CALL IGSharp_ShowUserGuide(void)                                { ImGui::ShowUserGuide(); }
const char* IGSHARP_CALL IGSharp_GetVersion(void)          { return ImGui::GetVersion(); }
int32_t IGSHARP_CALL IGSharp_GetVersionNumber(void)             { return IMGUI_VERSION_NUM; }

// Styles

void IGSHARP_CALL IGSharp_StyleColorsDark(IGSharp_Style* dst)    { ImGui::StyleColorsDark(reinterpret_cast<ImGuiStyle*>(dst)); }
void IGSHARP_CALL IGSharp_StyleColorsLight(IGSharp_Style* dst)   { ImGui::StyleColorsLight(reinterpret_cast<ImGuiStyle*>(dst)); }
void IGSHARP_CALL IGSharp_StyleColorsClassic(IGSharp_Style* dst) { ImGui::StyleColorsClassic(reinterpret_cast<ImGuiStyle*>(dst)); }

// Windows

bool IGSHARP_CALL IGSharp_Begin(const char* name, bool* p_open, int32_t flags)
{ return ImGui::Begin(name, p_open, flags); }

void IGSHARP_CALL IGSharp_End(void) { ImGui::End(); }

// Child Windows

bool IGSHARP_CALL IGSharp_BeginChild(const char* str_id, IGSharp_Vec2 size, int32_t child_flags, int32_t window_flags)
{ return ImGui::BeginChild(str_id, ToImVec2(size), child_flags, window_flags); }

bool IGSHARP_CALL IGSharp_BeginChildID(uint32_t id, IGSharp_Vec2 size, int32_t child_flags, int32_t window_flags)
{ return ImGui::BeginChild((ImGuiID)id, ToImVec2(size), child_flags, window_flags); }

void IGSHARP_CALL IGSharp_EndChild(void) { ImGui::EndChild(); }

// Windows Utilities

bool IGSHARP_CALL IGSharp_IsWindowAppearing(void)            { return ImGui::IsWindowAppearing(); }
bool IGSHARP_CALL IGSharp_IsWindowCollapsed(void)            { return ImGui::IsWindowCollapsed(); }
bool IGSHARP_CALL IGSharp_IsWindowFocused(int32_t flags)         { return ImGui::IsWindowFocused(flags); }
bool IGSHARP_CALL IGSharp_IsWindowHovered(int32_t flags)         { return ImGui::IsWindowHovered(flags); }
IGSharp_DrawList* IGSHARP_CALL IGSharp_GetWindowDrawList(void)                    { return ImGui::GetWindowDrawList(); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetWindowPos(void)         { return FromImVec2(ImGui::GetWindowPos()); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetWindowSize(void)        { return FromImVec2(ImGui::GetWindowSize()); }
float IGSHARP_CALL IGSharp_GetWindowWidth(void)              { return ImGui::GetWindowWidth(); }
float IGSHARP_CALL IGSharp_GetWindowHeight(void)             { return ImGui::GetWindowHeight(); }

// Window manipulation

void IGSHARP_CALL IGSharp_SetNextWindowPos(IGSharp_Vec2 pos, int32_t cond, IGSharp_Vec2 pivot)
{ ImGui::SetNextWindowPos(ToImVec2(pos), cond, ToImVec2(pivot)); }

void IGSHARP_CALL IGSharp_SetNextWindowSize(IGSharp_Vec2 size, int32_t cond)
{ ImGui::SetNextWindowSize(ToImVec2(size), cond); }

void IGSHARP_CALL IGSharp_SetNextWindowSizeConstraints(IGSharp_Vec2 size_min, IGSharp_Vec2 size_max, IGSharp_SizeCallback custom_callback, void* custom_callback_data)
{ ImGui::SetNextWindowSizeConstraints(ToImVec2(size_min), ToImVec2(size_max), reinterpret_cast<ImGuiSizeCallback>(custom_callback), custom_callback_data); }

void IGSHARP_CALL IGSharp_SetNextWindowContentSize(IGSharp_Vec2 size)        { ImGui::SetNextWindowContentSize(ToImVec2(size)); }

void IGSHARP_CALL IGSharp_SetNextWindowCollapsed(bool collapsed, int32_t cond)
{ ImGui::SetNextWindowCollapsed(collapsed, cond); }

void IGSHARP_CALL IGSharp_SetNextWindowFocus(void)          { ImGui::SetNextWindowFocus(); }
void IGSHARP_CALL IGSharp_SetNextWindowScroll(IGSharp_Vec2 scroll)           { ImGui::SetNextWindowScroll(ToImVec2(scroll)); }
void IGSHARP_CALL IGSharp_SetNextWindowBgAlpha(float alpha)  { ImGui::SetNextWindowBgAlpha(alpha); }
void IGSHARP_CALL IGSharp_SetWindowPos(IGSharp_Vec2 pos, int32_t cond)            { ImGui::SetWindowPos(ToImVec2(pos), cond); }
void IGSHARP_CALL IGSharp_SetWindowSize(IGSharp_Vec2 size, int32_t cond)          { ImGui::SetWindowSize(ToImVec2(size), cond); }
void IGSHARP_CALL IGSharp_SetWindowCollapsed(bool collapsed, int32_t cond)        { ImGui::SetWindowCollapsed(collapsed, cond); }
void IGSHARP_CALL IGSharp_SetWindowFocus(void)                                { ImGui::SetWindowFocus(); }
void IGSHARP_CALL IGSharp_SetWindowPosNamed(const char* name, IGSharp_Vec2 pos, int32_t cond)   { ImGui::SetWindowPos(name, ToImVec2(pos), cond); }
void IGSHARP_CALL IGSharp_SetWindowSizeNamed(const char* name, IGSharp_Vec2 size, int32_t cond) { ImGui::SetWindowSize(name, ToImVec2(size), cond); }
void IGSHARP_CALL IGSharp_SetWindowCollapsedNamed(const char* name, bool collapsed, int32_t cond) { ImGui::SetWindowCollapsed(name, collapsed, cond); }
void IGSHARP_CALL IGSharp_SetWindowFocusNamed(const char* name)              { ImGui::SetWindowFocus(name); }

// Windows Scrolling

float IGSHARP_CALL IGSharp_GetScrollX(void)                                  { return ImGui::GetScrollX(); }
float IGSHARP_CALL IGSharp_GetScrollY(void)                                  { return ImGui::GetScrollY(); }
void IGSHARP_CALL IGSharp_SetScrollX(float scroll_x)                        { ImGui::SetScrollX(scroll_x); }
void IGSHARP_CALL IGSharp_SetScrollY(float scroll_y)                        { ImGui::SetScrollY(scroll_y); }
float IGSHARP_CALL IGSharp_GetScrollMaxX(void)                               { return ImGui::GetScrollMaxX(); }
float IGSHARP_CALL IGSharp_GetScrollMaxY(void)                               { return ImGui::GetScrollMaxY(); }
void IGSHARP_CALL IGSharp_SetScrollHereX(float center_x_ratio)              { ImGui::SetScrollHereX(center_x_ratio); }
void IGSHARP_CALL IGSharp_SetScrollHereY(float center_y_ratio)              { ImGui::SetScrollHereY(center_y_ratio); }
void IGSHARP_CALL IGSharp_SetScrollFromPosX(float local_x, float ratio)     { ImGui::SetScrollFromPosX(local_x, ratio); }
void IGSHARP_CALL IGSharp_SetScrollFromPosY(float local_y, float ratio)     { ImGui::SetScrollFromPosY(local_y, ratio); }

// Parameters stacks (font)

void IGSHARP_CALL IGSharp_PushFont(IGSharp_Font* font, float font_size_base_unscaled)
{ ImGui::PushFont((ImFont*)font, font_size_base_unscaled); }

void IGSHARP_CALL IGSharp_PopFont(void)                      { ImGui::PopFont(); }
IGSharp_Font* IGSHARP_CALL IGSharp_GetFont(void)                     { return ImGui::GetFont(); }
float IGSHARP_CALL IGSharp_GetFontSize(void)                 { return ImGui::GetFontSize(); }
IGSharp_FontBaked* IGSHARP_CALL IGSharp_GetFontBaked(void)                { return ImGui::GetFontBaked(); }

// Parameters stacks (shared)

void IGSHARP_CALL IGSharp_PushStyleColorU32(int32_t idx, uint32_t col)
{ ImGui::PushStyleColor(idx, (ImU32)col); }

void IGSHARP_CALL IGSharp_PushStyleColorVec4(int32_t idx, IGSharp_Vec4 col)
{ ImGui::PushStyleColor(idx, ToImVec4(col)); }

void IGSHARP_CALL IGSharp_PopStyleColor(int32_t count)          { ImGui::PopStyleColor(count); }

void IGSHARP_CALL IGSharp_PushStyleVarFloat(int32_t idx, float val)
{ ImGui::PushStyleVar(idx, val); }

void IGSHARP_CALL IGSharp_PushStyleVarVec2(int32_t idx, IGSharp_Vec2 val)
{ ImGui::PushStyleVar(idx, ToImVec2(val)); }

void IGSHARP_CALL IGSharp_PushStyleVarX(int32_t idx, float val_x) { ImGui::PushStyleVarX(idx, val_x); }
void IGSHARP_CALL IGSharp_PushStyleVarY(int32_t idx, float val_y) { ImGui::PushStyleVarY(idx, val_y); }
void IGSHARP_CALL IGSharp_PopStyleVar(int32_t count)            { ImGui::PopStyleVar(count); }
void IGSHARP_CALL IGSharp_PushItemFlag(int32_t option, bool enabled)             { ImGui::PushItemFlag((ImGuiItemFlags)option, enabled); }
void IGSHARP_CALL IGSharp_PopItemFlag(void)                                  { ImGui::PopItemFlag(); }

// Parameters stacks (current window)

void IGSHARP_CALL IGSharp_PushItemWidth(float w)            { ImGui::PushItemWidth(w); }
void IGSHARP_CALL IGSharp_PopItemWidth(void)                { ImGui::PopItemWidth(); }
void IGSHARP_CALL IGSharp_SetNextItemWidth(float w)         { ImGui::SetNextItemWidth(w); }
float IGSHARP_CALL IGSharp_CalcItemWidth(void)               { return ImGui::CalcItemWidth(); }
void IGSHARP_CALL IGSharp_PushTextWrapPos(float pos)        { ImGui::PushTextWrapPos(pos); }
void IGSHARP_CALL IGSharp_PopTextWrapPos(void)              { ImGui::PopTextWrapPos(); }

// Style read access

IGSharp_Vec2 IGSHARP_CALL IGSharp_GetFontTexUvWhitePixel(void) { return FromImVec2(ImGui::GetFontTexUvWhitePixel()); }
uint32_t IGSHARP_CALL IGSharp_GetColorU32(int32_t idx, float alpha_mul)        { return ImGui::GetColorU32((ImGuiCol)idx, alpha_mul); }
uint32_t IGSHARP_CALL IGSharp_GetColorU32Vec4(IGSharp_Vec4 col)            { return ImGui::GetColorU32(ToImVec4(col)); }
uint32_t IGSHARP_CALL IGSharp_GetColorU32Packed(uint32_t col, float a) { return ImGui::GetColorU32((ImU32)col, a); }

IGSharp_Vec4 IGSHARP_CALL IGSharp_GetStyleColorVec4(int32_t idx)
{
    const ImVec4& v = ImGui::GetStyleColorVec4(idx);
    return { v.x, v.y, v.z, v.w };
}

// Layout cursor positioning

IGSharp_Vec2 IGSHARP_CALL IGSharp_GetCursorScreenPos(void)   { return FromImVec2(ImGui::GetCursorScreenPos()); }
void IGSHARP_CALL IGSharp_SetCursorScreenPos(IGSharp_Vec2 p) { ImGui::SetCursorScreenPos(ToImVec2(p)); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetContentRegionAvail(void){ return FromImVec2(ImGui::GetContentRegionAvail()); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetCursorPos(void)         { return FromImVec2(ImGui::GetCursorPos()); }
float IGSHARP_CALL IGSharp_GetCursorPosX(void)               { return ImGui::GetCursorPosX(); }
float IGSHARP_CALL IGSharp_GetCursorPosY(void)               { return ImGui::GetCursorPosY(); }
void IGSHARP_CALL IGSharp_SetCursorPos(IGSharp_Vec2 p)       { ImGui::SetCursorPos(ToImVec2(p)); }
void IGSHARP_CALL IGSharp_SetCursorPosX(float local_x)      { ImGui::SetCursorPosX(local_x); }
void IGSHARP_CALL IGSharp_SetCursorPosY(float local_y)      { ImGui::SetCursorPosY(local_y); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetCursorStartPos(void)    { return FromImVec2(ImGui::GetCursorStartPos()); }

// Other layout functions

void IGSHARP_CALL IGSharp_Separator(void)                    { ImGui::Separator(); }
void IGSHARP_CALL IGSharp_SameLine(float offset, float spacing) { ImGui::SameLine(offset, spacing); }
void IGSHARP_CALL IGSharp_NewLine(void)                      { ImGui::NewLine(); }
void IGSHARP_CALL IGSharp_Spacing(void)                      { ImGui::Spacing(); }
void IGSHARP_CALL IGSharp_Dummy(IGSharp_Vec2 size)           { ImGui::Dummy(ToImVec2(size)); }
void IGSHARP_CALL IGSharp_Indent(float indent_w)             { ImGui::Indent(indent_w); }
void IGSHARP_CALL IGSharp_Unindent(float indent_w)           { ImGui::Unindent(indent_w); }
void IGSHARP_CALL IGSharp_BeginGroup(void)                   { ImGui::BeginGroup(); }
void IGSHARP_CALL IGSharp_EndGroup(void)                     { ImGui::EndGroup(); }
void IGSHARP_CALL IGSharp_AlignTextToFramePadding(void)     { ImGui::AlignTextToFramePadding(); }
float IGSHARP_CALL IGSharp_GetTextLineHeight(void)           { return ImGui::GetTextLineHeight(); }
float IGSHARP_CALL IGSharp_GetTextLineHeightWithSpacing(void){ return ImGui::GetTextLineHeightWithSpacing(); }
float IGSHARP_CALL IGSharp_GetFrameHeight(void)              { return ImGui::GetFrameHeight(); }
float IGSHARP_CALL IGSharp_GetFrameHeightWithSpacing(void)   { return ImGui::GetFrameHeightWithSpacing(); }

// ID stack/scopes

void IGSHARP_CALL IGSharp_PushIDStr(const char* str_id)      { ImGui::PushID(str_id); }
void IGSHARP_CALL IGSharp_PushIDStrRange(const char* str_id_begin, size_t str_id_length) {
    str_id_begin = TextBegin(str_id_begin, str_id_length); ImGui::PushID(str_id_begin, TextEnd(str_id_begin, str_id_length)); }
void IGSHARP_CALL IGSharp_PushIDPtr(const void* ptr_id)      { ImGui::PushID(ptr_id); }
void IGSHARP_CALL IGSharp_PushIDInt(int32_t int_id)              { ImGui::PushID(int_id); }
void IGSHARP_CALL IGSharp_PopID(void)                        { ImGui::PopID(); }
uint32_t IGSHARP_CALL IGSharp_GetIDStr(const char* str_id){ return ImGui::GetID(str_id); }
uint32_t IGSHARP_CALL IGSharp_GetIDStrRange(const char* str_id_begin, size_t str_id_length) {
    str_id_begin = TextBegin(str_id_begin, str_id_length); return ImGui::GetID(str_id_begin, TextEnd(str_id_begin, str_id_length)); }
uint32_t IGSHARP_CALL IGSharp_GetIDPtr(const void* ptr_id) { return ImGui::GetID(ptr_id); }
uint32_t IGSHARP_CALL IGSharp_GetIDInt(int32_t int_id)       { return ImGui::GetID(int_id); }

// Widgets: Text

void IGSHARP_CALL IGSharp_TextUnformatted(const char* text, size_t text_length)
{
    text = TextBegin(text, text_length); ImGui::TextUnformatted(text, TextEnd(text, text_length)); }

void IGSHARP_CALL IGSharp_Text(const char* text)             { ImGui::Text("%s", text); }

void IGSHARP_CALL IGSharp_TextColored(IGSharp_Vec4 col, const char* text)
{ ImGui::TextColored(ToImVec4(col), "%s", text); }

void IGSHARP_CALL IGSharp_TextDisabled(const char* text)     { ImGui::TextDisabled("%s", text); }
void IGSHARP_CALL IGSharp_TextWrapped(const char* text)      { ImGui::TextWrapped("%s", text); }

void IGSHARP_CALL IGSharp_LabelText(const char* label, const char* text)
{ ImGui::LabelText(label, "%s", text); }

void IGSHARP_CALL IGSharp_BulletText(const char* text)       { ImGui::BulletText("%s", text); }
void IGSHARP_CALL IGSharp_SeparatorText(const char* label)   { ImGui::SeparatorText(label); }

// Widgets: Main

bool IGSHARP_CALL IGSharp_Button(const char* label, IGSharp_Vec2 size)
{ return ImGui::Button(label, ToImVec2(size)); }

bool IGSHARP_CALL IGSharp_SmallButton(const char* label)     { return ImGui::SmallButton(label); }

bool IGSHARP_CALL IGSharp_InvisibleButton(const char* str_id, IGSharp_Vec2 size, int32_t flags)
{ return ImGui::InvisibleButton(str_id, ToImVec2(size), flags); }

bool IGSHARP_CALL IGSharp_ArrowButton(const char* str_id, int32_t dir)
{ return ImGui::ArrowButton(str_id, (ImGuiDir)dir); }

bool IGSHARP_CALL IGSharp_Checkbox(const char* label, bool* v)
{ return ImGui::Checkbox(label, v); }

bool IGSHARP_CALL IGSharp_CheckboxFlags(const char* label, int32_t* flags, int32_t flags_value)
{ return ImGui::CheckboxFlags(label, flags, flags_value); }

bool IGSHARP_CALL IGSharp_CheckboxFlagsUInt(const char* label, uint32_t* flags, uint32_t flags_value)
{ return ImGui::CheckboxFlags(label, flags, flags_value); }

bool IGSHARP_CALL IGSharp_RadioButton(const char* label, bool active)
{ return ImGui::RadioButton(label, active); }

bool IGSHARP_CALL IGSharp_RadioButtonInt(const char* label, int32_t* v, int32_t v_button)
{ return ImGui::RadioButton(label, v, v_button); }

void IGSHARP_CALL IGSharp_ProgressBar(float fraction, IGSharp_Vec2 size_arg, const char* overlay)
{ ImGui::ProgressBar(fraction, ToImVec2(size_arg), overlay); }

void IGSHARP_CALL IGSharp_Bullet(void)                       { ImGui::Bullet(); }
bool IGSHARP_CALL IGSharp_TextLink(const char* label)        { return ImGui::TextLink(label); }

bool IGSHARP_CALL IGSharp_TextLinkOpenURL(const char* label, const char* url)
{ return ImGui::TextLinkOpenURL(label, url); }

// Widgets: Images

void IGSHARP_CALL IGSharp_Image(IGSharp_TextureRef texture, IGSharp_Vec2 image_size, IGSharp_Vec2 uv0, IGSharp_Vec2 uv1)
{ ImGui::Image(ToTexRef(texture), ToImVec2(image_size), ToImVec2(uv0), ToImVec2(uv1)); }

void IGSHARP_CALL IGSharp_ImageWithBg(IGSharp_TextureRef texture, IGSharp_Vec2 image_size, IGSharp_Vec2 uv0, IGSharp_Vec2 uv1, IGSharp_Vec4 bg_col, IGSharp_Vec4 tint_col)
{ ImGui::ImageWithBg(ToTexRef(texture), ToImVec2(image_size), ToImVec2(uv0), ToImVec2(uv1), ToImVec4(bg_col), ToImVec4(tint_col)); }

bool IGSHARP_CALL IGSharp_ImageButton(const char* str_id, IGSharp_TextureRef texture, IGSharp_Vec2 image_size, IGSharp_Vec2 uv0, IGSharp_Vec2 uv1, IGSharp_Vec4 bg_col, IGSharp_Vec4 tint_col)
{ return ImGui::ImageButton(str_id, ToTexRef(texture), ToImVec2(image_size), ToImVec2(uv0), ToImVec2(uv1), ToImVec4(bg_col), ToImVec4(tint_col)); }

// ImTextureData* variants: bind an atlas/backend texture (e.g. from IGSharp_FontAtlas_GetTexData)

// Widgets: Combo Box (Dropdown)

bool IGSHARP_CALL IGSharp_BeginCombo(const char* label, const char* preview_value, int32_t flags)
{ return ImGui::BeginCombo(label, preview_value, flags); }

void IGSHARP_CALL IGSharp_EndCombo(void) { ImGui::EndCombo(); }

bool IGSHARP_CALL IGSharp_Combo(const char* label, int32_t* current_item, const char* const items[], int32_t items_count, int32_t popup_max_height_in_items)
{ return ImGui::Combo(label, current_item, items, items_count, popup_max_height_in_items); }

bool IGSHARP_CALL IGSharp_ComboStr(const char* label, int32_t* current_item, const char* items_separated_by_zeros, int32_t popup_max_height_in_items)
{ return ImGui::Combo(label, current_item, items_separated_by_zeros, popup_max_height_in_items); }

bool IGSHARP_CALL IGSharp_ComboCallback(const char* label, int32_t* current_item, const char* (IGSHARP_CALL *getter)(void* user_data, int32_t idx), void* user_data, int32_t items_count, int32_t popup_max_height_in_items)
{ return ImGui::Combo(label, current_item, getter, user_data, items_count, popup_max_height_in_items); }

// Widgets: Drag Sliders

bool IGSHARP_CALL IGSharp_DragFloat(const char* label, float* v, float v_speed, float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::DragFloat(label, v, v_speed, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragFloat2(const char* label, float v[2], float v_speed, float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::DragFloat2(label, v, v_speed, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragFloat3(const char* label, float v[3], float v_speed, float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::DragFloat3(label, v, v_speed, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragFloat4(const char* label, float v[4], float v_speed, float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::DragFloat4(label, v, v_speed, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragFloatRange2(const char* label, float* v_current_min, float* v_current_max, float v_speed, float v_min, float v_max, const char* format, const char* format_max, int32_t flags)
{ return ImGui::DragFloatRange2(label, v_current_min, v_current_max, v_speed, v_min, v_max, format, format_max, flags); }

bool IGSHARP_CALL IGSharp_DragInt(const char* label, int32_t* v, float v_speed, int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::DragInt(label, v, v_speed, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragInt2(const char* label, int32_t v[2], float v_speed, int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::DragInt2(label, v, v_speed, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragInt3(const char* label, int32_t v[3], float v_speed, int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::DragInt3(label, v, v_speed, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragInt4(const char* label, int32_t v[4], float v_speed, int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::DragInt4(label, v, v_speed, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragIntRange2(const char* label, int32_t* v_current_min, int32_t* v_current_max, float v_speed, int32_t v_min, int32_t v_max, const char* format, const char* format_max, int32_t flags)
{ return ImGui::DragIntRange2(label, v_current_min, v_current_max, v_speed, v_min, v_max, format, format_max, flags); }

bool IGSHARP_CALL IGSharp_DragScalar(const char* label, int32_t data_type, void* p_data, float v_speed, const void* p_min, const void* p_max, const char* format, int32_t flags)
{ return ImGui::DragScalar(label, (ImGuiDataType)data_type, p_data, v_speed, p_min, p_max, format, flags); }

bool IGSHARP_CALL IGSharp_DragScalarN(const char* label, int32_t data_type, void* p_data, int32_t components, float v_speed, const void* p_min, const void* p_max, const char* format, int32_t flags)
{ return ImGui::DragScalarN(label, (ImGuiDataType)data_type, p_data, components, v_speed, p_min, p_max, format, flags); }

// Widgets: Regular Sliders

bool IGSHARP_CALL IGSharp_SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::SliderFloat(label, v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderFloat2(const char* label, float v[2], float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::SliderFloat2(label, v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderFloat3(const char* label, float v[3], float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::SliderFloat3(label, v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderFloat4(const char* label, float v[4], float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::SliderFloat4(label, v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderAngle(const char* label, float* v_rad, float v_degrees_min, float v_degrees_max, const char* format, int32_t flags)
{ return ImGui::SliderAngle(label, v_rad, v_degrees_min, v_degrees_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderInt(const char* label, int32_t* v, int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::SliderInt(label, v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderInt2(const char* label, int32_t v[2], int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::SliderInt2(label, v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderInt3(const char* label, int32_t v[3], int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::SliderInt3(label, v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderInt4(const char* label, int32_t v[4], int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::SliderInt4(label, v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderScalar(const char* label, int32_t data_type, void* p_data, const void* p_min, const void* p_max, const char* format, int32_t flags)
{ return ImGui::SliderScalar(label, (ImGuiDataType)data_type, p_data, p_min, p_max, format, flags); }

bool IGSHARP_CALL IGSharp_SliderScalarN(const char* label, int32_t data_type, void* p_data, int32_t components, const void* p_min, const void* p_max, const char* format, int32_t flags)
{ return ImGui::SliderScalarN(label, (ImGuiDataType)data_type, p_data, components, p_min, p_max, format, flags); }

bool IGSHARP_CALL IGSharp_VSliderFloat(const char* label, IGSharp_Vec2 size, float* v, float v_min, float v_max, const char* format, int32_t flags)
{ return ImGui::VSliderFloat(label, ToImVec2(size), v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_VSliderInt(const char* label, IGSharp_Vec2 size, int32_t* v, int32_t v_min, int32_t v_max, const char* format, int32_t flags)
{ return ImGui::VSliderInt(label, ToImVec2(size), v, v_min, v_max, format, flags); }

bool IGSHARP_CALL IGSharp_VSliderScalar(const char* label, IGSharp_Vec2 size, int32_t data_type, void* p_data, const void* p_min, const void* p_max, const char* format, int32_t flags)
{ return ImGui::VSliderScalar(label, ToImVec2(size), (ImGuiDataType)data_type, p_data, p_min, p_max, format, flags); }

// Widgets: Input with Keyboard

bool IGSHARP_CALL IGSharp_InputText(const char* label, char* buf, size_t buf_size, int32_t flags, IGSharp_InputTextCallback callback, void* user_data)
{ return ImGui::InputText(label, buf, buf_size, flags, (ImGuiInputTextCallback)callback, user_data); }

bool IGSHARP_CALL IGSharp_InputTextMultiline(const char* label, char* buf, size_t buf_size, IGSharp_Vec2 size, int32_t flags, IGSharp_InputTextCallback callback, void* user_data)
{ return ImGui::InputTextMultiline(label, buf, buf_size, ToImVec2(size), flags, (ImGuiInputTextCallback)callback, user_data); }

bool IGSHARP_CALL IGSharp_InputTextWithHint(const char* label, const char* hint, char* buf, size_t buf_size, int32_t flags, IGSharp_InputTextCallback callback, void* user_data)
{ return ImGui::InputTextWithHint(label, hint, buf, buf_size, flags, (ImGuiInputTextCallback)callback, user_data); }

bool IGSHARP_CALL IGSharp_InputFloat(const char* label, float* v, float step, float step_fast, const char* format, int32_t flags)
{ return ImGui::InputFloat(label, v, step, step_fast, format, flags); }

bool IGSHARP_CALL IGSharp_InputFloat2(const char* label, float v[2], const char* format, int32_t flags)
{ return ImGui::InputFloat2(label, v, format, flags); }

bool IGSHARP_CALL IGSharp_InputFloat3(const char* label, float v[3], const char* format, int32_t flags)
{ return ImGui::InputFloat3(label, v, format, flags); }

bool IGSHARP_CALL IGSharp_InputFloat4(const char* label, float v[4], const char* format, int32_t flags)
{ return ImGui::InputFloat4(label, v, format, flags); }

bool IGSHARP_CALL IGSharp_InputInt(const char* label, int32_t* v, int32_t step, int32_t step_fast, int32_t flags)
{ return ImGui::InputInt(label, v, step, step_fast, flags); }

bool IGSHARP_CALL IGSharp_InputInt2(const char* label, int32_t v[2], int32_t flags)
{ return ImGui::InputInt2(label, v, flags); }

bool IGSHARP_CALL IGSharp_InputInt3(const char* label, int32_t v[3], int32_t flags)
{ return ImGui::InputInt3(label, v, flags); }

bool IGSHARP_CALL IGSharp_InputInt4(const char* label, int32_t v[4], int32_t flags)
{ return ImGui::InputInt4(label, v, flags); }

bool IGSHARP_CALL IGSharp_InputDouble(const char* label, double* v, double step, double step_fast, const char* format, int32_t flags)
{ return ImGui::InputDouble(label, v, step, step_fast, format, flags); }

bool IGSHARP_CALL IGSharp_InputScalar(const char* label, int32_t data_type, void* p_data, const void* p_step, const void* p_step_fast, const char* format, int32_t flags)
{ return ImGui::InputScalar(label, (ImGuiDataType)data_type, p_data, p_step, p_step_fast, format, flags); }

bool IGSHARP_CALL IGSharp_InputScalarN(const char* label, int32_t data_type, void* p_data, int32_t components, const void* p_step, const void* p_step_fast, const char* format, int32_t flags)
{ return ImGui::InputScalarN(label, (ImGuiDataType)data_type, p_data, components, p_step, p_step_fast, format, flags); }

// Widgets: Color Editor/Picker (tip: the ColorEdit* functions have a little color square that can be left-clicked to open a picker, and right-clicked to open an option menu.)

bool IGSHARP_CALL IGSharp_ColorEdit3(const char* label, float col[3], int32_t flags)
{ return ImGui::ColorEdit3(label, col, flags); }

bool IGSHARP_CALL IGSharp_ColorEdit4(const char* label, float col[4], int32_t flags)
{ return ImGui::ColorEdit4(label, col, flags); }

bool IGSHARP_CALL IGSharp_ColorPicker3(const char* label, float col[3], int32_t flags)
{ return ImGui::ColorPicker3(label, col, flags); }

bool IGSHARP_CALL IGSharp_ColorPicker4(const char* label, float col[4], int32_t flags, const float* ref_col)
{ return ImGui::ColorPicker4(label, col, flags, ref_col); }

bool IGSHARP_CALL IGSharp_ColorButton(const char* desc_id, IGSharp_Vec4 col, int32_t flags, IGSharp_Vec2 size)
{ return ImGui::ColorButton(desc_id, ToImVec4(col), flags, ToImVec2(size)); }

// Widgets: Trees

bool IGSHARP_CALL IGSharp_TreeNode(const char* label)       { return ImGui::TreeNode(label); }

bool IGSHARP_CALL IGSharp_TreeNodeStr(const char* str_id, const char* text)
{ return ImGui::TreeNode(str_id, "%s", text); }

bool IGSHARP_CALL IGSharp_TreeNodePtr(const void* ptr_id, const char* text)
{ return ImGui::TreeNode(ptr_id, "%s", text); }

bool IGSHARP_CALL IGSharp_TreeNodeEx(const char* label, int32_t flags) { return ImGui::TreeNodeEx(label, flags); }

bool IGSHARP_CALL IGSharp_TreeNodeExStr(const char* str_id, int32_t flags, const char* text)
{ return ImGui::TreeNodeEx(str_id, flags, "%s", text); }

bool IGSHARP_CALL IGSharp_TreeNodeExPtr(const void* ptr_id, int32_t flags, const char* text)
{ return ImGui::TreeNodeEx(ptr_id, flags, "%s", text); }

void IGSHARP_CALL IGSharp_TreePushStr(const char* str_id)   { ImGui::TreePush(str_id); }
void IGSHARP_CALL IGSharp_TreePushPtr(const void* ptr_id)   { ImGui::TreePush(ptr_id); }
void IGSHARP_CALL IGSharp_TreePop(void)                     { ImGui::TreePop(); }
float IGSHARP_CALL IGSharp_GetTreeNodeToLabelSpacing(void)   { return ImGui::GetTreeNodeToLabelSpacing(); }

bool IGSHARP_CALL IGSharp_CollapsingHeader(const char* label, int32_t flags)
{ return ImGui::CollapsingHeader(label, flags); }

bool IGSHARP_CALL IGSharp_CollapsingHeaderClosable(const char* label, bool* p_visible, int32_t flags)
{ return ImGui::CollapsingHeader(label, p_visible, flags); }

void IGSHARP_CALL IGSharp_SetNextItemOpen(bool is_open, int32_t cond)
{ ImGui::SetNextItemOpen(is_open, cond); }

void IGSHARP_CALL IGSharp_SetNextItemStorageID(uint32_t storage_id)
{ ImGui::SetNextItemStorageID((ImGuiID)storage_id); }

bool IGSHARP_CALL IGSharp_TreeNodeGetOpen(uint32_t storage_id)
{ return ImGui::TreeNodeGetOpen((ImGuiID)storage_id); }

// Widgets: Selectables

bool IGSHARP_CALL IGSharp_Selectable(const char* label, bool selected, int32_t flags, IGSharp_Vec2 size)
{ return ImGui::Selectable(label, selected, flags, ToImVec2(size)); }

bool IGSHARP_CALL IGSharp_SelectablePtr(const char* label, bool* p_selected, int32_t flags, IGSharp_Vec2 size)
{ return ImGui::Selectable(label, p_selected, flags, ToImVec2(size)); }

// Multi-selection system for Selectable(), Checkbox(), TreeNode() functions [BETA]

IGSharp_MultiSelectIO* IGSHARP_CALL IGSharp_BeginMultiSelect(int32_t flags, int32_t selection_size, int32_t items_count)
{ return ImGui::BeginMultiSelect(flags, selection_size, items_count); }

IGSharp_MultiSelectIO* IGSHARP_CALL IGSharp_EndMultiSelect(void)                           { return ImGui::EndMultiSelect(); }
void IGSHARP_CALL IGSharp_SetNextItemSelectionUserData(int64_t v)      { ImGui::SetNextItemSelectionUserData((ImGuiSelectionUserData)v); }
bool IGSHARP_CALL IGSharp_IsItemToggledSelection(void)                   { return ImGui::IsItemToggledSelection(); }

// Widgets: List Boxes

bool IGSHARP_CALL IGSharp_BeginListBox(const char* label, IGSharp_Vec2 size)
{ return ImGui::BeginListBox(label, ToImVec2(size)); }

void IGSHARP_CALL IGSharp_EndListBox(void) { ImGui::EndListBox(); }

bool IGSHARP_CALL IGSharp_ListBox(const char* label, int32_t* current_item, const char* const items[], int32_t items_count, int32_t height_in_items)
{ return ImGui::ListBox(label, current_item, items, items_count, height_in_items); }

bool IGSHARP_CALL IGSharp_ListBoxCallback(const char* label, int32_t* current_item, const char* (IGSHARP_CALL *getter)(void* user_data, int32_t idx), void* user_data, int32_t items_count, int32_t height_in_items)
{ return ImGui::ListBox(label, current_item, getter, user_data, items_count, height_in_items); }

// Widgets: Data Plotting

void IGSHARP_CALL IGSharp_PlotLines(const char* label, const float* values, int32_t values_count, int32_t values_offset, const char* overlay_text, float scale_min, float scale_max, IGSharp_Vec2 graph_size, int32_t stride)
{ ImGui::PlotLines(label, values, values_count, values_offset, overlay_text, scale_min, scale_max, ToImVec2(graph_size), stride); }

void IGSHARP_CALL IGSharp_PlotLinesCallback(const char* label, float (IGSHARP_CALL *values_getter)(void* data, int32_t idx), void* data, int32_t values_count, int32_t values_offset, const char* overlay_text, float scale_min, float scale_max, IGSharp_Vec2 graph_size)
{ ImGui::PlotLines(label, values_getter, data, values_count, values_offset, overlay_text, scale_min, scale_max, ToImVec2(graph_size)); }

void IGSHARP_CALL IGSharp_PlotHistogram(const char* label, const float* values, int32_t values_count, int32_t values_offset, const char* overlay_text, float scale_min, float scale_max, IGSharp_Vec2 graph_size, int32_t stride)
{ ImGui::PlotHistogram(label, values, values_count, values_offset, overlay_text, scale_min, scale_max, ToImVec2(graph_size), stride); }

void IGSHARP_CALL IGSharp_PlotHistogramCallback(const char* label, float (IGSHARP_CALL *values_getter)(void* data, int32_t idx), void* data, int32_t values_count, int32_t values_offset, const char* overlay_text, float scale_min, float scale_max, IGSharp_Vec2 graph_size)
{ ImGui::PlotHistogram(label, values_getter, data, values_count, values_offset, overlay_text, scale_min, scale_max, ToImVec2(graph_size)); }

// Widgets: Value() Helpers. Output single value in "name: value" format

void IGSHARP_CALL IGSharp_ValueBool(const char* prefix, bool b)          { ImGui::Value(prefix, b); }
void IGSHARP_CALL IGSharp_ValueInt(const char* prefix, int32_t v)            { ImGui::Value(prefix, v); }
void IGSHARP_CALL IGSharp_ValueUInt(const char* prefix, uint32_t v)  { ImGui::Value(prefix, v); }

void IGSHARP_CALL IGSharp_ValueFloat(const char* prefix, float v, const char* float_format)
{ ImGui::Value(prefix, v, float_format); }

// Widgets: Menus

bool IGSHARP_CALL IGSharp_BeginMenuBar(void)                 { return ImGui::BeginMenuBar(); }
void IGSHARP_CALL IGSharp_EndMenuBar(void)                   { ImGui::EndMenuBar(); }
bool IGSHARP_CALL IGSharp_BeginMainMenuBar(void)             { return ImGui::BeginMainMenuBar(); }
void IGSHARP_CALL IGSharp_EndMainMenuBar(void)               { ImGui::EndMainMenuBar(); }
bool IGSHARP_CALL IGSharp_BeginMenu(const char* label, bool enabled) { return ImGui::BeginMenu(label, enabled); }
void IGSHARP_CALL IGSharp_EndMenu(void)                      { ImGui::EndMenu(); }

bool IGSHARP_CALL IGSharp_MenuItem(const char* label, const char* shortcut, bool selected, bool enabled)
{ return ImGui::MenuItem(label, shortcut, selected, enabled); }

bool IGSHARP_CALL IGSharp_MenuItemPtr(const char* label, const char* shortcut, bool* p_selected, bool enabled)
{ return ImGui::MenuItem(label, shortcut, p_selected, enabled); }

// Tooltips

bool IGSHARP_CALL IGSharp_BeginTooltip(void)                 { return ImGui::BeginTooltip(); }
void IGSHARP_CALL IGSharp_EndTooltip(void)                   { ImGui::EndTooltip(); }
void IGSHARP_CALL IGSharp_SetTooltip(const char* text)       { ImGui::SetTooltip("%s", text); }

// Tooltips: helpers for showing a tooltip when hovering an item

bool IGSHARP_CALL IGSharp_BeginItemTooltip(void)             { return ImGui::BeginItemTooltip(); }
void IGSHARP_CALL IGSharp_SetItemTooltip(const char* text)   { ImGui::SetItemTooltip("%s", text); }

// Popups, Modals

bool IGSHARP_CALL IGSharp_BeginPopup(const char* str_id, int32_t flags)
{ return ImGui::BeginPopup(str_id, flags); }

bool IGSHARP_CALL IGSharp_BeginPopupModal(const char* name, bool* p_open, int32_t flags)
{ return ImGui::BeginPopupModal(name, p_open, flags); }

void IGSHARP_CALL IGSharp_EndPopup(void)                     { ImGui::EndPopup(); }

// Popups: open/close functions

bool IGSHARP_CALL IGSharp_OpenPopup(const char* str_id, int32_t popup_flags)
{ return ImGui::OpenPopup(str_id, popup_flags); }

bool IGSHARP_CALL IGSharp_OpenPopupID(uint32_t id, int32_t popup_flags)
{ return ImGui::OpenPopup((ImGuiID)id, popup_flags); }

bool IGSHARP_CALL IGSharp_OpenPopupOnItemClick(const char* str_id, int32_t popup_flags)
{ return ImGui::OpenPopupOnItemClick(str_id, popup_flags); }

void IGSHARP_CALL IGSharp_CloseCurrentPopup(void)            { ImGui::CloseCurrentPopup(); }

// Popups: Open+Begin popup combined functions helpers to create context menus.

bool IGSHARP_CALL IGSharp_BeginPopupContextItem(const char* str_id, int32_t popup_flags)
{ return ImGui::BeginPopupContextItem(str_id, popup_flags); }

bool IGSHARP_CALL IGSharp_BeginPopupContextWindow(const char* str_id, int32_t popup_flags)
{ return ImGui::BeginPopupContextWindow(str_id, popup_flags); }

bool IGSHARP_CALL IGSharp_BeginPopupContextVoid(const char* str_id, int32_t popup_flags)
{ return ImGui::BeginPopupContextVoid(str_id, popup_flags); }

// Popups: query functions

bool IGSHARP_CALL IGSharp_IsPopupOpen(const char* str_id, int32_t flags)
{ return ImGui::IsPopupOpen(str_id, flags); }

// Tables

bool IGSHARP_CALL IGSharp_BeginTable(const char* str_id, int32_t columns, int32_t flags, IGSharp_Vec2 outer_size, float inner_width)
{ return ImGui::BeginTable(str_id, columns, flags, ToImVec2(outer_size), inner_width); }

void IGSHARP_CALL IGSharp_EndTable(void)                     { ImGui::EndTable(); }
void IGSHARP_CALL IGSharp_TableNextRow(int32_t row_flags, float min_row_height) { ImGui::TableNextRow(row_flags, min_row_height); }
bool IGSHARP_CALL IGSharp_TableNextColumn(void)              { return ImGui::TableNextColumn(); }
bool IGSHARP_CALL IGSharp_TableSetColumnIndex(int32_t column_n)  { return ImGui::TableSetColumnIndex(column_n); }

// Tables: Headers & Columns declaration

void IGSHARP_CALL IGSharp_TableSetupColumn(const char* label, int32_t flags, float init_width_or_weight, uint32_t user_id)
{ ImGui::TableSetupColumn(label, flags, init_width_or_weight, user_id); }

void IGSHARP_CALL IGSharp_TableSetupScrollFreeze(int32_t cols, int32_t rows) { ImGui::TableSetupScrollFreeze(cols, rows); }
void IGSHARP_CALL IGSharp_TableHeader(const char* label)     { ImGui::TableHeader(label); }
void IGSHARP_CALL IGSharp_TableHeadersRow(void)              { ImGui::TableHeadersRow(); }
void IGSHARP_CALL IGSharp_TableAngledHeadersRow(void)                       { ImGui::TableAngledHeadersRow(); }

// Tables: Sorting & Miscellaneous functions

IGSharp_TableSortSpecs* IGSHARP_CALL IGSharp_TableGetSortSpecs(void)                        { return ImGui::TableGetSortSpecs(); }
int32_t IGSHARP_CALL IGSharp_TableGetColumnCount(void)                   { return ImGui::TableGetColumnCount(); }
int32_t IGSHARP_CALL IGSharp_TableGetColumnIndex(void)                   { return ImGui::TableGetColumnIndex(); }
int32_t IGSHARP_CALL IGSharp_TableGetRowIndex(void)                      { return ImGui::TableGetRowIndex(); }
const char* IGSHARP_CALL IGSharp_TableGetColumnName(int32_t column_n)            { return ImGui::TableGetColumnName(column_n); }
int32_t IGSHARP_CALL IGSharp_TableGetColumnFlags(int32_t column_n)           { return (int32_t)ImGui::TableGetColumnFlags(column_n); }
void IGSHARP_CALL IGSharp_TableSetColumnEnabled(int32_t column_n, bool v) { ImGui::TableSetColumnEnabled(column_n, v); }
int32_t IGSHARP_CALL IGSharp_TableGetHoveredColumn(void)                 { return ImGui::TableGetHoveredColumn(); }

void IGSHARP_CALL IGSharp_TableSetBgColor(int32_t target, uint32_t color, int32_t column_n)
{ ImGui::TableSetBgColor((ImGuiTableBgTarget)target, (ImU32)color, column_n); }

// Legacy Columns API (prefer using Tables!)

void IGSHARP_CALL IGSharp_Columns(int32_t count, const char* id, bool borders)  { ImGui::Columns(count, id, borders); }
void IGSHARP_CALL IGSharp_NextColumn(void)                                  { ImGui::NextColumn(); }
int32_t IGSHARP_CALL IGSharp_GetColumnIndex(void)                              { return ImGui::GetColumnIndex(); }
float IGSHARP_CALL IGSharp_GetColumnWidth(int32_t column_index)                  { return ImGui::GetColumnWidth(column_index); }
void IGSHARP_CALL IGSharp_SetColumnWidth(int32_t column_index, float width)     { ImGui::SetColumnWidth(column_index, width); }
float IGSHARP_CALL IGSharp_GetColumnOffset(int32_t column_index)                 { return ImGui::GetColumnOffset(column_index); }
void IGSHARP_CALL IGSharp_SetColumnOffset(int32_t column_index, float offset_x) { ImGui::SetColumnOffset(column_index, offset_x); }
int32_t IGSHARP_CALL IGSharp_GetColumnsCount(void)                             { return ImGui::GetColumnsCount(); }

// Tab Bars, Tabs

bool IGSHARP_CALL IGSharp_BeginTabBar(const char* str_id, int32_t flags) { return ImGui::BeginTabBar(str_id, flags); }
void IGSHARP_CALL IGSharp_EndTabBar(void)                    { ImGui::EndTabBar(); }
bool IGSHARP_CALL IGSharp_BeginTabItem(const char* label, bool* p_open, int32_t flags) { return ImGui::BeginTabItem(label, p_open, flags); }
void IGSHARP_CALL IGSharp_EndTabItem(void)                   { ImGui::EndTabItem(); }
bool IGSHARP_CALL IGSharp_TabItemButton(const char* label, int32_t flags) { return ImGui::TabItemButton(label, flags); }
void IGSHARP_CALL IGSharp_SetTabItemClosed(const char* label){ ImGui::SetTabItemClosed(label); }

// Logging/Capture

void IGSHARP_CALL IGSharp_LogToTTY(int32_t auto_open_depth)              { ImGui::LogToTTY(auto_open_depth); }

void IGSHARP_CALL IGSharp_LogToFile(int32_t auto_open_depth, const char* filename)
{ ImGui::LogToFile(auto_open_depth, filename); }

void IGSHARP_CALL IGSharp_LogToClipboard(int32_t auto_open_depth)        { ImGui::LogToClipboard(auto_open_depth); }
void IGSHARP_CALL IGSharp_LogFinish(void)                            { ImGui::LogFinish(); }
void IGSHARP_CALL IGSharp_LogButtons(void)                           { ImGui::LogButtons(); }
void IGSHARP_CALL IGSharp_LogText(const char* text)                  { ImGui::LogText("%s", text); }

// Drag and Drop

bool IGSHARP_CALL IGSharp_BeginDragDropSource(int32_t flags)                 { return ImGui::BeginDragDropSource(flags); }

bool IGSHARP_CALL IGSharp_SetDragDropPayload(const char* type, const void* data, size_t sz, int32_t cond)
{ return ImGui::SetDragDropPayload(type, data, sz, cond); }

void IGSHARP_CALL IGSharp_EndDragDropSource(void)                        { ImGui::EndDragDropSource(); }
bool IGSHARP_CALL IGSharp_BeginDragDropTarget(void)                      { return ImGui::BeginDragDropTarget(); }

IGSharp_Payload* IGSHARP_CALL IGSharp_AcceptDragDropPayload(const char* type, int32_t flags)
{ return (ImGuiPayload*)ImGui::AcceptDragDropPayload(type, flags); }

void IGSHARP_CALL IGSharp_EndDragDropTarget(void)                        { ImGui::EndDragDropTarget(); }
IGSharp_Payload* IGSHARP_CALL IGSharp_GetDragDropPayload(void)                       { return (ImGuiPayload*)ImGui::GetDragDropPayload(); }

// Disabling [BETA API]

void IGSHARP_CALL IGSharp_BeginDisabled(bool disabled)       { ImGui::BeginDisabled(disabled); }
void IGSHARP_CALL IGSharp_EndDisabled(void)                  { ImGui::EndDisabled(); }

// Clipping

void IGSHARP_CALL IGSharp_PushClipRect(IGSharp_Vec2 clip_rect_min, IGSharp_Vec2 clip_rect_max, bool intersect_with_current_clip_rect)
{ ImGui::PushClipRect(ToImVec2(clip_rect_min), ToImVec2(clip_rect_max), intersect_with_current_clip_rect); }

void IGSHARP_CALL IGSharp_PopClipRect(void)
{ ImGui::PopClipRect(); }

// Focus, Activation

void IGSHARP_CALL IGSharp_SetItemDefaultFocus(void)          { ImGui::SetItemDefaultFocus(); }
void IGSHARP_CALL IGSharp_SetKeyboardFocusHere(int32_t offset)                   { ImGui::SetKeyboardFocusHere(offset); }

// Keyboard/Gamepad Navigation

void IGSHARP_CALL IGSharp_SetNavCursorVisible(bool visible)
{ ImGui::SetNavCursorVisible(visible); }

// Overlapping mode

void IGSHARP_CALL IGSharp_SetNextItemAllowOverlap(void)                      { ImGui::SetNextItemAllowOverlap(); }

// Item/Widgets Utilities and Query Functions

bool IGSHARP_CALL IGSharp_IsItemHovered(int32_t flags)           { return ImGui::IsItemHovered(flags); }
bool IGSHARP_CALL IGSharp_IsItemActive(void)                 { return ImGui::IsItemActive(); }
bool IGSHARP_CALL IGSharp_IsItemFocused(void)                { return ImGui::IsItemFocused(); }
bool IGSHARP_CALL IGSharp_IsItemClicked(int32_t mouse_button)    { return ImGui::IsItemClicked(mouse_button); }
bool IGSHARP_CALL IGSharp_IsItemVisible(void)                { return ImGui::IsItemVisible(); }
bool IGSHARP_CALL IGSharp_IsItemEdited(void)                 { return ImGui::IsItemEdited(); }
bool IGSHARP_CALL IGSharp_IsItemActivated(void)              { return ImGui::IsItemActivated(); }
bool IGSHARP_CALL IGSharp_IsItemDeactivated(void)            { return ImGui::IsItemDeactivated(); }
bool IGSHARP_CALL IGSharp_IsItemDeactivatedAfterEdit(void)   { return ImGui::IsItemDeactivatedAfterEdit(); }
bool IGSHARP_CALL IGSharp_IsItemToggledOpen(void)            { return ImGui::IsItemToggledOpen(); }
bool IGSHARP_CALL IGSharp_IsAnyItemHovered(void)                     { return ImGui::IsAnyItemHovered(); }
bool IGSHARP_CALL IGSharp_IsAnyItemActive(void)                      { return ImGui::IsAnyItemActive(); }
bool IGSHARP_CALL IGSharp_IsAnyItemFocused(void)                     { return ImGui::IsAnyItemFocused(); }
uint32_t IGSHARP_CALL IGSharp_GetItemID(void)                            { return ImGui::GetItemID(); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetItemRectMin(void)       { return FromImVec2(ImGui::GetItemRectMin()); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetItemRectMax(void)       { return FromImVec2(ImGui::GetItemRectMax()); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetItemRectSize(void)      { return FromImVec2(ImGui::GetItemRectSize()); }

int32_t IGSHARP_CALL IGSharp_GetItemFlags(void)
{ return (int32_t)ImGui::GetItemFlags(); }

int32_t IGSHARP_CALL IGSharp_GetItemClickedCountWithSingleClickDelay(int32_t mouse_button, float delay)
{ return ImGui::GetItemClickedCountWithSingleClickDelay(mouse_button, delay); }

// Viewports

IGSharp_Viewport* IGSHARP_CALL IGSharp_GetMainViewport(void)                      { return ImGui::GetMainViewport(); }

// Background/Foreground Draw Lists

IGSharp_DrawList* IGSHARP_CALL IGSharp_GetBackgroundDrawList(void)                { return ImGui::GetBackgroundDrawList(); }
IGSharp_DrawList* IGSHARP_CALL IGSharp_GetForegroundDrawList(void)                { return ImGui::GetForegroundDrawList(); }

// Miscellaneous Utilities

bool IGSHARP_CALL IGSharp_IsRectVisible(IGSharp_Vec2 size)                                { return ImGui::IsRectVisible(ToImVec2(size)); }
bool IGSHARP_CALL IGSharp_IsRectVisibleRange(IGSharp_Vec2 rect_min, IGSharp_Vec2 rect_max){ return ImGui::IsRectVisible(ToImVec2(rect_min), ToImVec2(rect_max)); }
double IGSHARP_CALL IGSharp_GetTime(void)                                                 { return ImGui::GetTime(); }
int32_t IGSHARP_CALL IGSharp_GetFrameCount(void)                                              { return ImGui::GetFrameCount(); }
IGSharp_DrawListSharedData* IGSHARP_CALL IGSharp_GetDrawListSharedData(void)                                    { return ImGui::GetDrawListSharedData(); }
const char* IGSHARP_CALL IGSharp_GetStyleColorName(int32_t idx)                              { return ImGui::GetStyleColorName((ImGuiCol)idx); }
void IGSHARP_CALL IGSharp_SetStateStorage(IGSharp_Storage* storage)                                  { ImGui::SetStateStorage((ImGuiStorage*)storage); }
IGSharp_Storage* IGSHARP_CALL IGSharp_GetStateStorage(void)                                          { return ImGui::GetStateStorage(); }

// Text Utilities

IGSharp_Vec2 IGSHARP_CALL IGSharp_CalcTextSize(const char* text, size_t text_length, bool hide_text_after_double_hash, float wrap_width)
{
    text = TextBegin(text, text_length); return FromImVec2(ImGui::CalcTextSize(text, TextEnd(text, text_length), hide_text_after_double_hash, wrap_width)); }

// Color Utilities

IGSharp_Vec4 IGSHARP_CALL IGSharp_ColorConvertU32ToFloat4(uint32_t in)
{
    ImVec4 v = ImGui::ColorConvertU32ToFloat4((ImU32)in);
    return { v.x, v.y, v.z, v.w };
}

uint32_t IGSHARP_CALL IGSharp_ColorConvertFloat4ToU32(IGSharp_Vec4 in)
{ return ImGui::ColorConvertFloat4ToU32(ToImVec4(in)); }

void IGSHARP_CALL IGSharp_ColorConvertRGBtoHSV(float r, float g, float b, float* out_h, float* out_s, float* out_v)
{ ImGui::ColorConvertRGBtoHSV(r, g, b, *out_h, *out_s, *out_v); }

void IGSHARP_CALL IGSharp_ColorConvertHSVtoRGB(float h, float s, float v, float* out_r, float* out_g, float* out_b)
{ ImGui::ColorConvertHSVtoRGB(h, s, v, *out_r, *out_g, *out_b); }

// Inputs Utilities: Raw Keyboard/Mouse/Gamepad Access

bool IGSHARP_CALL IGSharp_IsKeyDown(int32_t key)                          { return ImGui::IsKeyDown((ImGuiKey)key); }
bool IGSHARP_CALL IGSharp_IsKeyPressed(int32_t key, bool repeat)          { return ImGui::IsKeyPressed((ImGuiKey)key, repeat); }
bool IGSHARP_CALL IGSharp_IsKeyReleased(int32_t key)                      { return ImGui::IsKeyReleased((ImGuiKey)key); }
bool IGSHARP_CALL IGSharp_IsKeyChordPressed(int32_t key_chord)            { return ImGui::IsKeyChordPressed((ImGuiKeyChord)key_chord); }
int32_t IGSHARP_CALL IGSharp_GetKeyPressedAmount(int32_t key, float repeat_delay, float rate)  { return ImGui::GetKeyPressedAmount((ImGuiKey)key, repeat_delay, rate); }
const char* IGSHARP_CALL IGSharp_GetKeyName(int32_t key)                  { return ImGui::GetKeyName((ImGuiKey)key); }
void IGSHARP_CALL IGSharp_SetNextFrameWantCaptureKeyboard(bool want_capture_keyboard) { ImGui::SetNextFrameWantCaptureKeyboard(want_capture_keyboard); }

// Inputs Utilities: Shortcut Testing & Routing

bool IGSHARP_CALL IGSharp_Shortcut(int32_t key_chord, int32_t flags)          { return ImGui::Shortcut((ImGuiKeyChord)key_chord, (ImGuiInputFlags)flags); }
void IGSHARP_CALL IGSharp_SetNextItemShortcut(int32_t key_chord, int32_t flags) { ImGui::SetNextItemShortcut((ImGuiKeyChord)key_chord, (ImGuiInputFlags)flags); }

// Inputs Utilities: Key/Input Ownership

bool IGSHARP_CALL IGSharp_SetItemKeyOwner(int32_t key)                    { return ImGui::SetItemKeyOwner((ImGuiKey)key); }

// Inputs Utilities: Mouse

bool IGSHARP_CALL IGSharp_IsMouseDown(int32_t button)                     { return ImGui::IsMouseDown(button); }
bool IGSHARP_CALL IGSharp_IsMouseClicked(int32_t button, bool repeat)     { return ImGui::IsMouseClicked(button, repeat); }
bool IGSHARP_CALL IGSharp_IsMouseReleased(int32_t button)                 { return ImGui::IsMouseReleased(button); }
bool IGSHARP_CALL IGSharp_IsMouseDoubleClicked(int32_t button)            { return ImGui::IsMouseDoubleClicked(button); }

bool IGSHARP_CALL IGSharp_IsMouseReleasedWithDelay(int32_t button, float delay)
{ return ImGui::IsMouseReleasedWithDelay(button, delay); }

int32_t IGSHARP_CALL IGSharp_GetMouseClickedCount(int32_t button)             { return ImGui::GetMouseClickedCount(button); }

bool IGSHARP_CALL IGSharp_IsMouseHoveringRect(IGSharp_Vec2 r_min, IGSharp_Vec2 r_max, bool clip)
{ return ImGui::IsMouseHoveringRect(ToImVec2(r_min), ToImVec2(r_max), clip); }

bool IGSHARP_CALL IGSharp_IsMousePosValid(const IGSharp_Vec2* mouse_pos)
{
    if (mouse_pos == nullptr) return ImGui::IsMousePosValid();
    ImVec2 tmp = ToImVec2(*mouse_pos);
    return ImGui::IsMousePosValid(&tmp);
}

bool IGSHARP_CALL IGSharp_IsAnyMouseDown(void)                        { return ImGui::IsAnyMouseDown(); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_GetMousePos(void)                   { return FromImVec2(ImGui::GetMousePos()); }

IGSharp_Vec2 IGSHARP_CALL IGSharp_GetMousePosOnOpeningCurrentPopup(void)
{ return FromImVec2(ImGui::GetMousePosOnOpeningCurrentPopup()); }

bool IGSHARP_CALL IGSharp_IsMouseDragging(int32_t button, float lock_threshold)
{ return ImGui::IsMouseDragging(button, lock_threshold); }

IGSharp_Vec2 IGSHARP_CALL IGSharp_GetMouseDragDelta(int32_t button, float lock_threshold)
{ return FromImVec2(ImGui::GetMouseDragDelta(button, lock_threshold)); }

void IGSHARP_CALL IGSharp_ResetMouseDragDelta(int32_t button)             { ImGui::ResetMouseDragDelta(button); }
int32_t IGSHARP_CALL IGSharp_GetMouseCursor(void)                               { return (int32_t)ImGui::GetMouseCursor(); }
void IGSHARP_CALL IGSharp_SetMouseCursor(int32_t cursor_type)                    { ImGui::SetMouseCursor((ImGuiMouseCursor)cursor_type); }

void IGSHARP_CALL IGSharp_SetNextFrameWantCaptureMouse(bool want_capture_mouse)
{ ImGui::SetNextFrameWantCaptureMouse(want_capture_mouse); }

// Clipboard Utilities

const char* IGSHARP_CALL IGSharp_GetClipboardText(void)              { return ImGui::GetClipboardText(); }
void IGSHARP_CALL IGSharp_SetClipboardText(const char* text)  { ImGui::SetClipboardText(text); }

// Settings/.Ini Utilities

void IGSHARP_CALL IGSharp_LoadIniSettingsFromDisk(const char* ini_filename)               { ImGui::LoadIniSettingsFromDisk(ini_filename); }
void IGSHARP_CALL IGSharp_LoadIniSettingsFromMemory(const char* ini_data, size_t ini_data_length)
{
    ini_data = TextBegin(ini_data, ini_data_length);
    if (ini_data_length == 0)
    {
        ImGui::LoadIniSettingsFromMemory("", 0);
        return;
    }
    ImGui::LoadIniSettingsFromMemory(ini_data, ini_data_length);
}
void IGSHARP_CALL IGSharp_SaveIniSettingsToDisk(const char* ini_filename)                 { ImGui::SaveIniSettingsToDisk(ini_filename); }
const char* IGSHARP_CALL IGSharp_SaveIniSettingsToMemory(size_t* out_ini_size)                   { return ImGui::SaveIniSettingsToMemory(out_ini_size); }

// Debug Utilities

void IGSHARP_CALL IGSharp_DebugTextEncoding(const char* text)    { ImGui::DebugTextEncoding(text); }
void IGSHARP_CALL IGSharp_DebugFlashStyleColor(int32_t idx)          { ImGui::DebugFlashStyleColor((ImGuiCol)idx); }
void IGSHARP_CALL IGSharp_DebugStartItemPicker(void)             { ImGui::DebugStartItemPicker(); }

bool IGSHARP_CALL IGSharp_DebugCheckVersionAndDataLayout(const char* version_str, size_t sz_io, size_t sz_style, size_t sz_vec2, size_t sz_vec4, size_t sz_drawvert, size_t sz_drawidx)
{
    return ImGui::DebugCheckVersionAndDataLayout(version_str, sz_io, sz_style, sz_vec2, sz_vec4, sz_drawvert, sz_drawidx);
}

void IGSHARP_CALL IGSharp_DebugLog(const char* text)             { ImGui::DebugLog("%s", text); }

// Memory Allocators (see IGSharp_MemAllocFunc/IGSharp_MemFreeFunc typedefs in the forward declarations section)

void IGSHARP_CALL IGSharp_SetAllocatorFunctions(IGSharp_MemAllocFunc alloc_func, IGSharp_MemFreeFunc free_func, void* user_data)
{
    ImGui::SetAllocatorFunctions((ImGuiMemAllocFunc)alloc_func, (ImGuiMemFreeFunc)free_func, user_data);
}

void IGSHARP_CALL IGSharp_GetAllocatorFunctions(IGSharp_MemAllocFunc* p_alloc_func, IGSharp_MemFreeFunc* p_free_func, void** p_user_data)
{
    ImGui::GetAllocatorFunctions((ImGuiMemAllocFunc*)p_alloc_func, (ImGuiMemFreeFunc*)p_free_func, p_user_data);
}

void* IGSHARP_CALL IGSharp_MemAlloc(size_t size)                { return ImGui::MemAlloc(size); }
void IGSHARP_CALL IGSharp_MemFree(void* ptr)                   { ImGui::MemFree(ptr); }

//-----------------------------------------------------------------------------
// [SECTION] Tables API flags and structures (ImGuiTableFlags, ImGuiTableColumnFlags, ImGuiTableRowFlags, ImGuiTableBgTarget, ImGuiTableSortSpecs, ImGuiTableColumnSortSpecs)
//-----------------------------------------------------------------------------

// ImGuiTableSortSpecs (opaque; obtain via IGSharp_TableGetSortSpecs())

int32_t IGSHARP_CALL IGSharp_TableSortSpecs_GetSpecsCount(IGSharp_TableSortSpecs* s)          { return TSS(s)->SpecsCount; }

IGSharp_TableColumnSortSpecs* IGSHARP_CALL IGSharp_TableSortSpecs_GetSpec(IGSharp_TableSortSpecs* s, int32_t i)
{
    if (!s || i < 0 || i >= TSS(s)->SpecsCount) return nullptr;
    return (ImGuiTableColumnSortSpecs*)&TSS(s)->Specs[i];
}

bool IGSHARP_CALL IGSharp_TableSortSpecs_GetSpecsDirty(IGSharp_TableSortSpecs* s)          { return TSS(s)->SpecsDirty; }
void IGSHARP_CALL IGSharp_TableSortSpecs_SetSpecsDirty(IGSharp_TableSortSpecs* s, bool v)  { TSS(s)->SpecsDirty = v; }

// ImGuiTableColumnSortSpecs (opaque; obtain via IGSharp_TableSortSpecs_GetSpec())

uint32_t IGSHARP_CALL IGSharp_TableColumnSortSpecs_GetColumnUserID(IGSharp_TableColumnSortSpecs* c)   { return (uint32_t)TCS(c)->ColumnUserID; }
int32_t IGSHARP_CALL IGSharp_TableColumnSortSpecs_GetColumnIndex(IGSharp_TableColumnSortSpecs* c)    { return (int32_t)TCS(c)->ColumnIndex; }
int32_t IGSHARP_CALL IGSharp_TableColumnSortSpecs_GetSortOrder(IGSharp_TableColumnSortSpecs* c)      { return (int32_t)TCS(c)->SortOrder; }
int32_t IGSHARP_CALL IGSharp_TableColumnSortSpecs_GetSortDirection(IGSharp_TableColumnSortSpecs* c)  { return (int32_t)TCS(c)->SortDirection; }

//-----------------------------------------------------------------------------
// [SECTION] ImGuiStyle
//-----------------------------------------------------------------------------

void IGSHARP_CALL IGSharp_Style_ScaleAllSizes(IGSharp_Style* style, float scale)
    { reinterpret_cast<ImGuiStyle*>(style)->ScaleAllSizes(scale); }

//-----------------------------------------------------------------------------
// [SECTION] ImGuiIO
//-----------------------------------------------------------------------------

// Wrap ImGuiIO's C++ member functions; pass the IGSharp_IO* you got from IGSharp_GetIO().

void IGSHARP_CALL IGSharp_IO_AddKeyEvent(IGSharp_IO* io, int32_t key, bool down)                 { AsIO(io)->AddKeyEvent((ImGuiKey)key, down); }
void IGSHARP_CALL IGSharp_IO_AddKeyAnalogEvent(IGSharp_IO* io, int32_t key, bool down, float v)  { AsIO(io)->AddKeyAnalogEvent((ImGuiKey)key, down, v); }
void IGSHARP_CALL IGSharp_IO_AddMousePosEvent(IGSharp_IO* io, float x, float y)              { AsIO(io)->AddMousePosEvent(x, y); }
void IGSHARP_CALL IGSharp_IO_AddMouseButtonEvent(IGSharp_IO* io, int32_t button, bool down)      { AsIO(io)->AddMouseButtonEvent(button, down); }
void IGSHARP_CALL IGSharp_IO_AddMouseWheelEvent(IGSharp_IO* io, float wx, float wy)          { AsIO(io)->AddMouseWheelEvent(wx, wy); }
void IGSHARP_CALL IGSharp_IO_AddMouseSourceEvent(IGSharp_IO* io, int32_t source)                 { AsIO(io)->AddMouseSourceEvent((ImGuiMouseSource)source); }
void IGSHARP_CALL IGSharp_IO_AddFocusEvent(IGSharp_IO* io, bool focused)                     { AsIO(io)->AddFocusEvent(focused); }
void IGSHARP_CALL IGSharp_IO_AddInputCharacter(IGSharp_IO* io, uint32_t c)               { AsIO(io)->AddInputCharacter(c); }
void IGSHARP_CALL IGSharp_IO_AddInputCharacterUTF16(IGSharp_IO* io, uint16_t c)        { AsIO(io)->AddInputCharacterUTF16((ImWchar16)c); }
void IGSHARP_CALL IGSharp_IO_AddInputCharactersUTF8(IGSharp_IO* io, const char* str)         { AsIO(io)->AddInputCharactersUTF8(str); }
void IGSHARP_CALL IGSharp_IO_SetKeyEventNativeData(IGSharp_IO* io, int32_t key, int32_t native_keycode, int32_t native_scancode, int32_t native_legacy_index) { AsIO(io)->SetKeyEventNativeData((ImGuiKey)key, native_keycode, native_scancode, native_legacy_index); }
void IGSHARP_CALL IGSharp_IO_SetAppAcceptingEvents(IGSharp_IO* io, bool accepting)           { AsIO(io)->SetAppAcceptingEvents(accepting); }
void IGSHARP_CALL IGSharp_IO_ClearEventsQueue(IGSharp_IO* io)                                { AsIO(io)->ClearEventsQueue(); }
void IGSHARP_CALL IGSharp_IO_ClearInputKeys(IGSharp_IO* io)                                  { AsIO(io)->ClearInputKeys(); }
void IGSHARP_CALL IGSharp_IO_ClearInputMouse(IGSharp_IO* io)                                 { AsIO(io)->ClearInputMouse(); }

//-----------------------------------------------------------------------------
// [SECTION] Misc data structures (ImGuiInputTextCallbackData, ImGuiSizeCallbackData, ImGuiPayload)
//-----------------------------------------------------------------------------

// ImGuiInputTextCallbackData: Field Accessors

IGSharp_Context* IGSHARP_CALL IGSharp_InputTextCallbackData_GetCtx(IGSharp_InputTextCallbackData* d)              { return CBD(d)->Ctx; }
int32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetEventFlag(IGSharp_InputTextCallbackData* d)         { return CBD(d)->EventFlag; }
int32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetFlags(IGSharp_InputTextCallbackData* d)             { return CBD(d)->Flags; }
void* IGSHARP_CALL IGSharp_InputTextCallbackData_GetUserData(IGSharp_InputTextCallbackData* d)          { return CBD(d)->UserData; }
uint32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetID(IGSharp_InputTextCallbackData* d)               { return (uint32_t)((ImGuiInputTextCallbackData*)d)->ID; }
int32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetEventKey(IGSharp_InputTextCallbackData* d)          { return CBD(d)->EventKey; }
uint16_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetEventChar(IGSharp_InputTextCallbackData* d)         { return (uint16_t)CBD(d)->EventChar; }
void IGSHARP_CALL IGSharp_InputTextCallbackData_SetEventChar(IGSharp_InputTextCallbackData* d, uint16_t c) { CBD(d)->EventChar = (ImWchar)c; }
bool IGSHARP_CALL IGSharp_InputTextCallbackData_GetEventActivated(IGSharp_InputTextCallbackData* d)    { return CBD(d)->EventActivated; }
char* IGSHARP_CALL IGSharp_InputTextCallbackData_GetBuf(IGSharp_InputTextCallbackData* d)               { return CBD(d)->Buf; }
int32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetBufTextLen(IGSharp_InputTextCallbackData* d)        { return CBD(d)->BufTextLen; }
void IGSHARP_CALL IGSharp_InputTextCallbackData_SetBufTextLen(IGSharp_InputTextCallbackData* d, int32_t v) { CBD(d)->BufTextLen = v; }
int32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetBufSize(IGSharp_InputTextCallbackData* d)           { return CBD(d)->BufSize; }
bool IGSHARP_CALL IGSharp_InputTextCallbackData_GetBufDirty(IGSharp_InputTextCallbackData* d)          { return CBD(d)->BufDirty; }
void IGSHARP_CALL IGSharp_InputTextCallbackData_SetBufDirty(IGSharp_InputTextCallbackData* d, bool v)  { CBD(d)->BufDirty = v; }
int32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetCursorPos(IGSharp_InputTextCallbackData* d)         { return CBD(d)->CursorPos; }
void IGSHARP_CALL IGSharp_InputTextCallbackData_SetCursorPos(IGSharp_InputTextCallbackData* d, int32_t v)  { CBD(d)->CursorPos = v; }
int32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetSelectionStart(IGSharp_InputTextCallbackData* d)    { return CBD(d)->SelectionStart; }
void IGSHARP_CALL IGSharp_InputTextCallbackData_SetSelectionStart(IGSharp_InputTextCallbackData* d, int32_t v) { CBD(d)->SelectionStart = v; }
int32_t IGSHARP_CALL IGSharp_InputTextCallbackData_GetSelectionEnd(IGSharp_InputTextCallbackData* d)      { return CBD(d)->SelectionEnd; }
void IGSHARP_CALL IGSharp_InputTextCallbackData_SetSelectionEnd(IGSharp_InputTextCallbackData* d, int32_t v)   { CBD(d)->SelectionEnd = v; }

// ImGuiInputTextCallbackData: Helper Methods

void IGSHARP_CALL IGSharp_InputTextCallbackData_DeleteChars(IGSharp_InputTextCallbackData* d, int32_t pos, int32_t bytes_count) { CBD(d)->DeleteChars(pos, bytes_count); }
void IGSHARP_CALL IGSharp_InputTextCallbackData_InsertChars(IGSharp_InputTextCallbackData* d, int32_t pos, const char* text, size_t text_length) {
    text = TextBegin(text, text_length); CBD(d)->InsertChars(pos, text, TextEnd(text, text_length)); }
void IGSHARP_CALL IGSharp_InputTextCallbackData_SelectAll(IGSharp_InputTextCallbackData* d)        { CBD(d)->SelectAll(); }
void IGSHARP_CALL IGSharp_InputTextCallbackData_SetSelection(IGSharp_InputTextCallbackData* d, int32_t s, int32_t e) { ((ImGuiInputTextCallbackData*)d)->SetSelection(s, e); }
void IGSHARP_CALL IGSharp_InputTextCallbackData_ClearSelection(IGSharp_InputTextCallbackData* d)   { CBD(d)->ClearSelection(); }
bool IGSHARP_CALL IGSharp_InputTextCallbackData_HasSelection(IGSharp_InputTextCallbackData* d)     { return CBD(d)->HasSelection(); }

// ImGuiInputTextCallbackData: Resize Helpers

void IGSHARP_CALL IGSharp_InputTextCallbackData_SetBuf(IGSharp_InputTextCallbackData* d, char* buf)
{ ((ImGuiInputTextCallbackData*)d)->Buf = buf; }

void IGSHARP_CALL IGSharp_InputTextCallbackData_SetBufSize(IGSharp_InputTextCallbackData* d, int32_t size)
{ ((ImGuiInputTextCallbackData*)d)->BufSize = size; }

void IGSHARP_CALL IGSharp_InputTextCallbackData_ResizeBuf(IGSharp_InputTextCallbackData* d, char* new_buf, int32_t new_buf_size)
{
    ImGuiInputTextCallbackData* data = (ImGuiInputTextCallbackData*)d;
    data->Buf = new_buf;
    data->BufSize = new_buf_size;
    data->BufDirty = true;
}

// ImGuiSizeCallbackData accessors

void* IGSHARP_CALL IGSharp_SizeCallbackData_GetUserData(IGSharp_SizeCallbackData* d)      { return SCBD(d)->UserData; }
IGSharp_Vec2 IGSHARP_CALL IGSharp_SizeCallbackData_GetPos(IGSharp_SizeCallbackData* d)          { return FromImVec2(SCBD(d)->Pos); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_SizeCallbackData_GetCurrentSize(IGSharp_SizeCallbackData* d)  { return FromImVec2(SCBD(d)->CurrentSize); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_SizeCallbackData_GetDesiredSize(IGSharp_SizeCallbackData* d)  { return FromImVec2(SCBD(d)->DesiredSize); }
void IGSHARP_CALL IGSharp_SizeCallbackData_SetDesiredSize(IGSharp_SizeCallbackData* d, IGSharp_Vec2 v) { SCBD(d)->DesiredSize = ToImVec2(v); }

// ImGuiPayload accessors

void* IGSHARP_CALL IGSharp_Payload_GetData(IGSharp_Payload* p)                 { return p ? PL(p)->Data : nullptr; }
int32_t IGSHARP_CALL IGSharp_Payload_GetDataSize(IGSharp_Payload* p)             { return p ? PL(p)->DataSize : 0; }
const char* IGSHARP_CALL IGSharp_Payload_GetDataType(IGSharp_Payload* p)             { return p ? PL(p)->DataType : nullptr; }
bool IGSHARP_CALL IGSharp_Payload_IsDataType(IGSharp_Payload* p, const char* type) { return p ? PL(p)->IsDataType(type) : false; }
bool IGSHARP_CALL IGSharp_Payload_IsPreview(IGSharp_Payload* p)               { return p ? PL(p)->IsPreview() : false; }
bool IGSHARP_CALL IGSharp_Payload_IsDelivery(IGSharp_Payload* p)              { return p ? PL(p)->IsDelivery() : false; }

//-----------------------------------------------------------------------------
// [SECTION] Helpers (ImGuiOnceUponAFrame, ImGuiTextFilter, ImGuiTextBuffer, ImGuiStorage, ImGuiListClipper, Math Operators, ImColor)
//-----------------------------------------------------------------------------

// ImGuiOnceUponAFrame

IGSharp_OnceUponAFrame* IGSHARP_CALL IGSharp_OnceUponAFrame_Create(void)          { return IM_NEW(ImGuiOnceUponAFrame)(); }
void IGSHARP_CALL IGSharp_OnceUponAFrame_Destroy(IGSharp_OnceUponAFrame* oaf)   { IM_DELETE((ImGuiOnceUponAFrame*)oaf); }
bool IGSHARP_CALL IGSharp_OnceUponAFrame_Check(IGSharp_OnceUponAFrame* oaf)    { return (bool)*((ImGuiOnceUponAFrame*)oaf); }
int32_t IGSHARP_CALL IGSharp_OnceUponAFrame_GetRefFrame(IGSharp_OnceUponAFrame* oaf) { return ((ImGuiOnceUponAFrame*)oaf)->RefFrame; }

IGSharp_TextFilter* IGSHARP_CALL IGSharp_TextFilter_Create(const char* default_filter)
{ return reinterpret_cast<IGSharp_TextFilter*>(IM_NEW(ImGuiTextFilter)(default_filter)); }

void IGSHARP_CALL IGSharp_TextFilter_Destroy(IGSharp_TextFilter* filter)
{ IM_DELETE(reinterpret_cast<ImGuiTextFilter*>(filter)); }

bool IGSHARP_CALL IGSharp_TextFilter_DrawWithHint(IGSharp_TextFilter* filter, const char* label, const char* hint)
{ return filter->DrawWithHint(label, hint); }

bool IGSHARP_CALL IGSharp_TextFilter_PassFilter(IGSharp_TextFilter* filter, const char* text, size_t text_length)
{
    text = TextBegin(text, text_length); return reinterpret_cast<ImGuiTextFilter*>(filter)->PassFilter(text, TextEnd(text, text_length)); }

void IGSHARP_CALL IGSharp_TextFilter_Build(IGSharp_TextFilter* filter)
{ reinterpret_cast<ImGuiTextFilter*>(filter)->Build(); }

char* IGSHARP_CALL IGSharp_TextFilter_GetInputBuf(IGSharp_TextFilter* filter)
{ return filter->InputBuf; }

int32_t IGSHARP_CALL IGSharp_TextFilter_GetInputBufSize(IGSharp_TextFilter* filter)
{ return IM_ARRAYSIZE(filter->InputBuf); }

void IGSHARP_CALL IGSharp_TextFilter_Clear(IGSharp_TextFilter* filter)
{ reinterpret_cast<ImGuiTextFilter*>(filter)->Clear(); }

bool IGSHARP_CALL IGSharp_TextFilter_IsActive(IGSharp_TextFilter* filter)
{ return reinterpret_cast<ImGuiTextFilter*>(filter)->IsActive(); }

// ImGuiTextBuffer (~string builder over ImVector<char>). Opaque handle.

IGSharp_TextBuffer* IGSHARP_CALL IGSharp_TextBuffer_Create(void)              { return IM_NEW(ImGuiTextBuffer)(); }
void IGSHARP_CALL IGSharp_TextBuffer_Destroy(IGSharp_TextBuffer* buf)       { IM_DELETE((ImGuiTextBuffer*)buf); }
const char* IGSHARP_CALL IGSharp_TextBuffer_CStr(IGSharp_TextBuffer* buf)  { return ((ImGuiTextBuffer*)buf)->c_str(); }
int32_t IGSHARP_CALL IGSharp_TextBuffer_Size(IGSharp_TextBuffer* buf)          { return ((ImGuiTextBuffer*)buf)->size(); }
bool IGSHARP_CALL IGSharp_TextBuffer_Empty(IGSharp_TextBuffer* buf)        { return ((ImGuiTextBuffer*)buf)->empty(); }
void IGSHARP_CALL IGSharp_TextBuffer_Clear(IGSharp_TextBuffer* buf)        { ((ImGuiTextBuffer*)buf)->clear(); }
void IGSHARP_CALL IGSharp_TextBuffer_Resize(IGSharp_TextBuffer* buf, int32_t size)         { ((ImGuiTextBuffer*)buf)->resize(size); }
void IGSHARP_CALL IGSharp_TextBuffer_Reserve(IGSharp_TextBuffer* buf, int32_t capacity)    { ((ImGuiTextBuffer*)buf)->reserve(capacity); }

void IGSHARP_CALL IGSharp_TextBuffer_Append(IGSharp_TextBuffer* buf, const char* str, size_t str_length)
{
    str = TextBegin(str, str_length); ((ImGuiTextBuffer*)buf)->append(str, TextEnd(str, str_length)); }

// ImGuiStorage (opaque handle; sorted key->value container, ref-returning methods)

IGSharp_Storage* IGSHARP_CALL IGSharp_Storage_Create(void)                 { return IM_NEW(ImGuiStorage)(); }
void IGSHARP_CALL IGSharp_Storage_Destroy(IGSharp_Storage* storage)      { IM_DELETE((ImGuiStorage*)storage); }
void IGSHARP_CALL IGSharp_Storage_Clear(IGSharp_Storage* storage)       { ((ImGuiStorage*)storage)->Clear(); }

int32_t IGSHARP_CALL IGSharp_Storage_GetInt(IGSharp_Storage* storage, uint32_t key, int32_t default_val)
{ return ((ImGuiStorage*)storage)->GetInt(key, default_val); }

void IGSHARP_CALL IGSharp_Storage_SetInt(IGSharp_Storage* storage, uint32_t key, int32_t val)
{ ((ImGuiStorage*)storage)->SetInt(key, val); }

bool IGSHARP_CALL IGSharp_Storage_GetBool(IGSharp_Storage* storage, uint32_t key, bool default_val)
{ return ((ImGuiStorage*)storage)->GetBool(key, default_val); }

void IGSHARP_CALL IGSharp_Storage_SetBool(IGSharp_Storage* storage, uint32_t key, bool val)
{ ((ImGuiStorage*)storage)->SetBool(key, val); }

float IGSHARP_CALL IGSharp_Storage_GetFloat(IGSharp_Storage* storage, uint32_t key, float default_val)
{ return ((ImGuiStorage*)storage)->GetFloat(key, default_val); }

void IGSHARP_CALL IGSharp_Storage_SetFloat(IGSharp_Storage* storage, uint32_t key, float val)
{ ((ImGuiStorage*)storage)->SetFloat(key, val); }

void* IGSHARP_CALL IGSharp_Storage_GetVoidPtr(IGSharp_Storage* storage, uint32_t key)
{ return ((ImGuiStorage*)storage)->GetVoidPtr(key); }

void IGSHARP_CALL IGSharp_Storage_SetVoidPtr(IGSharp_Storage* storage, uint32_t key, void* val)
{ ((ImGuiStorage*)storage)->SetVoidPtr(key, val); }

int32_t* IGSHARP_CALL IGSharp_Storage_GetIntRef(IGSharp_Storage* storage, uint32_t key, int32_t default_val)
{ return ((ImGuiStorage*)storage)->GetIntRef(key, default_val); }

bool* IGSHARP_CALL IGSharp_Storage_GetBoolRef(IGSharp_Storage* storage, uint32_t key, bool default_val)
{ return ((ImGuiStorage*)storage)->GetBoolRef(key, default_val); }

float* IGSHARP_CALL IGSharp_Storage_GetFloatRef(IGSharp_Storage* storage, uint32_t key, float default_val)
{ return ((ImGuiStorage*)storage)->GetFloatRef(key, default_val); }

void** IGSHARP_CALL IGSharp_Storage_GetVoidPtrRef(IGSharp_Storage* storage, uint32_t key, void* default_val)
{ return ((ImGuiStorage*)storage)->GetVoidPtrRef(key, default_val); }

void IGSHARP_CALL IGSharp_Storage_BuildSortByKey(IGSharp_Storage* storage)  { ((ImGuiStorage*)storage)->BuildSortByKey(); }
void IGSHARP_CALL IGSharp_Storage_SetAllInt(IGSharp_Storage* storage, int32_t val) { ((ImGuiStorage*)storage)->SetAllInt(val); }

// ImGuiListClipper

IGSharp_ListClipper* IGSHARP_CALL IGSharp_ListClipper_Create(void)             { return IM_NEW(ImGuiListClipper)(); }
void IGSHARP_CALL IGSharp_ListClipper_Destroy(IGSharp_ListClipper* clipper)  { IM_DELETE((ImGuiListClipper*)clipper); }

void IGSHARP_CALL IGSharp_ListClipper_Begin(IGSharp_ListClipper* clipper, int32_t items_count, float items_height)
{ ((ImGuiListClipper*)clipper)->Begin(items_count, items_height); }

void IGSHARP_CALL IGSharp_ListClipper_End(IGSharp_ListClipper* clipper)     { ((ImGuiListClipper*)clipper)->End(); }
bool IGSHARP_CALL IGSharp_ListClipper_Step(IGSharp_ListClipper* clipper)    { return ((ImGuiListClipper*)clipper)->Step(); }

void IGSHARP_CALL IGSharp_ListClipper_IncludeItemsByIndex(IGSharp_ListClipper* clipper, int32_t item_begin, int32_t item_end)
{ ((ImGuiListClipper*)clipper)->IncludeItemsByIndex(item_begin, item_end); }

void IGSHARP_CALL IGSharp_ListClipper_SeekCursorForItem(IGSharp_ListClipper* clipper, int32_t item_index)
{ ((ImGuiListClipper*)clipper)->SeekCursorForItem(item_index); }

int32_t IGSHARP_CALL IGSharp_ListClipper_GetDisplayStart(IGSharp_ListClipper* clipper) { return ((ImGuiListClipper*)clipper)->DisplayStart; }
int32_t IGSHARP_CALL IGSharp_ListClipper_GetDisplayEnd(IGSharp_ListClipper* clipper)   { return ((ImGuiListClipper*)clipper)->DisplayEnd; }
int32_t IGSHARP_CALL IGSharp_ListClipper_GetUserIndex(IGSharp_ListClipper* clipper) { return ((ImGuiListClipper*)clipper)->UserIndex; }
void IGSHARP_CALL IGSharp_ListClipper_SetUserIndex(IGSharp_ListClipper* clipper, int32_t user_index) { ((ImGuiListClipper*)clipper)->UserIndex = user_index; }

//-----------------------------------------------------------------------------
// [SECTION] Multi-Select API flags and structures (ImGuiMultiSelectFlags, ImGuiSelectionRequestType, ImGuiSelectionRequest, ImGuiMultiSelectIO, ImGuiSelectionBasicStorage)
//-----------------------------------------------------------------------------

// ImGuiMultiSelectIO accessors

int32_t IGSHARP_CALL IGSharp_MultiSelectIO_GetRequestsCount(IGSharp_MultiSelectIO* io)   { return MS(io)->Requests.Size; }

IGSharp_SelectionRequest* IGSHARP_CALL IGSharp_MultiSelectIO_GetRequest(IGSharp_MultiSelectIO* io, int32_t i)
{
    if (!io || i < 0 || i >= MS(io)->Requests.Size) return nullptr;
    return &MS(io)->Requests[i];
}

int64_t IGSHARP_CALL IGSharp_MultiSelectIO_GetRangeSrcItem(IGSharp_MultiSelectIO* io)    { return (int64_t)MS(io)->RangeSrcItem; }
int64_t IGSHARP_CALL IGSharp_MultiSelectIO_GetNavIdItem(IGSharp_MultiSelectIO* io)       { return (int64_t)MS(io)->NavIdItem; }
bool IGSHARP_CALL IGSharp_MultiSelectIO_GetNavIdSelected(IGSharp_MultiSelectIO* io)   { return MS(io)->NavIdSelected; }
bool IGSHARP_CALL IGSharp_MultiSelectIO_GetRangeSrcReset(IGSharp_MultiSelectIO* io)   { return MS(io)->RangeSrcReset; }
void IGSHARP_CALL IGSharp_MultiSelectIO_SetRangeSrcReset(IGSharp_MultiSelectIO* io, bool v) { MS(io)->RangeSrcReset = v; }
int32_t IGSHARP_CALL IGSharp_MultiSelectIO_GetItemsCount(IGSharp_MultiSelectIO* io)      { return MS(io)->ItemsCount; }

// ImGuiSelectionRequest accessors

int32_t IGSHARP_CALL IGSharp_SelectionRequest_GetType(IGSharp_SelectionRequest* r)              { return SR(r)->Type; }
bool IGSHARP_CALL IGSharp_SelectionRequest_GetSelected(IGSharp_SelectionRequest* r)          { return SR(r)->Selected; }
int32_t IGSHARP_CALL IGSharp_SelectionRequest_GetRangeDirection(IGSharp_SelectionRequest* r)    { return SR(r)->RangeDirection; }
int64_t IGSHARP_CALL IGSharp_SelectionRequest_GetRangeFirstItem(IGSharp_SelectionRequest* r)    { return (int64_t)SR(r)->RangeFirstItem; }
int64_t IGSHARP_CALL IGSharp_SelectionRequest_GetRangeLastItem(IGSharp_SelectionRequest* r)     { return (int64_t)SR(r)->RangeLastItem; }

// ImGuiSelectionBasicStorage (opaque handle + accessors)

IGSharp_SelectionBasicStorage* IGSHARP_CALL IGSharp_SelectionBasicStorage_Create(void)                  { return IM_NEW(ImGuiSelectionBasicStorage)(); }
void IGSHARP_CALL IGSharp_SelectionBasicStorage_Destroy(IGSharp_SelectionBasicStorage* s)             { IM_DELETE(SBS(s)); }
void IGSHARP_CALL IGSharp_SelectionBasicStorage_ApplyRequests(IGSharp_SelectionBasicStorage* s, IGSharp_MultiSelectIO* ms_io) { SBS(s)->ApplyRequests((ImGuiMultiSelectIO*)ms_io); }
bool IGSHARP_CALL IGSharp_SelectionBasicStorage_Contains(IGSharp_SelectionBasicStorage* s, uint32_t id)  { return SBS(s)->Contains((ImGuiID)id); }
void IGSHARP_CALL IGSharp_SelectionBasicStorage_Clear(IGSharp_SelectionBasicStorage* s)              { SBS(s)->Clear(); }

void IGSHARP_CALL IGSharp_SelectionBasicStorage_Swap(IGSharp_SelectionBasicStorage* storage, IGSharp_SelectionBasicStorage* other)
{ storage->Swap(*other); }

void IGSHARP_CALL IGSharp_SelectionBasicStorage_SetItemSelected(IGSharp_SelectionBasicStorage* s, uint32_t id, bool selected) { SBS(s)->SetItemSelected((ImGuiID)id, selected); }

bool IGSHARP_CALL IGSharp_SelectionBasicStorage_GetNextSelectedItem(IGSharp_SelectionBasicStorage* s, void** opaque_it, uint32_t* out_id)
{ return SBS(s)->GetNextSelectedItem(opaque_it, (ImGuiID*)out_id); }

uint32_t IGSHARP_CALL IGSharp_SelectionBasicStorage_GetStorageIdFromIndex(IGSharp_SelectionBasicStorage* s, int32_t idx) { return (uint32_t)SBS(s)->GetStorageIdFromIndex(idx); }
int32_t IGSHARP_CALL IGSharp_SelectionBasicStorage_GetSize(IGSharp_SelectionBasicStorage* s)            { return SBS(s)->Size; }
bool IGSHARP_CALL IGSharp_SelectionBasicStorage_GetPreserveOrder(IGSharp_SelectionBasicStorage* s)   { return SBS(s)->PreserveOrder; }
void IGSHARP_CALL IGSharp_SelectionBasicStorage_SetPreserveOrder(IGSharp_SelectionBasicStorage* s, bool v) { SBS(s)->PreserveOrder = v; }
void* IGSHARP_CALL IGSharp_SelectionBasicStorage_GetUserData(IGSharp_SelectionBasicStorage* s)        { return SBS(s)->UserData; }
void IGSHARP_CALL IGSharp_SelectionBasicStorage_SetUserData(IGSharp_SelectionBasicStorage* s, void* v) { SBS(s)->UserData = v; }

void IGSHARP_CALL IGSharp_SelectionBasicStorage_SetAdapterIndexToStorageId(IGSharp_SelectionBasicStorage* s, IGSharp_SelectionBasicStorageAdapter adapter)
{
    if (adapter)
        SBS(s)->AdapterIndexToStorageId = (ImGuiID (*)(ImGuiSelectionBasicStorage*, int32_t))adapter;
    else
        SBS(s)->AdapterIndexToStorageId = [](ImGuiSelectionBasicStorage*, int32_t idx) { return (ImGuiID)idx; }; // upstream default
}

IGSharp_SelectionExternalStorage* IGSHARP_CALL IGSharp_SelectionExternalStorage_Create(void)                       { return IM_NEW(ImGuiSelectionExternalStorage)(); }
void IGSHARP_CALL IGSharp_SelectionExternalStorage_Destroy(IGSharp_SelectionExternalStorage* storage)             { IM_DELETE(SES(storage)); }
void* IGSHARP_CALL IGSharp_SelectionExternalStorage_GetUserData(IGSharp_SelectionExternalStorage* storage)         { return SES(storage)->UserData; }
void IGSHARP_CALL IGSharp_SelectionExternalStorage_SetUserData(IGSharp_SelectionExternalStorage* storage, void* user_data) { SES(storage)->UserData = user_data; }

void IGSHARP_CALL IGSharp_SelectionExternalStorage_SetAdapterSetItemSelected(IGSharp_SelectionExternalStorage* storage, IGSharp_SelectionExternalStorageAdapter adapter)
{ SES(storage)->AdapterSetItemSelected = (void (*)(ImGuiSelectionExternalStorage*, int32_t, bool))adapter; }

void IGSHARP_CALL IGSharp_SelectionExternalStorage_ApplyRequests(IGSharp_SelectionExternalStorage* storage, IGSharp_MultiSelectIO* ms_io) { SES(storage)->ApplyRequests((ImGuiMultiSelectIO*)ms_io); }

//-----------------------------------------------------------------------------
// [SECTION] Drawing API (ImDrawCmd, ImDrawIdx, ImDrawVert, ImDrawChannel, ImDrawListSplitter, ImDrawListFlags, ImDrawList, ImDrawData)
//-----------------------------------------------------------------------------

// ImDrawIdx is the index type used by ImDrawList index buffers. The wrapper bakes in

IGSharp_Vec4 IGSHARP_CALL IGSharp_DrawCmd_GetClipRect(IGSharp_DrawCmd* dc)
{ const ImVec4& r = DC(dc)->ClipRect; return { r.x, r.y, r.z, r.w }; }

uint64_t IGSHARP_CALL IGSharp_DrawCmd_GetTexID(IGSharp_DrawCmd* dc)        { return (uint64_t)DC(dc)->GetTexID(); }
uint32_t IGSHARP_CALL IGSharp_DrawCmd_GetVtxOffset(IGSharp_DrawCmd* dc)          { return DC(dc)->VtxOffset; }
uint32_t IGSHARP_CALL IGSharp_DrawCmd_GetIdxOffset(IGSharp_DrawCmd* dc)          { return DC(dc)->IdxOffset; }
uint32_t IGSHARP_CALL IGSharp_DrawCmd_GetElemCount(IGSharp_DrawCmd* dc)          { return DC(dc)->ElemCount; }
IGSharp_DrawCallback IGSHARP_CALL IGSharp_DrawCmd_GetUserCallback(IGSharp_DrawCmd* dc)              { return (IGSharp_DrawCallback)DC(dc)->UserCallback; }
void* IGSHARP_CALL IGSharp_DrawCmd_GetUserCallbackData(IGSharp_DrawCmd* dc)          { return DC(dc)->UserCallbackData; }
int32_t IGSHARP_CALL IGSharp_DrawCmd_GetUserCallbackDataSize(IGSharp_DrawCmd* dc)        { return DC(dc)->UserCallbackDataSize; }

// ImDrawListSplitter (accessors)

IGSharp_DrawListSplitter* IGSHARP_CALL IGSharp_DrawListSplitter_Create(void)                  { return IM_NEW(ImDrawListSplitter)(); }
void IGSHARP_CALL IGSharp_DrawListSplitter_Destroy(IGSharp_DrawListSplitter* splitter)       { IM_DELETE(DLS(splitter)); }
void IGSHARP_CALL IGSharp_DrawListSplitter_Clear(IGSharp_DrawListSplitter* splitter)         { DLS(splitter)->Clear(); }
void IGSHARP_CALL IGSharp_DrawListSplitter_ClearFreeMemory(IGSharp_DrawListSplitter* splitter){ DLS(splitter)->ClearFreeMemory(); }

void IGSHARP_CALL IGSharp_DrawListSplitter_Split(IGSharp_DrawListSplitter* splitter, IGSharp_DrawList* draw_list, int32_t count)
    { DLS(splitter)->Split((ImDrawList*)draw_list, count); }

void IGSHARP_CALL IGSharp_DrawListSplitter_Merge(IGSharp_DrawListSplitter* splitter, IGSharp_DrawList* draw_list)
    { DLS(splitter)->Merge((ImDrawList*)draw_list); }

void IGSHARP_CALL IGSharp_DrawListSplitter_SetCurrentChannel(IGSharp_DrawListSplitter* splitter, IGSharp_DrawList* draw_list, int32_t channel_idx)
    { DLS(splitter)->SetCurrentChannel((ImDrawList*)draw_list, channel_idx); }

// ImDrawList: Clipping

void IGSHARP_CALL IGSharp_DrawList_PushClipRect(IGSharp_DrawList* dl, IGSharp_Vec2 r_min, IGSharp_Vec2 r_max, bool intersect_with_current)
{ DL(dl)->PushClipRect(ToImVec2(r_min), ToImVec2(r_max), intersect_with_current); }

void IGSHARP_CALL IGSharp_DrawList_PushClipRectFullScreen(IGSharp_DrawList* dl)   { DL(dl)->PushClipRectFullScreen(); }
void IGSHARP_CALL IGSharp_DrawList_PopClipRect(IGSharp_DrawList* dl)              { DL(dl)->PopClipRect(); }

// ImDrawList: Texture state

void IGSHARP_CALL IGSharp_DrawList_PushTexture(IGSharp_DrawList* dl, IGSharp_TextureRef texture)
{ DL(dl)->PushTexture(ToTexRef(texture)); }


void IGSHARP_CALL IGSharp_DrawList_PopTexture(IGSharp_DrawList* dl)                         { DL(dl)->PopTexture(); }

void IGSHARP_CALL IGSharp_DrawList_PushDrawFlag(IGSharp_DrawList* draw_list, int32_t flags, bool enabled)
{ DL(draw_list)->PushDrawFlag(flags, enabled); }

void IGSHARP_CALL IGSharp_DrawList_PopDrawFlag(IGSharp_DrawList* draw_list)
{ DL(draw_list)->PopDrawFlag(); }

// ImDrawList: Clip rect query

IGSharp_Vec2 IGSHARP_CALL IGSharp_DrawList_GetClipRectMin(IGSharp_DrawList* dl)            { return FromImVec2(DL(dl)->GetClipRectMin()); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_DrawList_GetClipRectMax(IGSharp_DrawList* dl)            { return FromImVec2(DL(dl)->GetClipRectMax()); }

// ImDrawList: Primitives

void IGSHARP_CALL IGSharp_DrawList_AddLine(IGSharp_DrawList* dl, IGSharp_Vec2 p1, IGSharp_Vec2 p2, uint32_t col, float thickness, int32_t flags)
{ DL(dl)->AddLine(ToImVec2(p1), ToImVec2(p2), col, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddLineH(IGSharp_DrawList* draw_list, float min_x, float max_x, float y, uint32_t col, float thickness, int32_t flags)
{ DL(draw_list)->AddLineH(min_x, max_x, y, col, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddLineV(IGSharp_DrawList* draw_list, float x, float min_y, float max_y, uint32_t col, float thickness, int32_t flags)
{ DL(draw_list)->AddLineV(x, min_y, max_y, col, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddRect(IGSharp_DrawList* dl, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, uint32_t col, float rounding, float thickness, int32_t flags)
{ DL(dl)->AddRect(ToImVec2(p_min), ToImVec2(p_max), col, rounding, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddRectFilled(IGSharp_DrawList* dl, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, uint32_t col, float rounding, int32_t flags)
{ DL(dl)->AddRectFilled(ToImVec2(p_min), ToImVec2(p_max), col, rounding, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddRectFilledMultiColor(IGSharp_DrawList* dl, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, uint32_t col_ul, uint32_t col_ur, uint32_t col_br, uint32_t col_bl)
{ DL(dl)->AddRectFilledMultiColor(ToImVec2(p_min), ToImVec2(p_max), col_ul, col_ur, col_br, col_bl); }

void IGSHARP_CALL IGSharp_DrawList_AddQuad(IGSharp_DrawList* dl, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, uint32_t col, float thickness, int32_t flags)
{ DL(dl)->AddQuad(ToImVec2(p1), ToImVec2(p2), ToImVec2(p3), ToImVec2(p4), col, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddQuadFilled(IGSharp_DrawList* dl, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, uint32_t col)
{ DL(dl)->AddQuadFilled(ToImVec2(p1), ToImVec2(p2), ToImVec2(p3), ToImVec2(p4), col); }

void IGSHARP_CALL IGSharp_DrawList_AddTriangle(IGSharp_DrawList* dl, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, uint32_t col, float thickness, int32_t flags)
{ DL(dl)->AddTriangle(ToImVec2(p1), ToImVec2(p2), ToImVec2(p3), col, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddTriangleFilled(IGSharp_DrawList* dl, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, uint32_t col)
{ DL(dl)->AddTriangleFilled(ToImVec2(p1), ToImVec2(p2), ToImVec2(p3), col); }

void IGSHARP_CALL IGSharp_DrawList_AddCircle(IGSharp_DrawList* dl, IGSharp_Vec2 center, float radius, uint32_t col, int32_t num_segments, float thickness, int32_t flags)
{ DL(dl)->AddCircle(ToImVec2(center), radius, col, num_segments, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddCircleFilled(IGSharp_DrawList* dl, IGSharp_Vec2 center, float radius, uint32_t col, int32_t num_segments)
{ DL(dl)->AddCircleFilled(ToImVec2(center), radius, col, num_segments); }

void IGSHARP_CALL IGSharp_DrawList_AddNgon(IGSharp_DrawList* dl, IGSharp_Vec2 center, float radius, uint32_t col, int32_t num_segments, float thickness, int32_t flags)
{ DL(dl)->AddNgon(ToImVec2(center), radius, col, num_segments, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddNgonFilled(IGSharp_DrawList* dl, IGSharp_Vec2 center, float radius, uint32_t col, int32_t num_segments)
{ DL(dl)->AddNgonFilled(ToImVec2(center), radius, col, num_segments); }

void IGSHARP_CALL IGSharp_DrawList_AddEllipse(IGSharp_DrawList* dl, IGSharp_Vec2 center, IGSharp_Vec2 radius, uint32_t col, float rot, int32_t num_segments, float thickness, int32_t flags)
{ DL(dl)->AddEllipse(ToImVec2(center), ToImVec2(radius), col, rot, num_segments, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddEllipseFilled(IGSharp_DrawList* dl, IGSharp_Vec2 center, IGSharp_Vec2 radius, uint32_t col, float rot, int32_t num_segments)
{ DL(dl)->AddEllipseFilled(ToImVec2(center), ToImVec2(radius), col, rot, num_segments); }

void IGSHARP_CALL IGSharp_DrawList_AddText(IGSharp_DrawList* dl, IGSharp_Vec2 pos, uint32_t col, const char* text_begin, size_t text_length)
{
    text_begin = TextBegin(text_begin, text_length); DL(dl)->AddText(ToImVec2(pos), col, text_begin, TextEnd(text_begin, text_length)); }

void IGSHARP_CALL IGSharp_DrawList_AddTextFont(IGSharp_DrawList* dl, IGSharp_Font* font, float font_size, IGSharp_Vec2 pos, uint32_t col, const char* text_begin, size_t text_length, float wrap_width, const IGSharp_Vec4* cpu_fine_clip_rect)
{
    text_begin = TextBegin(text_begin, text_length); DL(dl)->AddText((ImFont*)font, font_size, ToImVec2(pos), col, text_begin, TextEnd(text_begin, text_length), wrap_width, (const ImVec4*)cpu_fine_clip_rect); }

void IGSHARP_CALL IGSharp_DrawList_AddBezierCubic(IGSharp_DrawList* dl, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, uint32_t col, float thickness, int32_t num_segments, int32_t flags)
{ DL(dl)->AddBezierCubic(ToImVec2(p1), ToImVec2(p2), ToImVec2(p3), ToImVec2(p4), col, thickness, num_segments, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddBezierQuadratic(IGSharp_DrawList* dl, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, uint32_t col, float thickness, int32_t num_segments, int32_t flags)
{ DL(dl)->AddBezierQuadratic(ToImVec2(p1), ToImVec2(p2), ToImVec2(p3), col, thickness, num_segments, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddPolyline(IGSharp_DrawList* dl, const IGSharp_Vec2* points, int32_t num_points, uint32_t col, float thickness, int32_t flags)
{ DL(dl)->AddPolyline((const ImVec2*)points, num_points, col, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddConvexPolyFilled(IGSharp_DrawList* dl, const IGSharp_Vec2* points, int32_t num_points, uint32_t col, int32_t flags)
{ DL(dl)->AddConvexPolyFilled((const ImVec2*)points, num_points, col, flags); }

void IGSHARP_CALL IGSharp_DrawList_AddConcavePolyFilled(IGSharp_DrawList* dl, const IGSharp_Vec2* points, int32_t num_points, uint32_t col)
{ DL(dl)->AddConcavePolyFilled((const ImVec2*)points, num_points, col); }

// ImDrawList: Images

void IGSHARP_CALL IGSharp_DrawList_AddImage(IGSharp_DrawList* dl, IGSharp_TextureRef texture, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, IGSharp_Vec2 uv_min, IGSharp_Vec2 uv_max, uint32_t col)
{ DL(dl)->AddImage(ToTexRef(texture), ToImVec2(p_min), ToImVec2(p_max), ToImVec2(uv_min), ToImVec2(uv_max), col); }

void IGSHARP_CALL IGSharp_DrawList_AddImageQuad(IGSharp_DrawList* dl, IGSharp_TextureRef texture, IGSharp_Vec2 p1, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, IGSharp_Vec2 uv1, IGSharp_Vec2 uv2, IGSharp_Vec2 uv3, IGSharp_Vec2 uv4, uint32_t col)
{ DL(dl)->AddImageQuad(ToTexRef(texture), ToImVec2(p1), ToImVec2(p2), ToImVec2(p3), ToImVec2(p4), ToImVec2(uv1), ToImVec2(uv2), ToImVec2(uv3), ToImVec2(uv4), col); }

void IGSHARP_CALL IGSharp_DrawList_AddImageRounded(IGSharp_DrawList* dl, IGSharp_TextureRef texture, IGSharp_Vec2 p_min, IGSharp_Vec2 p_max, IGSharp_Vec2 uv_min, IGSharp_Vec2 uv_max, uint32_t col, float rounding, int32_t flags)
{ DL(dl)->AddImageRounded(ToTexRef(texture), ToImVec2(p_min), ToImVec2(p_max), ToImVec2(uv_min), ToImVec2(uv_max), col, rounding, flags); }

// ImTextureData* variants (preserve deferred ImTextureID resolution for atlas/backend textures; tex_data may be NULL).

// ImDrawList: Path API

void IGSHARP_CALL IGSharp_DrawList_PathClear(IGSharp_DrawList* dl)                          { DL(dl)->PathClear(); }
void IGSHARP_CALL IGSharp_DrawList_PathLineTo(IGSharp_DrawList* dl, IGSharp_Vec2 pos)       { DL(dl)->PathLineTo(ToImVec2(pos)); }

void IGSHARP_CALL IGSharp_DrawList_PathLineToMergeDuplicate(IGSharp_DrawList* dl, IGSharp_Vec2 pos)
{ DL(dl)->PathLineToMergeDuplicate(ToImVec2(pos)); }

void IGSHARP_CALL IGSharp_DrawList_PathFillConvex(IGSharp_DrawList* dl, uint32_t col, int32_t flags)
{ DL(dl)->PathFillConvex(col, flags); }

void IGSHARP_CALL IGSharp_DrawList_PathFillConcave(IGSharp_DrawList* dl, uint32_t col) { DL(dl)->PathFillConcave(col); }

void IGSHARP_CALL IGSharp_DrawList_PathStroke(IGSharp_DrawList* dl, uint32_t col, float thickness, int32_t flags)
{ DL(dl)->PathStroke(col, thickness, flags); }

void IGSHARP_CALL IGSharp_DrawList_PathArcTo(IGSharp_DrawList* dl, IGSharp_Vec2 center, float radius, float a_min, float a_max, int32_t num_segments)
{ DL(dl)->PathArcTo(ToImVec2(center), radius, a_min, a_max, num_segments); }

void IGSHARP_CALL IGSharp_DrawList_PathArcToFast(IGSharp_DrawList* dl, IGSharp_Vec2 center, float radius, int32_t a_min_of_12, int32_t a_max_of_12)
{ DL(dl)->PathArcToFast(ToImVec2(center), radius, a_min_of_12, a_max_of_12); }

void IGSHARP_CALL IGSharp_DrawList_PathEllipticalArcTo(IGSharp_DrawList* dl, IGSharp_Vec2 center, IGSharp_Vec2 radius, float rot, float a_min, float a_max, int32_t num_segments)
{ DL(dl)->PathEllipticalArcTo(ToImVec2(center), ToImVec2(radius), rot, a_min, a_max, num_segments); }

void IGSHARP_CALL IGSharp_DrawList_PathBezierCubicCurveTo(IGSharp_DrawList* dl, IGSharp_Vec2 p2, IGSharp_Vec2 p3, IGSharp_Vec2 p4, int32_t num_segments)
{ DL(dl)->PathBezierCubicCurveTo(ToImVec2(p2), ToImVec2(p3), ToImVec2(p4), num_segments); }

void IGSHARP_CALL IGSharp_DrawList_PathBezierQuadraticCurveTo(IGSharp_DrawList* dl, IGSharp_Vec2 p2, IGSharp_Vec2 p3, int32_t num_segments)
{ DL(dl)->PathBezierQuadraticCurveTo(ToImVec2(p2), ToImVec2(p3), num_segments); }

void IGSHARP_CALL IGSharp_DrawList_PathRect(IGSharp_DrawList* dl, IGSharp_Vec2 rect_min, IGSharp_Vec2 rect_max, float rounding, int32_t flags)
{ DL(dl)->PathRect(ToImVec2(rect_min), ToImVec2(rect_max), rounding, flags); }

// ImDrawList: Advanced (callbacks, draw commands, cloning)

void IGSHARP_CALL IGSharp_DrawList_AddCallback(IGSharp_DrawList* dl, IGSharp_DrawCallback callback, void* userdata, size_t userdata_size)
{ DL(dl)->AddCallback((ImDrawCallback)callback, userdata, userdata_size); }

void IGSHARP_CALL IGSharp_DrawList_AddDrawCmd(IGSharp_DrawList* dl)                        { DL(dl)->AddDrawCmd(); }
IGSharp_DrawList* IGSHARP_CALL IGSharp_DrawList_CloneOutput(IGSharp_DrawList* dl)
{
    ImDrawList* source = DL(dl);
    ImDrawList* clone = source->CloneOutput();
    // CloneOutput intentionally omits working state. Restore the completed-buffer
    // invariants required by ImDrawData::AddDrawList without making it editable.
    clone->_VtxWritePtr = clone->VtxBuffer.Data ? clone->VtxBuffer.Data + clone->VtxBuffer.Size : nullptr;
    clone->_IdxWritePtr = clone->IdxBuffer.Data ? clone->IdxBuffer.Data + clone->IdxBuffer.Size : nullptr;
    clone->_VtxCurrentIdx = source->_VtxCurrentIdx;
    clone->_PopUnusedDrawCmd(); // Keep submission from mutating an immutable output clone.
    // Copied callback payloads must belong to the clone, including when cloning
    // before AddDrawList has resolved the source command's payload pointers.
    clone->_CallbacksDataBuf = source->_CallbacksDataBuf;
    for (ImDrawCmd& command : clone->CmdBuffer)
        if (command.UserCallbackDataSize > 0 && command.UserCallbackDataOffset >= 0)
            command.UserCallbackData = clone->_CallbacksDataBuf.Data + command.UserCallbackDataOffset;
    return clone;
}

// Create/destroy a standalone ImDrawList (e.g. to own a CloneOutput result or build a custom list).

IGSharp_DrawList* IGSHARP_CALL IGSharp_DrawList_Create(IGSharp_DrawListSharedData* shared_data)
{
    ImDrawList* dl = IM_NEW(ImDrawList)((ImDrawListSharedData*)shared_data);
    if (shared_data)
    {
        dl->_ResetForNewFrame();
        dl->_SetPixelDensity(ImGui::GetMainViewport()->FramebufferScale.x);
    }
    return dl;
}

void IGSHARP_CALL IGSharp_DrawList_ResetForNewFrame(IGSharp_DrawList* dl)
{
    DL(dl)->_ResetForNewFrame();
    DL(dl)->_SetPixelDensity(ImGui::GetMainViewport()->FramebufferScale.x);
}
void IGSHARP_CALL IGSharp_DrawList_SetPixelDensity(IGSharp_DrawList* dl, float pixel_density)
{ DL(dl)->_SetPixelDensity(pixel_density); }

void IGSHARP_CALL IGSharp_DrawList_Destroy(IGSharp_DrawList* dl)                         { IM_DELETE(DL(dl)); }

// ImDrawList: Channels splitting/merging

void IGSHARP_CALL IGSharp_DrawList_ChannelsSplit(IGSharp_DrawList* dl, int32_t count)         { DL(dl)->ChannelsSplit(count); }
void IGSHARP_CALL IGSharp_DrawList_ChannelsMerge(IGSharp_DrawList* dl)                    { DL(dl)->ChannelsMerge(); }
void IGSHARP_CALL IGSharp_DrawList_ChannelsSetCurrent(IGSharp_DrawList* dl, int32_t n)        { DL(dl)->ChannelsSetCurrent(n); }

// ImDrawList: Advanced - Primitives allocations (for custom mesh generation)

void IGSHARP_CALL IGSharp_DrawList_PrimReserve(IGSharp_DrawList* dl, int32_t idx_count, int32_t vtx_count)
{ DL(dl)->PrimReserve(idx_count, vtx_count); }

void IGSHARP_CALL IGSharp_DrawList_PrimUnreserve(IGSharp_DrawList* dl, int32_t idx_count, int32_t vtx_count)
{ DL(dl)->PrimUnreserve(idx_count, vtx_count); }

void IGSHARP_CALL IGSharp_DrawList_PrimRect(IGSharp_DrawList* dl, IGSharp_Vec2 a, IGSharp_Vec2 b, uint32_t col)
{ DL(dl)->PrimRect(ToImVec2(a), ToImVec2(b), col); }

void IGSHARP_CALL IGSharp_DrawList_PrimRectUV(IGSharp_DrawList* dl, IGSharp_Vec2 a, IGSharp_Vec2 b, IGSharp_Vec2 uv_a, IGSharp_Vec2 uv_b, uint32_t col)
{ DL(dl)->PrimRectUV(ToImVec2(a), ToImVec2(b), ToImVec2(uv_a), ToImVec2(uv_b), col); }

void IGSHARP_CALL IGSharp_DrawList_PrimQuadUV(IGSharp_DrawList* dl, IGSharp_Vec2 a, IGSharp_Vec2 b, IGSharp_Vec2 c, IGSharp_Vec2 d, IGSharp_Vec2 uv_a, IGSharp_Vec2 uv_b, IGSharp_Vec2 uv_c, IGSharp_Vec2 uv_d, uint32_t col)
{ DL(dl)->PrimQuadUV(ToImVec2(a), ToImVec2(b), ToImVec2(c), ToImVec2(d), ToImVec2(uv_a), ToImVec2(uv_b), ToImVec2(uv_c), ToImVec2(uv_d), col); }

void IGSHARP_CALL IGSharp_DrawList_PrimWriteVtx(IGSharp_DrawList* dl, IGSharp_Vec2 pos, IGSharp_Vec2 uv, uint32_t col)
{ DL(dl)->PrimWriteVtx(ToImVec2(pos), ToImVec2(uv), col); }

void IGSHARP_CALL IGSharp_DrawList_PrimWriteIdx(IGSharp_DrawList* dl, uint16_t idx)
{ DL(dl)->PrimWriteIdx((ImDrawIdx)idx); }

void IGSHARP_CALL IGSharp_DrawList_PrimVtx(IGSharp_DrawList* dl, IGSharp_Vec2 pos, IGSharp_Vec2 uv, uint32_t col)
{ DL(dl)->PrimVtx(ToImVec2(pos), ToImVec2(uv), col); }

// ImDrawList: Buffer / flag access (ImDrawList is not mirrored; required for a .NET renderer)

int32_t IGSHARP_CALL IGSharp_DrawList_GetFlags(IGSharp_DrawList* dl)              { return (int32_t)DL(dl)->Flags; }
void IGSHARP_CALL IGSharp_DrawList_SetFlags(IGSharp_DrawList* dl, int32_t flags)   { DL(dl)->Flags = (ImDrawFlags)flags; }
int32_t IGSHARP_CALL IGSharp_DrawList_GetCmdBufferSize(IGSharp_DrawList* dl)      { return DL(dl)->CmdBuffer.Size; }
IGSharp_DrawCmd* IGSHARP_CALL IGSharp_DrawList_GetCmdBufferData(IGSharp_DrawList* dl)      { return DL(dl)->CmdBuffer.Data; }
IGSharp_DrawCmd* IGSHARP_CALL IGSharp_DrawList_GetCmd(IGSharp_DrawList* dl, int32_t index)
{
    if (!dl || index < 0 || index >= DL(dl)->CmdBuffer.Size) return nullptr;
    return &DL(dl)->CmdBuffer[index];
}
int32_t IGSHARP_CALL IGSharp_DrawList_GetIdxBufferSize(IGSharp_DrawList* dl)      { return DL(dl)->IdxBuffer.Size; }
uint16_t* IGSHARP_CALL IGSharp_DrawList_GetIdxBufferData(IGSharp_DrawList* dl)      { return (uint16_t*)DL(dl)->IdxBuffer.Data; }
int32_t IGSHARP_CALL IGSharp_DrawList_GetVtxBufferSize(IGSharp_DrawList* dl)      { return DL(dl)->VtxBuffer.Size; }
IGSharp_DrawVert* IGSHARP_CALL IGSharp_DrawList_GetVtxBufferData(IGSharp_DrawList* dl)      { return (IGSharp_DrawVert*)DL(dl)->VtxBuffer.Data; }

// ImDrawData (accessors; obtain via IGSharp_GetDrawData())

bool IGSHARP_CALL IGSharp_DrawData_GetValid(IGSharp_DrawData* draw_data)            { return DD(draw_data)->Valid; }

int32_t IGSHARP_CALL IGSharp_DrawData_GetFrameCount(IGSharp_DrawData* draw_data)
{ return DD(draw_data)->FrameCount; }

int32_t IGSHARP_CALL IGSharp_DrawData_GetCmdListsCount(IGSharp_DrawData* draw_data)    { return DD(draw_data)->CmdLists.Size; }
int32_t IGSHARP_CALL IGSharp_DrawData_GetTotalIdxCount(IGSharp_DrawData* draw_data)    { return DD(draw_data)->TotalIdxCount; }
int32_t IGSHARP_CALL IGSharp_DrawData_GetTotalVtxCount(IGSharp_DrawData* draw_data)    { return DD(draw_data)->TotalVtxCount; }

IGSharp_DrawList* IGSHARP_CALL IGSharp_DrawData_GetCmdList(IGSharp_DrawData* draw_data, int32_t index)
{
    ImDrawData* d = DD(draw_data);
    if (index < 0 || index >= d->CmdLists.Size) return nullptr;
    return d->CmdLists[index];
}

IGSharp_Vec2 IGSHARP_CALL IGSharp_DrawData_GetDisplayPos(IGSharp_DrawData* draw_data)       { return FromImVec2(DD(draw_data)->DisplayPos); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_DrawData_GetDisplaySize(IGSharp_DrawData* draw_data)      { return FromImVec2(DD(draw_data)->DisplaySize); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_DrawData_GetFramebufferScale(IGSharp_DrawData* draw_data) { return FromImVec2(DD(draw_data)->FramebufferScale); }
IGSharp_Viewport* IGSHARP_CALL IGSharp_DrawData_GetOwnerViewport(IGSharp_DrawData* draw_data)    { return DD(draw_data)->OwnerViewport; }

// ImDrawData: Textures list (ImVector<ImTextureData*>* — the pointer itself may be NULL)

int32_t IGSHARP_CALL IGSharp_DrawData_GetTexturesCount(IGSharp_DrawData* draw_data)
{
    ImVector<ImTextureData*>* t = DD(draw_data)->Textures;
    return t ? t->Size : 0;
}

IGSharp_TextureData** IGSHARP_CALL IGSharp_DrawData_GetTexturesData(IGSharp_DrawData* draw_data)
{
    ImVector<ImTextureData*>* t = DD(draw_data)->Textures;
    return t ? t->Data : nullptr;
}

IGSharp_TextureList* IGSHARP_CALL IGSharp_DrawData_GetTextures(IGSharp_DrawData* draw_data)              { return DD(draw_data)->Textures; }
void IGSHARP_CALL IGSharp_DrawData_SetTextures(IGSharp_DrawData* draw_data, IGSharp_TextureList* textures) { DD(draw_data)->Textures = (ImVector<ImTextureData*>*)textures; }

void IGSHARP_CALL IGSharp_DrawData_Clear(IGSharp_DrawData* draw_data)               { DD(draw_data)->Clear(); }
void IGSHARP_CALL IGSharp_DrawData_AddDrawList(IGSharp_DrawData* draw_data, IGSharp_DrawList* draw_list) { DD(draw_data)->AddDrawList(DL(draw_list)); }
void IGSHARP_CALL IGSharp_DrawData_DeIndexAllBuffers(IGSharp_DrawData* draw_data)   { DD(draw_data)->DeIndexAllBuffers(); }
void IGSHARP_CALL IGSharp_DrawData_ScaleClipRects(IGSharp_DrawData* draw_data, IGSharp_Vec2 fb_scale) { DD(draw_data)->ScaleClipRects(ToImVec2(fb_scale)); }

//-----------------------------------------------------------------------------
// [SECTION] Texture API (ImTextureFormat, ImTextureStatus, ImTextureRect, ImTextureData)
//-----------------------------------------------------------------------------

// ImTextureData accessors

int32_t IGSHARP_CALL IGSharp_TextureData_GetUniqueID(IGSharp_TextureData* tex_data)        { return TD(tex_data)->UniqueID; }
int32_t IGSHARP_CALL IGSharp_TextureData_GetStatus(IGSharp_TextureData* tex_data)          { return (int32_t)TD(tex_data)->Status; }
void* IGSHARP_CALL IGSharp_TextureData_GetBackendUserData(IGSharp_TextureData* tex_data) { return TD(tex_data)->BackendUserData; }
void IGSHARP_CALL IGSharp_TextureData_SetBackendUserData(IGSharp_TextureData* tex_data, void* backend_user_data) { TD(tex_data)->BackendUserData = backend_user_data; }
uint64_t IGSHARP_CALL IGSharp_TextureData_GetTexID(IGSharp_TextureData* tex_data) { return (uint64_t)TD(tex_data)->TexID; }
int32_t IGSHARP_CALL IGSharp_TextureData_GetFormat(IGSharp_TextureData* tex_data)          { return (int32_t)TD(tex_data)->Format; }
int32_t IGSHARP_CALL IGSharp_TextureData_GetWidth(IGSharp_TextureData* tex_data)           { return TD(tex_data)->Width; }
int32_t IGSHARP_CALL IGSharp_TextureData_GetHeight(IGSharp_TextureData* tex_data)          { return TD(tex_data)->Height; }
int32_t IGSHARP_CALL IGSharp_TextureData_GetBytesPerPixel(IGSharp_TextureData* tex_data)   { return TD(tex_data)->BytesPerPixel; }
uint8_t* IGSHARP_CALL IGSharp_TextureData_GetPixels(IGSharp_TextureData* tex_data) { return TD(tex_data)->Pixels; }

void IGSHARP_CALL IGSharp_TextureData_GetUsedRect(IGSharp_TextureData* tex_data, uint16_t* x, uint16_t* y, uint16_t* w, uint16_t* h)
{
    const ImTextureRect& r = TD(tex_data)->UsedRect;
    if (x) *x = r.x; if (y) *y = r.y; if (w) *w = r.w; if (h) *h = r.h;
}

void IGSHARP_CALL IGSharp_TextureData_GetUpdateRect(IGSharp_TextureData* tex_data, uint16_t* x, uint16_t* y, uint16_t* w, uint16_t* h)
{
    const ImTextureRect& r = TD(tex_data)->UpdateRect;
    if (x) *x = r.x; if (y) *y = r.y; if (w) *w = r.w; if (h) *h = r.h;
}

// Individual update rectangles a backend must apply when Status == WantUpdates (the GetUpdateRect above is their bounding box).

int32_t IGSHARP_CALL IGSharp_TextureData_GetUpdatesCount(IGSharp_TextureData* tex_data) { return TD(tex_data)->Updates.Size; }

void IGSHARP_CALL IGSharp_TextureData_GetUpdate(IGSharp_TextureData* tex_data, int32_t index, uint16_t* x, uint16_t* y, uint16_t* w, uint16_t* h)
{
    if (!tex_data || index < 0 || index >= TD(tex_data)->Updates.Size)
    {
        if (x) *x = 0; if (y) *y = 0; if (w) *w = 0; if (h) *h = 0;
        return;
    }
    const ImTextureRect& r = TD(tex_data)->Updates[index];
    if (x) *x = r.x; if (y) *y = r.y; if (w) *w = r.w; if (h) *h = r.h;
}

int32_t IGSHARP_CALL IGSharp_TextureData_GetUnusedFrames(IGSharp_TextureData* tex_data) { return TD(tex_data)->UnusedFrames; }
uint16_t IGSHARP_CALL IGSharp_TextureData_GetRefCount(IGSharp_TextureData* tex_data)     { return TD(tex_data)->RefCount; }
bool IGSHARP_CALL IGSharp_TextureData_GetUseColors(IGSharp_TextureData* tex_data)    { return TD(tex_data)->UseColors; }

// Methods

void IGSHARP_CALL IGSharp_TextureData_AllocatePixels(IGSharp_TextureData* tex_data, int32_t format, int32_t w, int32_t h) { TD(tex_data)->Create((ImTextureFormat)format, w, h); }
void IGSHARP_CALL IGSharp_TextureData_DestroyPixels(IGSharp_TextureData* tex_data)      { TD(tex_data)->DestroyPixels(); }
void* IGSHARP_CALL IGSharp_TextureData_GetPixelsPtr(IGSharp_TextureData* tex_data)       { return TD(tex_data)->GetPixels(); }
void* IGSHARP_CALL IGSharp_TextureData_GetPixelsAt(IGSharp_TextureData* tex_data, int32_t x, int32_t y) { return TD(tex_data)->GetPixelsAt(x, y); }
int32_t IGSHARP_CALL IGSharp_TextureData_GetSizeInBytes(IGSharp_TextureData* tex_data)     { return TD(tex_data)->GetSizeInBytes(); }
int32_t IGSHARP_CALL IGSharp_TextureData_GetPitch(IGSharp_TextureData* tex_data)           { return TD(tex_data)->GetPitch(); }
void IGSHARP_CALL IGSharp_TextureData_SetTexID(IGSharp_TextureData* tex_data, uint64_t tex_id) { TD(tex_data)->SetTexID((ImTextureID)tex_id); }
void IGSHARP_CALL IGSharp_TextureData_SetStatus(IGSharp_TextureData* tex_data, int32_t status) { TD(tex_data)->SetStatus((ImTextureStatus)status); }

//-----------------------------------------------------------------------------
// [SECTION] Font API (ImFontConfig, ImFontGlyph, ImFontAtlasFlags, ImFontAtlas, ImFontGlyphRangesBuilder, ImFont)
//-----------------------------------------------------------------------------

// ImFontConfig (accessors)

IGSharp_FontConfig* IGSHARP_CALL IGSharp_FontConfig_Create(void)        { return IM_NEW(ImFontConfig)(); }
void IGSHARP_CALL IGSharp_FontConfig_Destroy(IGSharp_FontConfig* cfg)  { IM_DELETE(FC(cfg)); }
const char* IGSHARP_CALL IGSharp_FontConfig_GetName(IGSharp_FontConfig* cfg)              { return FC(cfg)->Name; }

void IGSHARP_CALL IGSharp_FontConfig_SetName(IGSharp_FontConfig* cfg, const char* name)
{
    ImFontConfig* c = FC(cfg);
    if (name == nullptr) { c->Name[0] = '\0'; return; }
    const size_t cap = sizeof(c->Name);
    size_t i = 0;
    for (; i + 1 < cap && name[i] != '\0'; i++)
        c->Name[i] = name[i];
    c->Name[i] = '\0';
}

void* IGSHARP_CALL IGSharp_FontConfig_GetFontData(IGSharp_FontConfig* cfg)          { return FC(cfg)->FontData; }
void IGSHARP_CALL IGSharp_FontConfig_SetFontData(IGSharp_FontConfig* cfg, void* font_data) { FC(cfg)->FontData = font_data; }
int32_t IGSHARP_CALL IGSharp_FontConfig_GetFontDataSize(IGSharp_FontConfig* cfg)      { return FC(cfg)->FontDataSize; }
void IGSHARP_CALL IGSharp_FontConfig_SetFontDataSize(IGSharp_FontConfig* cfg, int32_t font_data_size) { FC(cfg)->FontDataSize = font_data_size; }
bool IGSHARP_CALL IGSharp_FontConfig_GetFontDataOwnedByAtlas(IGSharp_FontConfig* cfg) { return FC(cfg)->FontDataOwnedByAtlas; }
void IGSHARP_CALL IGSharp_FontConfig_SetFontDataOwnedByAtlas(IGSharp_FontConfig* cfg, bool value) { FC(cfg)->FontDataOwnedByAtlas = value; }
bool IGSHARP_CALL IGSharp_FontConfig_GetMergeMode(IGSharp_FontConfig* cfg)         { return FC(cfg)->MergeMode; }
void IGSHARP_CALL IGSharp_FontConfig_SetMergeMode(IGSharp_FontConfig* cfg, bool value) { FC(cfg)->MergeMode = value; }
bool IGSHARP_CALL IGSharp_FontConfig_GetPixelSnapH(IGSharp_FontConfig* cfg)        { return FC(cfg)->PixelSnapH; }
void IGSHARP_CALL IGSharp_FontConfig_SetPixelSnapH(IGSharp_FontConfig* cfg, bool value) { FC(cfg)->PixelSnapH = value; }
int32_t IGSHARP_CALL IGSharp_FontConfig_GetOversampleH(IGSharp_FontConfig* cfg)       { return (int32_t)FC(cfg)->OversampleH; }
void IGSHARP_CALL IGSharp_FontConfig_SetOversampleH(IGSharp_FontConfig* cfg, int32_t value) { FC(cfg)->OversampleH = (ImS8)value; }
int32_t IGSHARP_CALL IGSharp_FontConfig_GetOversampleV(IGSharp_FontConfig* cfg)       { return (int32_t)FC(cfg)->OversampleV; }
void IGSHARP_CALL IGSharp_FontConfig_SetOversampleV(IGSharp_FontConfig* cfg, int32_t value) { FC(cfg)->OversampleV = (ImS8)value; }
uint16_t IGSHARP_CALL IGSharp_FontConfig_GetEllipsisChar(IGSharp_FontConfig* cfg)   { return (uint16_t)FC(cfg)->EllipsisChar; }
void IGSHARP_CALL IGSharp_FontConfig_SetEllipsisChar(IGSharp_FontConfig* cfg, uint16_t value) { FC(cfg)->EllipsisChar = (ImWchar)value; }
float IGSHARP_CALL IGSharp_FontConfig_GetSizePixels(IGSharp_FontConfig* cfg)        { return FC(cfg)->SizePixels; }
void IGSHARP_CALL IGSharp_FontConfig_SetSizePixels(IGSharp_FontConfig* cfg, float value) { FC(cfg)->SizePixels = value; }
const uint16_t* IGSHARP_CALL IGSharp_FontConfig_GetGlyphRanges(IGSharp_FontConfig* cfg) { return (const uint16_t*)FC(cfg)->GlyphRanges; }
void IGSHARP_CALL IGSharp_FontConfig_SetGlyphRanges(IGSharp_FontConfig* cfg, const uint16_t* ranges) { FC(cfg)->GlyphRanges = (const ImWchar*)ranges; }
const uint16_t* IGSHARP_CALL IGSharp_FontConfig_GetGlyphExcludeRanges(IGSharp_FontConfig* cfg) { return (const uint16_t*)FC(cfg)->GlyphExcludeRanges; }
void IGSHARP_CALL IGSharp_FontConfig_SetGlyphExcludeRanges(IGSharp_FontConfig* cfg, const uint16_t* ranges) { FC(cfg)->GlyphExcludeRanges = (const ImWchar*)ranges; }
IGSharp_Vec2 IGSHARP_CALL IGSharp_FontConfig_GetGlyphOffset(IGSharp_FontConfig* cfg)      { return FromImVec2(FC(cfg)->GlyphOffset); }
void IGSHARP_CALL IGSharp_FontConfig_SetGlyphOffset(IGSharp_FontConfig* cfg, IGSharp_Vec2 value) { FC(cfg)->GlyphOffset = ToImVec2(value); }
float IGSHARP_CALL IGSharp_FontConfig_GetGlyphMinAdvanceX(IGSharp_FontConfig* cfg)  { return FC(cfg)->GlyphMinAdvanceX; }
void IGSHARP_CALL IGSharp_FontConfig_SetGlyphMinAdvanceX(IGSharp_FontConfig* cfg, float value) { FC(cfg)->GlyphMinAdvanceX = value; }
float IGSHARP_CALL IGSharp_FontConfig_GetGlyphMaxAdvanceX(IGSharp_FontConfig* cfg)  { return FC(cfg)->GlyphMaxAdvanceX; }
void IGSHARP_CALL IGSharp_FontConfig_SetGlyphMaxAdvanceX(IGSharp_FontConfig* cfg, float value) { FC(cfg)->GlyphMaxAdvanceX = value; }
float IGSHARP_CALL IGSharp_FontConfig_GetGlyphExtraAdvanceX(IGSharp_FontConfig* cfg) { return FC(cfg)->GlyphExtraAdvanceX; }
void IGSHARP_CALL IGSharp_FontConfig_SetGlyphExtraAdvanceX(IGSharp_FontConfig* cfg, float value) { FC(cfg)->GlyphExtraAdvanceX = value; }
uint32_t IGSHARP_CALL IGSharp_FontConfig_GetFontNo(IGSharp_FontConfig* cfg)           { return (uint32_t)FC(cfg)->FontNo; }
void IGSHARP_CALL IGSharp_FontConfig_SetFontNo(IGSharp_FontConfig* cfg, uint32_t value) { FC(cfg)->FontNo = (ImU32)value; }
uint32_t IGSHARP_CALL IGSharp_FontConfig_GetFontLoaderFlags(IGSharp_FontConfig* cfg)  { return FC(cfg)->FontLoaderFlags; }
void IGSHARP_CALL IGSharp_FontConfig_SetFontLoaderFlags(IGSharp_FontConfig* cfg, uint32_t value) { FC(cfg)->FontLoaderFlags = value; }
float IGSHARP_CALL IGSharp_FontConfig_GetRasterizerMultiply(IGSharp_FontConfig* cfg) { return FC(cfg)->RasterizerMultiply; }
void IGSHARP_CALL IGSharp_FontConfig_SetRasterizerMultiply(IGSharp_FontConfig* cfg, float value) { FC(cfg)->RasterizerMultiply = value; }
float IGSHARP_CALL IGSharp_FontConfig_GetRasterizerDensity(IGSharp_FontConfig* cfg) { return FC(cfg)->RasterizerDensity; }
void IGSHARP_CALL IGSharp_FontConfig_SetRasterizerDensity(IGSharp_FontConfig* cfg, float value) { FC(cfg)->RasterizerDensity = value; }
float IGSHARP_CALL IGSharp_FontConfig_GetExtraSizeScale(IGSharp_FontConfig* cfg)    { return FC(cfg)->ExtraSizeScale; }
void IGSHARP_CALL IGSharp_FontConfig_SetExtraSizeScale(IGSharp_FontConfig* cfg, float value) { FC(cfg)->ExtraSizeScale = value; }

// ImFontGlyph (accessors)

bool IGSHARP_CALL IGSharp_FontGlyph_GetColored(IGSharp_FontGlyph* glyph)      { return ((ImFontGlyph*)glyph)->Colored != 0; }
bool IGSHARP_CALL IGSharp_FontGlyph_GetVisible(IGSharp_FontGlyph* glyph)      { return ((ImFontGlyph*)glyph)->Visible != 0; }
int32_t IGSHARP_CALL IGSharp_FontGlyph_GetSourceIdx(IGSharp_FontGlyph* glyph)    { return (int32_t)((ImFontGlyph*)glyph)->SourceIdx; }
uint32_t IGSHARP_CALL IGSharp_FontGlyph_GetCodepoint(IGSharp_FontGlyph* glyph) { return ((ImFontGlyph*)glyph)->Codepoint; }
float IGSHARP_CALL IGSharp_FontGlyph_GetAdvanceX(IGSharp_FontGlyph* glyph)     { return ((ImFontGlyph*)glyph)->AdvanceX; }
float IGSHARP_CALL IGSharp_FontGlyph_GetX0(IGSharp_FontGlyph* glyph)           { return ((ImFontGlyph*)glyph)->X0; }
float IGSHARP_CALL IGSharp_FontGlyph_GetY0(IGSharp_FontGlyph* glyph)           { return ((ImFontGlyph*)glyph)->Y0; }
float IGSHARP_CALL IGSharp_FontGlyph_GetX1(IGSharp_FontGlyph* glyph)           { return ((ImFontGlyph*)glyph)->X1; }
float IGSHARP_CALL IGSharp_FontGlyph_GetY1(IGSharp_FontGlyph* glyph)           { return ((ImFontGlyph*)glyph)->Y1; }
float IGSHARP_CALL IGSharp_FontGlyph_GetU0(IGSharp_FontGlyph* glyph)           { return ((ImFontGlyph*)glyph)->U0; }
float IGSHARP_CALL IGSharp_FontGlyph_GetV0(IGSharp_FontGlyph* glyph)           { return ((ImFontGlyph*)glyph)->V0; }
float IGSHARP_CALL IGSharp_FontGlyph_GetU1(IGSharp_FontGlyph* glyph)           { return ((ImFontGlyph*)glyph)->U1; }
float IGSHARP_CALL IGSharp_FontGlyph_GetV1(IGSharp_FontGlyph* glyph)           { return ((ImFontGlyph*)glyph)->V1; }
int32_t IGSHARP_CALL IGSharp_FontGlyph_GetPackId(IGSharp_FontGlyph* glyph)       { return ((ImFontGlyph*)glyph)->PackId; }

// ImFontGlyphRangesBuilder

IGSharp_FontGlyphRangesBuilder* IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_Create(void)        { return IM_NEW(ImFontGlyphRangesBuilder)(); }
void IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_Destroy(IGSharp_FontGlyphRangesBuilder* builder) { IM_DELETE((ImFontGlyphRangesBuilder*)builder); }
void IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_Clear(IGSharp_FontGlyphRangesBuilder* builder)  { ((ImFontGlyphRangesBuilder*)builder)->Clear(); }
bool IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_GetBit(IGSharp_FontGlyphRangesBuilder* builder, size_t n) { return ((ImFontGlyphRangesBuilder*)builder)->GetBit(n); }
void IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_SetBit(IGSharp_FontGlyphRangesBuilder* builder, size_t n) { ((ImFontGlyphRangesBuilder*)builder)->SetBit(n); }
void IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_AddChar(IGSharp_FontGlyphRangesBuilder* builder, uint16_t c) { ((ImFontGlyphRangesBuilder*)builder)->AddChar((ImWchar)c); }

void IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_AddText(IGSharp_FontGlyphRangesBuilder* builder, const char* text, size_t text_length)
{
    text = TextBegin(text, text_length); ((ImFontGlyphRangesBuilder*)builder)->AddText(text, TextEnd(text, text_length)); }

void IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_AddRanges(IGSharp_FontGlyphRangesBuilder* builder, const uint16_t* ranges)
{ ((ImFontGlyphRangesBuilder*)builder)->AddRanges((const ImWchar*)ranges); }

// Copies a prefix and returns the required size; only a complete copy is valid glyph ranges.

int32_t IGSHARP_CALL IGSharp_FontGlyphRangesBuilder_BuildRanges(IGSharp_FontGlyphRangesBuilder* builder, uint16_t* out_ranges, int32_t out_ranges_capacity)
{
    ImVector<ImWchar> tmp;
    ((ImFontGlyphRangesBuilder*)builder)->BuildRanges(&tmp);
    int32_t count = tmp.Size;
    if (!out_ranges || out_ranges_capacity <= 0)
        return count;
    int32_t copy_count = count < out_ranges_capacity ? count : out_ranges_capacity;
    for (int32_t i = 0; i < copy_count; i++)
        out_ranges[i] = (uint16_t)tmp[i];
    return count;
}

// ImFontAtlas

IGSharp_FontAtlas* IGSHARP_CALL IGSharp_FontAtlas_Create(void)                { return IM_NEW(ImFontAtlas)(); }
void IGSHARP_CALL IGSharp_FontAtlas_Destroy(IGSharp_FontAtlas* atlas)        { IM_DELETE((ImFontAtlas*)atlas); }

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFont(IGSharp_FontAtlas* atlas, const IGSharp_FontConfig* font_cfg)
{ return ((ImFontAtlas*)atlas)->AddFont((const ImFontConfig*)font_cfg); }

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontDefault(IGSharp_FontAtlas* atlas, const IGSharp_FontConfig* font_cfg)
{ return ((ImFontAtlas*)atlas)->AddFontDefault((const ImFontConfig*)font_cfg); }

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontDefaultVector(IGSharp_FontAtlas* atlas, const IGSharp_FontConfig* font_cfg)
{ return ((ImFontAtlas*)atlas)->AddFontDefaultVector((const ImFontConfig*)font_cfg); }

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontDefaultBitmap(IGSharp_FontAtlas* atlas, const IGSharp_FontConfig* font_cfg)
{ return ((ImFontAtlas*)atlas)->AddFontDefaultBitmap((const ImFontConfig*)font_cfg); }

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromFileTTF(IGSharp_FontAtlas* atlas, const char* filename, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges)
{ ImFontConfig cfg = font_cfg ? *font_cfg : ImFontConfig(); cfg.FontData = nullptr; cfg.FontDataOwnedByAtlas = true; cfg.Flags |= ImFontFlags_NoLoadError; return atlas->AddFontFromFileTTF(filename, size_pixels, &cfg, (const ImWchar*)glyph_ranges); }

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryCompressedTTF(IGSharp_FontAtlas* atlas, const void* compressed_data, int32_t compressed_size, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges)
{
    if (!compressed_data || compressed_size <= 0) return nullptr;
    ImFontConfig cfg = font_cfg ? *font_cfg : ImFontConfig();
    cfg.FontData = nullptr;
    cfg.Flags |= ImFontFlags_NoLoadError;
    return ((ImFontAtlas*)atlas)->AddFontFromMemoryCompressedTTF(compressed_data, compressed_size, size_pixels, &cfg, (const ImWchar*)glyph_ranges);
}

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryCompressedBase85TTF(IGSharp_FontAtlas* atlas, const char* compressed_data_base85, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges)
{
    if (!compressed_data_base85 || compressed_data_base85[0] == '\0') return nullptr;
    ImFontConfig cfg = font_cfg ? *font_cfg : ImFontConfig();
    cfg.FontData = nullptr;
    cfg.Flags |= ImFontFlags_NoLoadError;
    return ((ImFontAtlas*)atlas)->AddFontFromMemoryCompressedBase85TTF(compressed_data_base85, size_pixels, &cfg, (const ImWchar*)glyph_ranges);
}

void IGSHARP_CALL IGSharp_FontAtlas_RemoveFont(IGSharp_FontAtlas* atlas, IGSharp_Font* font)
{ ((ImFontAtlas*)atlas)->RemoveFont((ImFont*)font); }

void IGSHARP_CALL IGSharp_FontAtlas_Clear(IGSharp_FontAtlas* atlas)       { ((ImFontAtlas*)atlas)->Clear(); }

void IGSHARP_CALL IGSharp_FontAtlas_CompactCache(IGSharp_FontAtlas* atlas)
{ ((ImFontAtlas*)atlas)->CompactCache(); }

void IGSHARP_CALL IGSharp_FontAtlas_SetFontLoader(IGSharp_FontAtlas* atlas, const IGSharp_FontLoader* font_loader)
{ ((ImFontAtlas*)atlas)->SetFontLoader((const ImFontLoader*)font_loader); }

void IGSHARP_CALL IGSharp_FontAtlas_ClearInputData(IGSharp_FontAtlas* atlas)
{ ((ImFontAtlas*)atlas)->ClearInputData(); }

void IGSHARP_CALL IGSharp_FontAtlas_ClearFonts(IGSharp_FontAtlas* atlas)  { ((ImFontAtlas*)atlas)->ClearFonts(); }

void IGSHARP_CALL IGSharp_FontAtlas_ClearTexData(IGSharp_FontAtlas* atlas)
{ ((ImFontAtlas*)atlas)->ClearTexData(); }

// --- Glyph Ranges ---

const uint16_t* IGSHARP_CALL IGSharp_FontAtlas_GetGlyphRangesDefault(IGSharp_FontAtlas* atlas)
{ return (const uint16_t*)((ImFontAtlas*)atlas)->GetGlyphRangesDefault(); }

int32_t IGSHARP_CALL IGSharp_FontAtlas_AddCustomRect(IGSharp_FontAtlas* atlas, int32_t width, int32_t height, IGSharp_FontAtlasRect* out_r)
{ return ((ImFontAtlas*)atlas)->AddCustomRect(width, height, reinterpret_cast<ImFontAtlasRect*>(out_r)); }

void IGSHARP_CALL IGSharp_FontAtlas_RemoveCustomRect(IGSharp_FontAtlas* atlas, int32_t id)
{ ((ImFontAtlas*)atlas)->RemoveCustomRect(id); }

bool IGSHARP_CALL IGSharp_FontAtlas_GetCustomRect(IGSharp_FontAtlas* atlas, int32_t id, IGSharp_FontAtlasRect* out_r)
{ return ((ImFontAtlas*)atlas)->GetCustomRect(id, reinterpret_cast<ImFontAtlasRect*>(out_r)); }

// ImFontAtlas member field accessors

int32_t IGSHARP_CALL IGSharp_FontAtlas_GetFlags(IGSharp_FontAtlas* atlas)                 { return (int32_t)((ImFontAtlas*)atlas)->Flags; }
void IGSHARP_CALL IGSharp_FontAtlas_SetFlags(IGSharp_FontAtlas* atlas, int32_t flags)      { ((ImFontAtlas*)atlas)->Flags = (ImFontAtlasFlags)flags; }
int32_t IGSHARP_CALL IGSharp_FontAtlas_GetTexDesiredFormat(IGSharp_FontAtlas* atlas)      { return (int32_t)((ImFontAtlas*)atlas)->TexDesiredFormat; }
void IGSHARP_CALL IGSharp_FontAtlas_SetTexDesiredFormat(IGSharp_FontAtlas* atlas, int32_t format) { ((ImFontAtlas*)atlas)->TexDesiredFormat = (ImTextureFormat)format; }
int32_t IGSHARP_CALL IGSharp_FontAtlas_GetTexGlyphPadding(IGSharp_FontAtlas* atlas)       { return ((ImFontAtlas*)atlas)->TexGlyphPadding; }
void IGSHARP_CALL IGSharp_FontAtlas_SetTexGlyphPadding(IGSharp_FontAtlas* atlas, int32_t padding) { ((ImFontAtlas*)atlas)->TexGlyphPadding = padding; }
int32_t IGSHARP_CALL IGSharp_FontAtlas_GetTexMinWidth(IGSharp_FontAtlas* atlas)           { return ((ImFontAtlas*)atlas)->TexMinWidth; }
void IGSHARP_CALL IGSharp_FontAtlas_SetTexMinWidth(IGSharp_FontAtlas* atlas, int32_t width){ ((ImFontAtlas*)atlas)->TexMinWidth = width; }
int32_t IGSHARP_CALL IGSharp_FontAtlas_GetTexMinHeight(IGSharp_FontAtlas* atlas)          { return ((ImFontAtlas*)atlas)->TexMinHeight; }
void IGSHARP_CALL IGSharp_FontAtlas_SetTexMinHeight(IGSharp_FontAtlas* atlas, int32_t height) { ((ImFontAtlas*)atlas)->TexMinHeight = height; }
int32_t IGSHARP_CALL IGSharp_FontAtlas_GetTexMaxWidth(IGSharp_FontAtlas* atlas)           { return ((ImFontAtlas*)atlas)->TexMaxWidth; }
void IGSHARP_CALL IGSharp_FontAtlas_SetTexMaxWidth(IGSharp_FontAtlas* atlas, int32_t width){ ((ImFontAtlas*)atlas)->TexMaxWidth = width; }
int32_t IGSHARP_CALL IGSharp_FontAtlas_GetTexMaxHeight(IGSharp_FontAtlas* atlas)          { return ((ImFontAtlas*)atlas)->TexMaxHeight; }
void IGSHARP_CALL IGSharp_FontAtlas_SetTexMaxHeight(IGSharp_FontAtlas* atlas, int32_t height) { ((ImFontAtlas*)atlas)->TexMaxHeight = height; }
void* IGSHARP_CALL IGSharp_FontAtlas_GetUserData(IGSharp_FontAtlas* atlas)             { return ((ImFontAtlas*)atlas)->UserData; }
void IGSHARP_CALL IGSharp_FontAtlas_SetUserData(IGSharp_FontAtlas* atlas, void* user_data) { ((ImFontAtlas*)atlas)->UserData = user_data; }

// Output

uint64_t IGSHARP_CALL IGSharp_FontAtlas_GetTexID(IGSharp_FontAtlas* atlas)   { return (uint64_t)((ImFontAtlas*)atlas)->TexRef.GetTexID(); }
IGSharp_TextureData* IGSHARP_CALL IGSharp_FontAtlas_GetTexData(IGSharp_FontAtlas* atlas)              { return ((ImFontAtlas*)atlas)->TexData; }
bool IGSHARP_CALL IGSharp_FontAtlas_GetTexPixelsUseColors(IGSharp_FontAtlas* atlas)    { return ((ImFontAtlas*)atlas)->TexPixelsUseColors; }
void IGSHARP_CALL IGSharp_FontAtlas_SetTexPixelsUseColors(IGSharp_FontAtlas* atlas, bool v) { ((ImFontAtlas*)atlas)->TexPixelsUseColors = v; }
IGSharp_Vec2 IGSHARP_CALL IGSharp_FontAtlas_GetTexUvScale(IGSharp_FontAtlas* atlas)    { return FromImVec2(((ImFontAtlas*)atlas)->TexUvScale); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_FontAtlas_GetTexUvWhitePixel(IGSharp_FontAtlas* atlas) { return FromImVec2(((ImFontAtlas*)atlas)->TexUvWhitePixel); }
int32_t IGSHARP_CALL IGSharp_FontAtlas_GetFontCount(IGSharp_FontAtlas* atlas){ return ((ImFontAtlas*)atlas)->Fonts.Size; }

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_GetFont(IGSharp_FontAtlas* atlas, int32_t index)
{
    ImFontAtlas* a = (ImFontAtlas*)atlas;
    if (index < 0 || index >= a->Fonts.Size) return nullptr;
    return a->Fonts[index];
}

bool IGSHARP_CALL IGSharp_FontAtlas_GetTexIsBuilt(IGSharp_FontAtlas* atlas)            { return ((ImFontAtlas*)atlas)->TexIsBuilt; }
bool IGSHARP_CALL IGSharp_FontAtlas_GetLocked(IGSharp_FontAtlas* atlas)               { return ((ImFontAtlas*)atlas)->Locked; }
bool IGSHARP_CALL IGSharp_FontAtlas_GetRendererHasTextures(IGSharp_FontAtlas* atlas)  { return ((ImFontAtlas*)atlas)->RendererHasTextures; }
const char* IGSHARP_CALL IGSharp_FontAtlas_GetFontLoaderName(IGSharp_FontAtlas* atlas){ return ((ImFontAtlas*)atlas)->FontLoaderName; }
uint32_t IGSHARP_CALL IGSharp_FontAtlas_GetFontLoaderFlags(IGSharp_FontAtlas* atlas)            { return ((ImFontAtlas*)atlas)->FontLoaderFlags; }
void IGSHARP_CALL IGSharp_FontAtlas_SetFontLoaderFlags(IGSharp_FontAtlas* atlas, uint32_t flags){ ((ImFontAtlas*)atlas)->FontLoaderFlags = flags; }

// ImFontBaked accessors & methods

IGSharp_FontGlyph* IGSHARP_CALL IGSharp_FontBaked_FindGlyph(IGSharp_FontBaked* baked, uint16_t c)
{ return ((ImFontBaked*)baked)->FindGlyph((ImWchar)c); }

IGSharp_FontGlyph* IGSHARP_CALL IGSharp_FontBaked_FindGlyphNoFallback(IGSharp_FontBaked* baked, uint16_t c)
{ return ((ImFontBaked*)baked)->FindGlyphNoFallback((ImWchar)c); }

float IGSHARP_CALL IGSharp_FontBaked_GetCharAdvance(IGSharp_FontBaked* baked, uint16_t c)
{ return ((ImFontBaked*)baked)->GetCharAdvance((ImWchar)c); }

bool IGSHARP_CALL IGSharp_FontBaked_IsGlyphLoaded(IGSharp_FontBaked* baked, uint16_t c)
{ return ((ImFontBaked*)baked)->IsGlyphLoaded((ImWchar)c); }

float IGSHARP_CALL IGSharp_FontBaked_GetSize(IGSharp_FontBaked* baked)             { return ((ImFontBaked*)baked)->Size; }
float IGSHARP_CALL IGSharp_FontBaked_GetAscent(IGSharp_FontBaked* baked)           { return ((ImFontBaked*)baked)->Ascent; }
float IGSHARP_CALL IGSharp_FontBaked_GetDescent(IGSharp_FontBaked* baked)          { return ((ImFontBaked*)baked)->Descent; }
float IGSHARP_CALL IGSharp_FontBaked_GetFallbackAdvanceX(IGSharp_FontBaked* baked) { return ((ImFontBaked*)baked)->FallbackAdvanceX; }
float IGSHARP_CALL IGSharp_FontBaked_GetRasterizerDensity(IGSharp_FontBaked* baked) { return ((ImFontBaked*)baked)->RasterizerDensity; }
int32_t IGSHARP_CALL IGSharp_FontBaked_GetGlyphsCount(IGSharp_FontBaked* baked)       { return ((ImFontBaked*)baked)->Glyphs.Size; }
IGSharp_FontGlyph* IGSHARP_CALL IGSharp_FontBaked_GetGlyph(IGSharp_FontBaked* baked, int32_t index)
{
    if (!baked || index < 0 || index >= ((ImFontBaked*)baked)->Glyphs.Size) return nullptr;
    return &((ImFontBaked*)baked)->Glyphs[index];
}
void IGSHARP_CALL IGSharp_FontBaked_ClearOutputData(IGSharp_FontBaked* baked)      { ((ImFontBaked*)baked)->ClearOutputData(); }

// ImFont accessors & methods

bool IGSHARP_CALL IGSharp_Font_IsGlyphInFont(IGSharp_Font* font, uint16_t c)
{ return FONT(font)->IsGlyphInFont((ImWchar)c); }

bool IGSHARP_CALL IGSharp_Font_IsLoaded(IGSharp_Font* font)              { return FONT(font)->IsLoaded(); }
const char* IGSHARP_CALL IGSharp_Font_GetDebugName(IGSharp_Font* font)   { return FONT(font)->GetDebugName(); }

IGSharp_FontBaked* IGSHARP_CALL IGSharp_Font_GetFontBaked(IGSharp_Font* font, float font_size, float density)
{ return FONT(font)->GetFontBaked(font_size, density); }

IGSharp_Vec2 IGSHARP_CALL IGSharp_Font_CalcTextSizeA(IGSharp_Font* font, float size, float max_width, float wrap_width, const char* text_begin, size_t text_length, size_t* out_remaining)
{
    text_begin = TextBegin(text_begin, text_length);
    const char* remaining = text_begin;
    ImVec2 result = FONT(font)->CalcTextSizeA(size, max_width, wrap_width, text_begin, TextEnd(text_begin, text_length), &remaining);
    if (out_remaining) *out_remaining = (size_t)(remaining - text_begin);
    return FromImVec2(result);
}

size_t IGSHARP_CALL IGSharp_Font_CalcWordWrapPosition(IGSharp_Font* font, float size, const char* text, size_t text_length, float wrap_width)
{
    text = TextBegin(text, text_length); return (size_t)(FONT(font)->CalcWordWrapPosition(size, text, TextEnd(text, text_length), wrap_width) - text); }

void IGSHARP_CALL IGSharp_Font_RenderChar(IGSharp_Font* font, IGSharp_DrawList* draw_list, float size, IGSharp_Vec2 pos, uint32_t col, uint16_t c, const IGSharp_Vec4* cpu_fine_clip)
{
    ImVec4 clip;
    const ImVec4* clip_ptr = nullptr;
    if (cpu_fine_clip) { clip = ToImVec4(*cpu_fine_clip); clip_ptr = &clip; }
    FONT(font)->RenderChar((ImDrawList*)draw_list, size, ToImVec2(pos), (ImU32)col, (ImWchar)c, clip_ptr);
}

void IGSHARP_CALL IGSharp_Font_RenderText(IGSharp_Font* font, IGSharp_DrawList* draw_list, float size, IGSharp_Vec2 pos, uint32_t col, IGSharp_Vec4 clip_rect, const char* text_begin, size_t text_length, float wrap_width, int32_t flags)
{
    text_begin = TextBegin(text_begin, text_length); FONT(font)->RenderText((ImDrawList*)draw_list, size, ToImVec2(pos), (ImU32)col, ToImVec4(clip_rect), text_begin, TextEnd(text_begin, text_length), wrap_width, (ImDrawTextFlags)flags); }

void IGSHARP_CALL IGSharp_Font_AddRemapCodepoint(IGSharp_Font* font, uint16_t from_codepoint, uint16_t to_codepoint)
{ font->AddRemapCodepoint((ImWchar)from_codepoint, (ImWchar)to_codepoint); }

void IGSHARP_CALL IGSharp_Font_AddRemapCodepointToGlyphIndex(IGSharp_Font* font, uint16_t from_codepoint, int32_t font_src_idx, int32_t glyph_idx)
{ font->AddRemapCodepointToGlyphIndex((ImWchar)from_codepoint, font_src_idx, glyph_idx); }

bool IGSHARP_CALL IGSharp_Font_IsGlyphRangeUnused(IGSharp_Font* font, uint32_t c_begin, uint32_t c_last)
{ return FONT(font)->IsGlyphRangeUnused(c_begin, c_last); }

void IGSHARP_CALL IGSharp_Font_ClearOutputData(IGSharp_Font* font)       { FONT(font)->ClearOutputData(); }

// ImFont field accessors

IGSharp_FontAtlas* IGSHARP_CALL IGSharp_Font_GetOwnerAtlas(IGSharp_Font* font)        { return FONT(font)->OwnerAtlas; }
int32_t IGSHARP_CALL IGSharp_Font_GetFlags(IGSharp_Font* font)              { return (int32_t)FONT(font)->Flags; }
void IGSHARP_CALL IGSharp_Font_SetFlags(IGSharp_Font* font, int32_t flags)   { FONT(font)->Flags = (ImFontFlags)flags; }
uint16_t IGSHARP_CALL IGSharp_Font_GetFallbackChar(IGSharp_Font* font)              { return (uint16_t)FONT(font)->FallbackChar; }
void IGSHARP_CALL IGSharp_Font_SetFallbackChar(IGSharp_Font* font, uint16_t c)      { FONT(font)->FallbackChar = (ImWchar)c; }
uint16_t IGSHARP_CALL IGSharp_Font_GetEllipsisChar(IGSharp_Font* font)              { return (uint16_t)FONT(font)->EllipsisChar; }
void IGSHARP_CALL IGSharp_Font_SetEllipsisChar(IGSharp_Font* font, uint16_t c)      { FONT(font)->EllipsisChar = (ImWchar)c; }

// When swapping EllipsisChar to a custom char, clear EllipsisAutoBake so the "..." glyph isn't re-baked over it.

bool IGSHARP_CALL IGSharp_Font_GetEllipsisAutoBake(IGSharp_Font* font)                   { return FONT(font)->EllipsisAutoBake; }
void IGSHARP_CALL IGSharp_Font_SetEllipsisAutoBake(IGSharp_Font* font, bool v)           { FONT(font)->EllipsisAutoBake = v; }
float IGSHARP_CALL IGSharp_Font_GetLegacySize(IGSharp_Font* font)        { return FONT(font)->LegacySize; }
void IGSHARP_CALL IGSharp_Font_SetLegacySize(IGSharp_Font* font, float size) { FONT(font)->LegacySize = size; }

//-----------------------------------------------------------------------------
// [SECTION] Viewports
//-----------------------------------------------------------------------------

// ImGuiViewport

uint32_t IGSHARP_CALL IGSharp_Viewport_GetID(IGSharp_Viewport* viewport)                  { return (uint32_t)((ImGuiViewport*)viewport)->ID; }
int32_t IGSHARP_CALL IGSharp_Viewport_GetFlags(IGSharp_Viewport* viewport)                        { return (int32_t)((ImGuiViewport*)viewport)->Flags; }
IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetPos(IGSharp_Viewport* viewport)     { return FromImVec2(((ImGuiViewport*)viewport)->Pos); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetSize(IGSharp_Viewport* viewport)    { return FromImVec2(((ImGuiViewport*)viewport)->Size); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetFramebufferScale(IGSharp_Viewport* viewport)    { return FromImVec2(((ImGuiViewport*)viewport)->FramebufferScale); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetWorkPos(IGSharp_Viewport* viewport) { return FromImVec2(((ImGuiViewport*)viewport)->WorkPos); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetWorkSize(IGSharp_Viewport* viewport){ return FromImVec2(((ImGuiViewport*)viewport)->WorkSize); }
void* IGSHARP_CALL IGSharp_Viewport_GetPlatformHandle(IGSharp_Viewport* viewport)             { return ((ImGuiViewport*)viewport)->PlatformHandle; }
void IGSHARP_CALL IGSharp_Viewport_SetPlatformHandle(IGSharp_Viewport* viewport, void* handle){ ((ImGuiViewport*)viewport)->PlatformHandle = handle; }
void* IGSHARP_CALL IGSharp_Viewport_GetPlatformHandleRaw(IGSharp_Viewport* viewport)          { return ((ImGuiViewport*)viewport)->PlatformHandleRaw; }
void IGSHARP_CALL IGSharp_Viewport_SetPlatformHandleRaw(IGSharp_Viewport* viewport, void* handle){ ((ImGuiViewport*)viewport)->PlatformHandleRaw = handle; }
IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetCenter(IGSharp_Viewport* viewport)              { return FromImVec2(((ImGuiViewport*)viewport)->GetCenter()); }
IGSharp_Vec2 IGSHARP_CALL IGSharp_Viewport_GetWorkCenter(IGSharp_Viewport* viewport)          { return FromImVec2(((ImGuiViewport*)viewport)->GetWorkCenter()); }

//-----------------------------------------------------------------------------
// [SECTION] Platform Dependent Interfaces
//-----------------------------------------------------------------------------

// Override setters for the platform handler function pointers, each followed by the
// accessors for its user-data field (mirroring the upstream field interleaving).

void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformGetClipboardTextFn(IGSharp_PlatformIO* pio, IGSharp_Platform_GetClipboardTextFn fn)
{ PIO(pio)->Platform_GetClipboardTextFn = reinterpret_cast<const char* (*)(ImGuiContext*)>(fn); }

void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformSetClipboardTextFn(IGSharp_PlatformIO* pio, IGSharp_Platform_SetClipboardTextFn fn)
{ PIO(pio)->Platform_SetClipboardTextFn = reinterpret_cast<void (*)(ImGuiContext*, const char*)>(fn); }

void* IGSHARP_CALL IGSharp_PlatformIO_GetPlatformClipboardUserData(IGSharp_PlatformIO* pio)            { return PIO(pio)->Platform_ClipboardUserData; }
void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformClipboardUserData(IGSharp_PlatformIO* pio, void* ud)  { PIO(pio)->Platform_ClipboardUserData = ud; }

void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformOpenInShellFn(IGSharp_PlatformIO* pio, IGSharp_Platform_OpenInShellFn fn)
{ PIO(pio)->Platform_OpenInShellFn = reinterpret_cast<bool (*)(ImGuiContext*, const char*)>(fn); }

void* IGSHARP_CALL IGSharp_PlatformIO_GetPlatformOpenInShellUserData(IGSharp_PlatformIO* pio)           { return PIO(pio)->Platform_OpenInShellUserData; }
void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformOpenInShellUserData(IGSharp_PlatformIO* pio, void* ud) { PIO(pio)->Platform_OpenInShellUserData = ud; }

void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformSetImeDataFn(IGSharp_PlatformIO* pio, IGSharp_Platform_SetImeDataFn fn)
{ PIO(pio)->Platform_SetImeDataFn = reinterpret_cast<void (*)(ImGuiContext*, ImGuiViewport*, ImGuiPlatformImeData*)>(fn); }

void* IGSHARP_CALL IGSharp_PlatformIO_GetPlatformImeUserData(IGSharp_PlatformIO* pio)                   { return PIO(pio)->Platform_ImeUserData; }
void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformImeUserData(IGSharp_PlatformIO* pio, void* ud)         { PIO(pio)->Platform_ImeUserData = ud; }

uint16_t IGSHARP_CALL IGSharp_PlatformIO_GetPlatformLocaleDecimalPoint(IGSharp_PlatformIO* pio)            { return (uint16_t)PIO(pio)->Platform_LocaleDecimalPoint; }

int32_t IGSHARP_CALL IGSharp_PlatformIO_GetPlatformSessionDate(IGSharp_PlatformIO* pio)
{ return pio->Platform_SessionDate; }

void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformSessionDate(IGSharp_PlatformIO* pio, int32_t date)
{ pio->Platform_SessionDate = date; }
void IGSHARP_CALL IGSharp_PlatformIO_SetPlatformLocaleDecimalPoint(IGSharp_PlatformIO* pio, uint16_t c) { PIO(pio)->Platform_LocaleDecimalPoint = (ImWchar)c; }
int32_t IGSHARP_CALL IGSharp_PlatformIO_GetRendererTextureMaxWidth(IGSharp_PlatformIO* pio)               { return PIO(pio)->Renderer_TextureMaxWidth; }
void IGSHARP_CALL IGSharp_PlatformIO_SetRendererTextureMaxWidth(IGSharp_PlatformIO* pio, int32_t v)        { PIO(pio)->Renderer_TextureMaxWidth = v; }
int32_t IGSHARP_CALL IGSharp_PlatformIO_GetRendererTextureMaxHeight(IGSharp_PlatformIO* pio)              { return PIO(pio)->Renderer_TextureMaxHeight; }
void IGSHARP_CALL IGSharp_PlatformIO_SetRendererTextureMaxHeight(IGSharp_PlatformIO* pio, int32_t v)       { PIO(pio)->Renderer_TextureMaxHeight = v; }
void* IGSHARP_CALL IGSharp_PlatformIO_GetRendererRenderState(IGSharp_PlatformIO* pio)                   { return PIO(pio)->Renderer_RenderState; }

void IGSHARP_CALL IGSharp_PlatformIO_SetRendererRenderState(IGSharp_PlatformIO* pio, void* rs)         { PIO(pio)->Renderer_RenderState = rs; }

// Standard renderer callbacks.

IGSharp_DrawCallback IGSHARP_CALL IGSharp_PlatformIO_GetDrawCallbackResetRenderState(IGSharp_PlatformIO* pio)
{ return (IGSharp_DrawCallback)pio->DrawCallback_ResetRenderState; }

void IGSHARP_CALL IGSharp_PlatformIO_SetDrawCallbackResetRenderState(IGSharp_PlatformIO* pio, IGSharp_DrawCallback callback)
{ pio->DrawCallback_ResetRenderState = (ImDrawCallback)callback; }

IGSharp_DrawCallback IGSHARP_CALL IGSharp_PlatformIO_GetDrawCallbackSetSamplerLinear(IGSharp_PlatformIO* pio)
{ return (IGSharp_DrawCallback)pio->DrawCallback_SetSamplerLinear; }

void IGSHARP_CALL IGSharp_PlatformIO_SetDrawCallbackSetSamplerLinear(IGSharp_PlatformIO* pio, IGSharp_DrawCallback callback)
{ pio->DrawCallback_SetSamplerLinear = (ImDrawCallback)callback; }

IGSharp_DrawCallback IGSHARP_CALL IGSharp_PlatformIO_GetDrawCallbackSetSamplerNearest(IGSharp_PlatformIO* pio)
{ return (IGSharp_DrawCallback)pio->DrawCallback_SetSamplerNearest; }

void IGSHARP_CALL IGSharp_PlatformIO_SetDrawCallbackSetSamplerNearest(IGSharp_PlatformIO* pio, IGSharp_DrawCallback callback)
{ pio->DrawCallback_SetSamplerNearest = (ImDrawCallback)callback; }

IGSharp_DrawCallback IGSHARP_CALL IGSharp_PlatformIO_GetDrawCallbackSetSamplerFromTex(IGSharp_PlatformIO* pio)
{ return (IGSharp_DrawCallback)pio->DrawCallback_SetSamplerFromTex; }

void IGSHARP_CALL IGSharp_PlatformIO_SetDrawCallbackSetSamplerFromTex(IGSharp_PlatformIO* pio, IGSharp_DrawCallback callback)
{ pio->DrawCallback_SetSamplerFromTex = (ImDrawCallback)callback; }

// Textures list (ImVector<ImTextureData*>). Needed by a renderer backend to destroy textures at shutdown,

int32_t IGSHARP_CALL IGSharp_PlatformIO_GetTexturesCount(IGSharp_PlatformIO* pio)                         { return PIO(pio)->Textures.Size; }
IGSharp_TextureData* IGSHARP_CALL IGSharp_PlatformIO_GetTexture(IGSharp_PlatformIO* pio, int32_t index)
{
    if (!pio || index < 0 || index >= PIO(pio)->Textures.Size) return nullptr;
    return PIO(pio)->Textures[index];
}

// Member functions.

void IGSHARP_CALL IGSharp_PlatformIO_ClearPlatformHandlers(IGSharp_PlatformIO* pio) { PIO(pio)->ClearPlatformHandlers(); }
void IGSHARP_CALL IGSharp_PlatformIO_ClearRendererHandlers(IGSharp_PlatformIO* pio) { PIO(pio)->ClearRendererHandlers(); }

bool IGSHARP_CALL IGSharp_TextFilter_Draw(IGSharp_TextFilter* filter, const char* label)
{ return ((ImGuiTextFilter*)filter)->Draw(label); }

IGSharp_DrawData* IGSHARP_CALL IGSharp_DrawData_Create(void)
{ return IM_NEW(ImDrawData)(); }

void IGSHARP_CALL IGSharp_DrawData_Destroy(IGSharp_DrawData* data)
{ IM_DELETE(data); }

IGSharp_TextureData* IGSHARP_CALL IGSharp_TextureData_Create(void)
{ return IM_NEW(ImTextureData)(); }

void IGSHARP_CALL IGSharp_TextureData_Destroy(IGSharp_TextureData* data)
{ IM_DELETE(data); }

void* IGSHARP_CALL IGSharp_TextureData_GetQueueUserData(IGSharp_TextureData* data)
{ return data->QueueUserData; }

void IGSHARP_CALL IGSharp_TextureData_SetQueueUserData(IGSharp_TextureData* data, void* user_data)
{ data->QueueUserData = user_data; }

IGSharp_TextureRef IGSHARP_CALL IGSharp_TextureData_GetTexRef(IGSharp_TextureData* data)
{ return { 0, data }; }

IGSharp_TextureRef IGSHARP_CALL IGSharp_FontAtlas_GetTexRef(IGSharp_FontAtlas* atlas)
{ return FromTexRef(atlas->TexRef); }

IGSharp_TextureRef IGSHARP_CALL IGSharp_DrawCmd_GetTexRef(IGSharp_DrawCmd* cmd)
{ return FromTexRef(cmd->TexRef); }

IGSharp_TextureList* IGSHARP_CALL IGSharp_TextureList_Create(void)
{ return IM_NEW(IGSharp_TextureList)(); }

void IGSHARP_CALL IGSharp_TextureList_Destroy(IGSharp_TextureList* list)
{ IM_DELETE(list); }

void IGSHARP_CALL IGSharp_TextureList_Clear(IGSharp_TextureList* list)
{ list->clear(); }

void IGSHARP_CALL IGSharp_TextureList_Add(IGSharp_TextureList* list, IGSharp_TextureData* data)
{ list->push_back(data); }

int32_t IGSHARP_CALL IGSharp_TextureList_GetCount(IGSharp_TextureList* list)
{ return list->Size; }

IGSharp_TextureData* IGSHARP_CALL IGSharp_TextureList_Get(IGSharp_TextureList* list, int32_t index)
{ return index >= 0 && index < list->Size ? (*list)[index] : nullptr; }

void IGSHARP_CALL IGSharp_Style_Init(IGSharp_Style* style)
{ ImGuiStyle defaults; memcpy(style, &defaults, sizeof(defaults)); }

int32_t IGSHARP_CALL IGSharp_FontConfig_GetFlags(IGSharp_FontConfig* cfg)
{ return cfg->Flags; }

void IGSHARP_CALL IGSharp_FontConfig_SetFlags(IGSharp_FontConfig* cfg, int32_t flags)
{ cfg->Flags = flags; }

void IGSHARP_CALL IGSharp_DrawData_SetDisplayPos(IGSharp_DrawData* data, IGSharp_Vec2 value)
{ data->DisplayPos = ToImVec2(value); }

void IGSHARP_CALL IGSharp_DrawData_SetDisplaySize(IGSharp_DrawData* data, IGSharp_Vec2 value)
{ data->DisplaySize = ToImVec2(value); }

void IGSHARP_CALL IGSharp_DrawData_SetFramebufferScale(IGSharp_DrawData* data, IGSharp_Vec2 value)
{ data->FramebufferScale = ToImVec2(value); }

void IGSHARP_CALL IGSharp_DrawData_SetOwnerViewport(IGSharp_DrawData* data, IGSharp_Viewport* value)
{ data->OwnerViewport = value; }

void IGSHARP_CALL IGSharp_DrawData_SetValid(IGSharp_DrawData* data, bool value)
{ data->Valid = value; }

void IGSHARP_CALL IGSharp_DrawData_SetFrameCount(IGSharp_DrawData* data, int32_t value)
{ data->FrameCount = value; }

IGSharp_Platform_GetClipboardTextFn IGSHARP_CALL IGSharp_PlatformIO_GetPlatformGetClipboardTextFn(IGSharp_PlatformIO* pio)
{ return (IGSharp_Platform_GetClipboardTextFn)pio->Platform_GetClipboardTextFn; }

IGSharp_Platform_SetClipboardTextFn IGSHARP_CALL IGSharp_PlatformIO_GetPlatformSetClipboardTextFn(IGSharp_PlatformIO* pio)
{ return (IGSharp_Platform_SetClipboardTextFn)pio->Platform_SetClipboardTextFn; }

IGSharp_Platform_OpenInShellFn IGSHARP_CALL IGSharp_PlatformIO_GetPlatformOpenInShellFn(IGSharp_PlatformIO* pio)
{ return (IGSharp_Platform_OpenInShellFn)pio->Platform_OpenInShellFn; }

IGSharp_Platform_SetImeDataFn IGSHARP_CALL IGSharp_PlatformIO_GetPlatformSetImeDataFn(IGSharp_PlatformIO* pio)
{ return (IGSharp_Platform_SetImeDataFn)pio->Platform_SetImeDataFn; }

void IGSHARP_CALL IGSharp_DrawCmd_GetInfo(IGSharp_DrawCmd* cmd, IGSharp_DrawCmdInfo* info)
{
    *info = { { cmd->ClipRect.x, cmd->ClipRect.y, cmd->ClipRect.z, cmd->ClipRect.w }, FromTexRef(cmd->TexRef),
        cmd->VtxOffset, cmd->IdxOffset, cmd->ElemCount, (IGSharp_DrawCallback)cmd->UserCallback, cmd->UserCallbackData, cmd->UserCallbackDataSize };
}

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryTTFCopy(IGSharp_FontAtlas* atlas, const void* font_data, int32_t font_data_size, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges)
{
    if (!font_data || font_data_size <= 100) return nullptr;
    ImFontConfig cfg = font_cfg ? *font_cfg : ImFontConfig();
    cfg.FontData = nullptr;
    cfg.FontDataOwnedByAtlas = true;
    cfg.Flags |= ImFontFlags_NoLoadError;
    void* data = ImGui::MemAlloc((size_t)font_data_size);
    if (!data) return nullptr;
    memcpy(data, font_data, (size_t)font_data_size);
    return atlas->AddFontFromMemoryTTF(data, font_data_size, size_pixels, &cfg, glyph_ranges);
}

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryTTFBorrow(IGSharp_FontAtlas* atlas, const void* font_data, int32_t font_data_size, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges)
{
    if (!font_data || font_data_size <= 100) return nullptr;
    ImFontConfig cfg = font_cfg ? *font_cfg : ImFontConfig();
    cfg.FontData = nullptr;
    cfg.FontDataOwnedByAtlas = false;
    cfg.Flags |= ImFontFlags_NoLoadError;
    void* data = const_cast<void*>(font_data);
    return atlas->AddFontFromMemoryTTF(data, font_data_size, size_pixels, &cfg, glyph_ranges);
}

IGSharp_Font* IGSHARP_CALL IGSharp_FontAtlas_AddFontFromMemoryTTFTransfer(IGSharp_FontAtlas* atlas, void* font_data, int32_t font_data_size, float size_pixels, const IGSharp_FontConfig* font_cfg, const uint16_t* glyph_ranges)
{
    if (!font_data || font_data_size <= 100)  { ImGui::MemFree(font_data); return nullptr; }
    ImFontConfig cfg = font_cfg ? *font_cfg : ImFontConfig();
    cfg.FontData = nullptr;
    cfg.FontDataOwnedByAtlas = true;
    cfg.Flags |= ImFontFlags_NoLoadError;
    void* data = const_cast<void*>(font_data);
    return atlas->AddFontFromMemoryTTF(data, font_data_size, size_pixels, &cfg, glyph_ranges);
}

#include "imgui_sharp_abi.inc"
