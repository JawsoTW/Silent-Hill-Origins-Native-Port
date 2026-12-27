// port 8501: the drawing layer's Vulkan backend (ps2x_gfx_vk.h) for programs without it: launcher.exe (it shares the
// drawing layer's OpenGL files, which ask gfxvk::on()) and a build with PS2X_GLGPU=OFF. Never on: everything goes to
// OpenGL as before; nothing here draws.
#include "ps2x_gfx_vk.h"

namespace ps2x::gfxvk
{
bool wanted() { return false; }
bool start(SDL_Window *, bool) { return false; }
bool on() { return false; }
bool layer() { return false; }
bool layerOnBase10514() { return false; }
void stop() {}
void setVsync(bool) {}
void windowResized(int, int) {}
void present() {}
unsigned compile(const char *, bool) { return 0; }
void deleteShader(unsigned) {}
unsigned link(unsigned, unsigned) { return 0; }
void deleteProgram(unsigned) {}
int attribLocation(unsigned, const char *) { return -1; }
int uniformLocation(unsigned, const char *) { return -1; }
void useProgram(unsigned) {}
void uniform(int, int, int, const void *) {}
void uniformMatrix(int, const float *, int) {}
unsigned loadTexture(const void *, int, int, int, int) { return 0; }
unsigned loadDepth(int, int, bool) { return 0; }
void deleteTexture(unsigned) {}
void textureParameter(unsigned, int, int) {}
void updateTexture(unsigned, int, int, int, const void *) {}
void generateMipmaps(unsigned) {}
void *readTexture(unsigned, int, int, int) { return nullptr; }
unsigned char *readScreen(int, int) { return nullptr; }
unsigned loadFramebuffer() { return 0; }
void attach(unsigned, unsigned, int, int) {}
bool framebufferComplete(unsigned) { return false; }
void unloadFramebuffer(unsigned) {}
void bindFramebuffer(int, unsigned) {}
unsigned boundFramebuffer() { return 0; }
void blit(int, int, int, int, int, int, int, int, int, bool) {}
void viewport(int, int, int, int) {}
void blend(bool) {}
void depthTest(bool) {}
void depthMask(bool) {}
void depthFunc(int) {}
void cull(bool) {}
void cullFace(int) {}
void colorMask(bool, bool, bool, bool) {}
void blendFunc(int, int) {}
void blendFuncSeparate(int, int, int, int) {}
void blendEquation(int) {}
void blendEquationSeparate(int, int) {}
void clearColor(float, float, float, float) {}
void clear(bool, bool) {}
void drawBatch(const BatchView &) {}
unsigned loadBuffer(const void *, size_t) { return 0; }
void updateBuffer(unsigned, const void *, size_t, size_t) {}
void deleteBuffer(unsigned) {}
void drawMesh(const unsigned *, int, unsigned, int, const unsigned *, int) {}
} // namespace ps2x::gfxvk

// port 8502: the shared base's Vulkan side: none here
#include "../native/ps2x_render.h"
extern "C" const PxrBackend *pxrVulkan(void) { return nullptr; }
