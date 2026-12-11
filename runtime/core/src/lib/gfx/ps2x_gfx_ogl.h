// port 6611: the OpenGL backend's own calls (ps2x_gfx_ogl_core.cpp + ps2x_gfx_ogl.cpp), for the window layer
// (platform/ps2x_app_sdl3.cpp, port 6612) and nothing else: the game draws only through ps2x_gfx.h.
#pragma once
#include "ps2x_gfx.h"

namespace ps2x::gfxogl
{
// Start-up, once the window's OpenGL 3.3 core context is current: loads the OpenGL functions (librw's loader), makes
// the default texture / shader / batch (rlglInit), then the default font and the shapes texture (InitWindow).
bool init(void *(*getProc)(const char *), int width, int height);
bool ready();
// The window's drawable size changed (or start-up): SetupViewport (viewport + 2D projection) as raylib did.
void setRenderSize(int width, int height);
int renderWidth();
int renderHeight();
// The window layer's part of BeginDrawing / EndDrawing (frame times; swap, frame wait, events).
void setFrameHooks(void (*beginFrame)(), void (*endFrame)());
// Shut down: default font, batch, default shader and texture.
void shutdown();

// (shared by the two backend files)
void setFramebufferSize(int w, int h);
void setShader(unsigned int id, int *locs); // (rlSetShader: draws the batch when the shader changes)
unsigned int defaultVShader();
unsigned int defaultFShader();
unsigned int compile(const char *code, bool vertex);
unsigned int link(unsigned int vs, unsigned int fs);
void multMatrix(const gfx::Matrix &m);
void frustum(double left, double right, double bottom, double top, double znear, double zfar);
unsigned int activeFramebuffer();
void setUniformMatrix(int loc, const gfx::Matrix &m);
void setUniformSampler(int loc, unsigned int textureId);
int pixelDataSize(int width, int height, int format);
void glFormats(int format, unsigned int *internalFormat, unsigned int *glFormat, unsigned int *glType);
bool initCore(void *(*getProc)(const char *), int width, int height); // (rlglInit)
void unloadCore(); // (rlglClose)
gfx::Matrix matrixMultiply(const gfx::Matrix &left, const gfx::Matrix &right); // (raymath's MatrixMultiply)
gfx::Matrix matrixTranspose(const gfx::Matrix &m);
gfx::Matrix matrixInvert(const gfx::Matrix &m);
} // namespace ps2x::gfxogl
