// port 6612: what the SDL3 window layer (ps2x_app_sdl3.cpp) offers beyond ps2x_app.h, for the launcher and the debug
// panel's Dear ImGui (its SDL3 backend needs the window and every event).
#pragma once

namespace ps2x::app
{
void *sdlWindow();    // the game window (SDL_Window *), nullptr before InitWindow
void *sdlGlContext(); // its OpenGL context (SDL_GLContext; nullptr when drawing on SDL_GPU, port 6622)
// port 6622: before InitWindow: "vulkan" or "direct3d12" = the window drawn through SDL_GPU (the game build only,
// PS2X_GLGPU; OpenGL if that can't start); "" or nullptr = OpenGL. graphicsDriver(): what the window really got
// ("opengl", "vulkan", "direct3d12")
void SetGraphicsDriver(const char *driver);
const char *graphicsDriver();
// every event PollInputEvents takes off SDL's queue, before the window layer reads it (const SDL_Event *)
void setEventHook(void (*hook)(const void *sdlEvent));
} // namespace ps2x::app
