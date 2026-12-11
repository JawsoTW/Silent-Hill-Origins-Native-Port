// port 6621: OpenGL on SDL_GPU (RENDERER = VULKAN / DIRECTX 12). The OpenGL 3.3 calls the game's drawing code makes
// (gfx/ps2x_gfx_ogl_core.cpp + ps2x_gfx_ogl.cpp; librw's and ps2x_librw_draw.cpp's later) are answered here on an
// SDL_GPU device: getProc hands out these functions instead of the driver's, through the same OpenGL loader (librw's
// rwglad), so that code runs unchanged. Textures, buffers, shaders (GLSL made into SPIR-V, ps2x_glgpu_shader.cpp) and
// framebuffers are kept as OpenGL has them; each draw is recorded with the state it was made in and played into SDL_GPU
// render passes in order. Pictures in memory keep OpenGL's row order (row 0 at the bottom); the frame is turned the
// right way up when it goes to the window. One thread only (the window's).
#pragma once

struct SDL_Window;

namespace ps2x::glgpu
{
// driver: "vulkan" or "direct3d12". false (and why on stderr) when the device or the window's swapchain can't be made
bool start(SDL_Window *window, const char *driver, bool vsync);
bool running();
void *getProc(const char *name);            // the OpenGL function of that name here (nullptr: not done)
void present();                             // the frame to the window (SDL_GL_SwapWindow's place)
void setVsync(bool on);
void windowResized(int pixelWidth, int pixelHeight); // the default framebuffer follows the window's drawable size
void stop();
const char *driverName(); // ("vulkan", "direct3d12")
} // namespace ps2x::glgpu
