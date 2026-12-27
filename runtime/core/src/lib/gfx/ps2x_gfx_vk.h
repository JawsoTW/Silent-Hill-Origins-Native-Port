// port 8501: the drawing layer's (ps2x_gfx.h) Vulkan backend. 12-10: one game-facing drawing interface for
// OPENGL, DIRECTX 9 and VULKAN, each backend free to do its own best thing. ps2x_gfx.h stays that interface; its
// OpenGL backend (ps2x_gfx_ogl_core.cpp + ps2x_gfx_ogl.cpp) hands each call that touches the graphics chip to these
// functions while gfxvk::on() (sho_pc.ini vulkan_native=1 with RENDERER VULKAN), and everything above (the batch,
// matrices, text, shapes, images on the CPU) stays shared. Vulkan side: ps2x_vk.h's device and frames; the game's
// GLSL made into SPIR-V once per program (ps2x_glgpu_shader.cpp); pipelines kept per state; pictures stored the way
// OpenGL stores them (row 0 at the bottom; offscreen viewports turned over to undo the shaders' y turn), the window
// drawn the right way up straight away, no extra copy.
#pragma once
#include <cstddef>
#include <cstdint>

struct SDL_Window;

namespace ps2x::gfxvk
{
bool wanted();                      // sho_pc.ini vulkan_native=1 (or PS2X_8501_NATIVE=1) and PS2X_8501_OFF not set
bool start(SDL_Window *window, bool vsync); // the device on the window (false: OpenGL / SDL_GPU as before)
bool on();
// port 10514: the drawing layer's own Vulkan path (menus, 2D, its pictures) is used: false while native VULKAN sends
// the drawing layer through the shared base's OpenGL front end like OPENGL (10510) and DIRECTX 9 (10513) do
bool layer();
bool layerOnBase10514(); // native VULKAN with the drawing layer going through the shared base (PS2X_10514_OFF=1: never)
void stop();
void setVsync(bool on);
void windowResized(int pixelWidth, int pixelHeight);
void present(); // (the window layer's swap)

// ---- shaders (ids as OpenGL's: shader objects and programs share one numbering) ----
unsigned compile(const char *code, bool vertex);
void deleteShader(unsigned id);
unsigned link(unsigned vs, unsigned fs); // attribute slots by name as rlgl binds them (0 position, 1 texcoord ...)
void deleteProgram(unsigned id);
int attribLocation(unsigned program, const char *name);
int uniformLocation(unsigned program, const char *name);
void useProgram(unsigned program);  // (the program uniforms go to)
void uniform(int location, int rlType, int count, const void *value); // RL_SHADER_UNIFORM_*
void uniformMatrix(int location, const float *m16, int count = 1);

// ---- textures / render targets (format = PIXELFORMAT_*) ----
unsigned loadTexture(const void *data, int width, int height, int format, int mipmaps);
unsigned loadDepth(int width, int height, bool renderbuffer);
void deleteTexture(unsigned id);
void textureParameter(unsigned id, int param, int value); // RL_TEXTURE_* (GL values)
void updateTexture(unsigned id, int width, int height, int format, const void *pixels);
void generateMipmaps(unsigned id);
void *readTexture(unsigned id, int width, int height, int format); // std::malloc'd, rows as OpenGL gives them
unsigned char *readScreen(int width, int height);                   // RGBA, bottom row first (glReadPixels)
unsigned loadFramebuffer();
void attach(unsigned fbo, unsigned id, int attachType, int texType);
bool framebufferComplete(unsigned fbo);
void unloadFramebuffer(unsigned fbo); // (its depth too, as rlUnloadFramebuffer)
void bindFramebuffer(int glTarget, unsigned fbo); // GL_FRAMEBUFFER / GL_READ_FRAMEBUFFER / GL_DRAW_FRAMEBUFFER
unsigned boundFramebuffer();
void blit(int sx0, int sy0, int sx1, int sy1, int dx0, int dy0, int dx1, int dy1, int glMask, bool linear = false); // (port 8502: linear)

// ---- state (GL enum values, as the drawing layer passes them) ----
void viewport(int x, int y, int w, int h);
void blend(bool on);
void depthTest(bool on);
void depthMask(bool on);
void depthFunc(int glFunc);
void cull(bool on);
void cullFace(int glFace);
void colorMask(bool r, bool g, bool b, bool a);
void blendFunc(int src, int dst);
void blendFuncSeparate(int srcRgb, int dstRgb, int srcA, int dstA);
void blendEquation(int eq);
void blendEquationSeparate(int eqRgb, int eqA);
void clearColor(float r, float g, float b, float a);
void clear(bool color, bool depth);

// ---- the drawing layer's batch (ps2x_gfx_ogl_core.cpp's drawBatch) ----
struct BatchDraw // (ps2x_gfx_ogl_core.cpp's DrawCall, same layout)
{
    int mode, vertexCount, vertexAlignment;
    unsigned textureId;
};
struct BatchView
{
    const float *positions, *texcoords, *normals;
    const unsigned char *colors;
    int vertexCount;
    const BatchDraw *draws;
    int drawCount;
    unsigned program;
    const int *locs; // the program's SHADER_LOC_* table
    const float *mvp, *projection, *view, *model, *normal; // column-major 16 floats each
    const unsigned *units; // texture units 1..4 (0: none)
};
void drawBatch(const BatchView &b);

// ---- kept vertex / index buffers (the drawing layer's meshes: UploadMesh / UpdateMeshBuffer / DrawMesh) ----
unsigned loadBuffer(const void *data, size_t bytes);  // (0: not made)
void updateBuffer(unsigned id, const void *data, size_t bytes, size_t offset);
void deleteBuffer(unsigned id);
// one mesh with the current program (its uniforms set before): vbo by raylib's input slots 0..8 (0 = none, a default
// is read), index = 16-bit indices (indexCount of them) or 0 (vertexCount vertices); maps: the material's textures,
// map i on texture unit i
void drawMesh(const unsigned *vbo, int vertexCount, unsigned index, int indexCount, const unsigned *maps, int mapCount);
} // namespace ps2x::gfxvk
