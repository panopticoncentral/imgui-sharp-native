// dear imgui sharp — backend prototypes
//
// Backend wrappers for SDL3 (platform) and SDL_GPU (renderer). These are not
// part of upstream imgui.h — they wrap the imgui_impl_sdl3.h / imgui_impl_sdlgpu3.h
// backends that ship with Dear ImGui, mirroring upstream's split of imgui.h vs
// imgui_impl_*.h headers.

#pragma once

#include "imgui_sharp.h"   // brings in IGSHARP_API and IGSharp_* basic types

//-----------------------------------------------------------------------------
// [SECTION] SDL3 Platform
//-----------------------------------------------------------------------------

typedef struct SDL_Window SDL_Window;
typedef union SDL_Event SDL_Event;
typedef struct SDL_Renderer SDL_Renderer;
typedef struct SDL_Gamepad SDL_Gamepad;

IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDL3_InitForOpenGL(SDL_Window* window, void* sdl_gl_context);
IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDL3_InitForVulkan(SDL_Window* window);
IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDL3_InitForD3D(SDL_Window* window);
IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDL3_InitForMetal(SDL_Window* window);
IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDL3_InitForSDLRenderer(SDL_Window* window, SDL_Renderer* renderer);
IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDL3_InitForSDLGPU(SDL_Window* window);
IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDL3_InitForOther(SDL_Window* window);
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDL3_Shutdown(void);
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDL3_NewFrame(void);
IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDL3_ProcessEvent(const SDL_Event* event);

typedef enum {
    IGSharp_ImplSDL3_GamepadMode_AutoFirst,
    IGSharp_ImplSDL3_GamepadMode_AutoAll,
    IGSharp_ImplSDL3_GamepadMode_Manual,
} IGSharp_ImplSDL3_GamepadMode;
// In Manual mode the caller opens/closes the gamepads. Automatic modes ignore the array.
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDL3_SetGamepadMode(int32_t mode, SDL_Gamepad** manual_gamepads_array, int32_t manual_gamepads_count);

typedef enum {
    IGSharp_ImplSDL3_MouseCaptureMode_Enabled,
    IGSharp_ImplSDL3_MouseCaptureMode_EnabledAfterDrag,
    IGSharp_ImplSDL3_MouseCaptureMode_Disabled,
} IGSharp_ImplSDL3_MouseCaptureMode;
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDL3_SetMouseCaptureMode(int32_t mode);

//-----------------------------------------------------------------------------
// [SECTION] SDL_GPU Renderer
//-----------------------------------------------------------------------------

typedef struct SDL_GPUDevice SDL_GPUDevice;
typedef struct SDL_GPUCommandBuffer SDL_GPUCommandBuffer;
typedef struct SDL_GPURenderPass SDL_GPURenderPass;
typedef struct SDL_GPUGraphicsPipeline SDL_GPUGraphicsPipeline;

IGSHARP_API bool IGSHARP_CALL IGSharp_ImplSDLGPU3_Init(SDL_GPUDevice* device, int32_t color_target_format, int32_t msaa_samples);
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDLGPU3_Shutdown(void);
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDLGPU3_NewFrame(void);
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDLGPU3_PrepareDrawData(IGSharp_DrawData* draw_data, SDL_GPUCommandBuffer* command_buffer);

// Uses a caller-provided pipeline; NULL selects the backend default, as above.
// The pipeline must be compatible with the render pass and ImGui vertex/shader inputs.
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDLGPU3_RenderDrawData(IGSharp_DrawData* draw_data, SDL_GPUCommandBuffer* command_buffer, SDL_GPURenderPass* render_pass, SDL_GPUGraphicsPipeline* pipeline);

// Device-reset and manually scheduled texture updates (outside a render pass).
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDLGPU3_CreateDeviceObjects(void);
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDLGPU3_DestroyDeviceObjects(void);
IGSHARP_API void IGSHARP_CALL IGSharp_ImplSDLGPU3_UpdateTexture(IGSharp_TextureData* texture);
// Borrowed device from the current render callback state; NULL outside RenderDrawData.
IGSHARP_API SDL_GPUDevice* IGSHARP_CALL IGSharp_ImplSDLGPU3_GetRenderStateDevice(void);
