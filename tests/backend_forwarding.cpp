#include "imgui_sharp_backend.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlgpu3.h"
#include <cstdio>

static ImDrawData* last_data;
static SDL_GPUCommandBuffer* last_commands;
static SDL_GPURenderPass* last_pass;
static SDL_GPUGraphicsPipeline* last_pipeline;
static int calls;
static int device_creates, device_destroys;
static ImTextureData* last_texture;
static ImGui_ImplSDLGPU3_RenderState render_state;
static ImGui_ImplSDLGPU3_RenderState* current_render_state;
static SDL_Window* last_window;
static void* last_gl_context;
static SDL_Renderer* last_renderer;
static int init_mode;
static ImGui_ImplSDL3_GamepadMode gamepad_mode;
static SDL_Gamepad** last_gamepads;
static int gamepad_count;
static ImGui_ImplSDL3_MouseCaptureMode capture_mode;

bool ImGui_ImplSDL3_InitForOpenGL(SDL_Window* w, void* context)
{ last_window = w; last_gl_context = context; init_mode = 1; return false; }
bool ImGui_ImplSDL3_InitForVulkan(SDL_Window* w) { last_window = w; init_mode = 2; return true; }
bool ImGui_ImplSDL3_InitForD3D(SDL_Window* w) { last_window = w; init_mode = 3; return true; }
bool ImGui_ImplSDL3_InitForMetal(SDL_Window* w) { last_window = w; init_mode = 4; return true; }
bool ImGui_ImplSDL3_InitForSDLRenderer(SDL_Window* w, SDL_Renderer* renderer)
{ last_window = w; last_renderer = renderer; init_mode = 5; return false; }
bool ImGui_ImplSDL3_InitForOther(SDL_Window* w) { last_window = w; init_mode = 6; return true; }
bool ImGui_ImplSDL3_InitForSDLGPU(SDL_Window*) { return true; }
void ImGui_ImplSDL3_Shutdown() {}
void ImGui_ImplSDL3_NewFrame() {}
bool ImGui_ImplSDL3_ProcessEvent(const SDL_Event*) { return true; }
void ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode mode, SDL_Gamepad** gamepads, int count)
{ gamepad_mode = mode; last_gamepads = gamepads; gamepad_count = count; }
void ImGui_ImplSDL3_SetMouseCaptureMode(ImGui_ImplSDL3_MouseCaptureMode mode) { capture_mode = mode; }
bool ImGui_ImplSDLGPU3_Init(ImGui_ImplSDLGPU3_InitInfo*) { return true; }
void ImGui_ImplSDLGPU3_Shutdown() {}
void ImGui_ImplSDLGPU3_NewFrame() {}
void ImGui_ImplSDLGPU3_PrepareDrawData(ImDrawData*, SDL_GPUCommandBuffer*) {}
void ImGui_ImplSDLGPU3_CreateDeviceObjects() { ++device_creates; }
void ImGui_ImplSDLGPU3_DestroyDeviceObjects() { ++device_destroys; }
void ImGui_ImplSDLGPU3_UpdateTexture(ImTextureData* texture) { last_texture = texture; }
ImGui_ImplSDLGPU3_RenderState* ImGui_ImplSDLGPU3_GetRenderState() { return current_render_state; }
void ImGui_ImplSDLGPU3_RenderDrawData(ImDrawData* data, SDL_GPUCommandBuffer* commands,
    SDL_GPURenderPass* pass, SDL_GPUGraphicsPipeline* pipeline)
{
    last_data = data; last_commands = commands; last_pass = pass;
    last_pipeline = pipeline; ++calls;
}

int main()
{
    // Opaque identity tokens are recorded, never dereferenced.
    int tokens[4] = {};
    auto data = reinterpret_cast<ImDrawData*>(&tokens[0]);
    auto commands = reinterpret_cast<SDL_GPUCommandBuffer*>(&tokens[1]);
    auto pass = reinterpret_cast<SDL_GPURenderPass*>(&tokens[2]);
    auto pipeline = reinterpret_cast<SDL_GPUGraphicsPipeline*>(&tokens[3]);
    IGSharp_ImplSDLGPU3_RenderDrawData(data, commands, pass, pipeline);
    if (calls != 1 || last_data != data || last_commands != commands ||
        last_pass != pass || last_pipeline != pipeline) return 1;
    IGSharp_ImplSDLGPU3_RenderDrawData(data, commands, pass, nullptr);
    if (calls != 2 || last_pipeline != nullptr) return 2;
    IGSharp_ImplSDLGPU3_RenderDrawData(data, commands, pass, nullptr);
    if (calls != 3 || last_pipeline != nullptr) return 3;

    IGSharp_ImplSDLGPU3_CreateDeviceObjects();
    IGSharp_ImplSDLGPU3_DestroyDeviceObjects();
    auto texture = reinterpret_cast<ImTextureData*>(&tokens[0]);
    IGSharp_ImplSDLGPU3_UpdateTexture(texture);
    if (device_creates != 1 || device_destroys != 1 || last_texture != texture) return 4;
    if (IGSharp_ImplSDLGPU3_GetRenderStateDevice() != nullptr) return 5;
    render_state.Device = reinterpret_cast<SDL_GPUDevice*>(&tokens[1]);
    current_render_state = &render_state;
    if (IGSharp_ImplSDLGPU3_GetRenderStateDevice() != render_state.Device) return 6;

    auto window = reinterpret_cast<SDL_Window*>(&tokens[0]);
    auto renderer = reinterpret_cast<SDL_Renderer*>(&tokens[1]);
    if (IGSharp_ImplSDL3_InitForOpenGL(window, &tokens[2]) || init_mode != 1 ||
        last_window != window || last_gl_context != &tokens[2]) return 7;
    if (!IGSharp_ImplSDL3_InitForVulkan(window) || init_mode != 2 || last_window != window) return 8;
    if (!IGSharp_ImplSDL3_InitForD3D(window) || init_mode != 3 || last_window != window) return 9;
    if (!IGSharp_ImplSDL3_InitForMetal(window) || init_mode != 4 || last_window != window) return 10;
    if (IGSharp_ImplSDL3_InitForSDLRenderer(window, renderer) || init_mode != 5 ||
        last_window != window || last_renderer != renderer) return 11;
    if (!IGSharp_ImplSDL3_InitForOther(window) || init_mode != 6 || last_window != window) return 12;
    SDL_Gamepad* gamepads[] = { reinterpret_cast<SDL_Gamepad*>(&tokens[3]) };
    IGSharp_ImplSDL3_SetGamepadMode(IGSharp_ImplSDL3_GamepadMode_Manual, gamepads, 1);
    if (gamepad_mode != ImGui_ImplSDL3_GamepadMode_Manual ||
        last_gamepads != gamepads || gamepad_count != 1) return 13;
    IGSharp_ImplSDL3_SetMouseCaptureMode(IGSharp_ImplSDL3_MouseCaptureMode_EnabledAfterDrag);
    if (capture_mode != ImGui_ImplSDL3_MouseCaptureMode_EnabledAfterDrag) return 14;
    std::puts("Pipeline, device, texture, render state and SDL3 forwarding passed");
}
