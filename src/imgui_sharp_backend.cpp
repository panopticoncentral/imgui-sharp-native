#include "imgui_sharp_backend.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlgpu3.h"
#include <SDL3/SDL_gpu.h>

// SDL3 Platform

bool IGSHARP_CALL IGSharp_ImplSDL3_InitForOpenGL(SDL_Window* window, void* sdl_gl_context)
{ return ImGui_ImplSDL3_InitForOpenGL(window, sdl_gl_context); }
bool IGSHARP_CALL IGSharp_ImplSDL3_InitForVulkan(SDL_Window* window)
{ return ImGui_ImplSDL3_InitForVulkan(window); }
bool IGSHARP_CALL IGSharp_ImplSDL3_InitForD3D(SDL_Window* window)
{ return ImGui_ImplSDL3_InitForD3D(window); }
bool IGSHARP_CALL IGSharp_ImplSDL3_InitForMetal(SDL_Window* window)
{ return ImGui_ImplSDL3_InitForMetal(window); }
bool IGSHARP_CALL IGSharp_ImplSDL3_InitForSDLRenderer(SDL_Window* window, SDL_Renderer* renderer)
{ return ImGui_ImplSDL3_InitForSDLRenderer(window, renderer); }
bool IGSHARP_CALL IGSharp_ImplSDL3_InitForOther(SDL_Window* window)
{ return ImGui_ImplSDL3_InitForOther(window); }

bool IGSHARP_CALL IGSharp_ImplSDL3_InitForSDLGPU(SDL_Window* window)
{ return ImGui_ImplSDL3_InitForSDLGPU(window); }

void IGSHARP_CALL IGSharp_ImplSDL3_Shutdown(void)
{ ImGui_ImplSDL3_Shutdown(); }

void IGSHARP_CALL IGSharp_ImplSDL3_NewFrame(void)
{ ImGui_ImplSDL3_NewFrame(); }

bool IGSHARP_CALL IGSharp_ImplSDL3_ProcessEvent(const SDL_Event* event)
{ return ImGui_ImplSDL3_ProcessEvent(event); }

void IGSHARP_CALL IGSharp_ImplSDL3_SetGamepadMode(int32_t mode, SDL_Gamepad** manual_gamepads_array, int32_t manual_gamepads_count)
{ ImGui_ImplSDL3_SetGamepadMode((ImGui_ImplSDL3_GamepadMode)mode, manual_gamepads_array, manual_gamepads_count); }

void IGSHARP_CALL IGSharp_ImplSDL3_SetMouseCaptureMode(int32_t mode)
{ ImGui_ImplSDL3_SetMouseCaptureMode((ImGui_ImplSDL3_MouseCaptureMode)mode); }

static_assert((int32_t)IGSharp_ImplSDL3_GamepadMode_AutoFirst == (int32_t)ImGui_ImplSDL3_GamepadMode_AutoFirst, "GamepadMode_AutoFirst");
static_assert((int32_t)IGSharp_ImplSDL3_GamepadMode_AutoAll == (int32_t)ImGui_ImplSDL3_GamepadMode_AutoAll, "GamepadMode_AutoAll");
static_assert((int32_t)IGSharp_ImplSDL3_GamepadMode_Manual == (int32_t)ImGui_ImplSDL3_GamepadMode_Manual, "GamepadMode_Manual");
static_assert((int32_t)IGSharp_ImplSDL3_MouseCaptureMode_Enabled == (int32_t)ImGui_ImplSDL3_MouseCaptureMode_Enabled, "MouseCaptureMode_Enabled");
static_assert((int32_t)IGSharp_ImplSDL3_MouseCaptureMode_EnabledAfterDrag == (int32_t)ImGui_ImplSDL3_MouseCaptureMode_EnabledAfterDrag, "MouseCaptureMode_EnabledAfterDrag");
static_assert((int32_t)IGSharp_ImplSDL3_MouseCaptureMode_Disabled == (int32_t)ImGui_ImplSDL3_MouseCaptureMode_Disabled, "MouseCaptureMode_Disabled");

// SDL_GPU Renderer

bool IGSHARP_CALL IGSharp_ImplSDLGPU3_Init(SDL_GPUDevice* device, int32_t color_target_format, int32_t msaa_samples)
{
    ImGui_ImplSDLGPU3_InitInfo init_info = {};
    init_info.Device = device;
    init_info.ColorTargetFormat = (SDL_GPUTextureFormat)color_target_format;
    init_info.MSAASamples = (SDL_GPUSampleCount)msaa_samples;
    return ImGui_ImplSDLGPU3_Init(&init_info);
}

void IGSHARP_CALL IGSharp_ImplSDLGPU3_Shutdown(void)
{ ImGui_ImplSDLGPU3_Shutdown(); }

void IGSHARP_CALL IGSharp_ImplSDLGPU3_NewFrame(void)
{ ImGui_ImplSDLGPU3_NewFrame(); }

void IGSHARP_CALL IGSharp_ImplSDLGPU3_PrepareDrawData(IGSharp_DrawData* draw_data, SDL_GPUCommandBuffer* command_buffer)
{ ImGui_ImplSDLGPU3_PrepareDrawData((ImDrawData*)draw_data, command_buffer); }


void IGSHARP_CALL IGSharp_ImplSDLGPU3_RenderDrawData(IGSharp_DrawData* draw_data, SDL_GPUCommandBuffer* command_buffer, SDL_GPURenderPass* render_pass, SDL_GPUGraphicsPipeline* pipeline)
{ ImGui_ImplSDLGPU3_RenderDrawData((ImDrawData*)draw_data, command_buffer, render_pass, pipeline); }

void IGSHARP_CALL IGSharp_ImplSDLGPU3_CreateDeviceObjects(void)
{ ImGui_ImplSDLGPU3_CreateDeviceObjects(); }

void IGSHARP_CALL IGSharp_ImplSDLGPU3_DestroyDeviceObjects(void)
{ ImGui_ImplSDLGPU3_DestroyDeviceObjects(); }

void IGSHARP_CALL IGSharp_ImplSDLGPU3_UpdateTexture(IGSharp_TextureData* texture)
{ ImGui_ImplSDLGPU3_UpdateTexture(texture); }

SDL_GPUDevice* IGSHARP_CALL IGSharp_ImplSDLGPU3_GetRenderStateDevice(void)
{
    ImGui_ImplSDLGPU3_RenderState* state = ImGui_ImplSDLGPU3_GetRenderState();
    return state ? state->Device : nullptr;
}
