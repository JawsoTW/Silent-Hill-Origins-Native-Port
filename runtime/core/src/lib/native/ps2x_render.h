/* port 8502: the shared renderer base. One game-facing drawing interface (plain C) that each renderer plugs into:
 * OPENGL (ps2x_render_gl.c), VULKAN drawn by our own Vulkan code (ps2x_gfx_vk.cpp, sho_pc.ini vulkan_native=1) and,
 * through the OpenGL backend on SDL_GPU's Direct3D 9 path, DIRECTX 9 for now. 12-10: "keep the game-facing
 * rendering interface consistent across all three backends, but allow each backend to have its own specialized
 * optimizations". Everything that decides WHAT to draw (librw, ps2x_librw_draw.cpp, joining, posing, pacing) stays
 * above this and is shared; each backend decides HOW (Vulkan: pipelines kept per state, buffers resident on the GPU,
 * frames in flight; OpenGL: the driver's own objects).
 *
 * Numbers for blend factors, compare functions, faces, draw modes, vertex data types and texture filters / wraps are
 * OpenGL's (the game's code already speaks them); everything else is this file's own.
 * Pictures keep OpenGL's row order (row 0 at the bottom) on every backend; target 0 is the window.
 * Not thread-safe: one drawing thread, as OpenGL. */
#ifndef PS2X_RENDER_H
#define PS2X_RENDER_H
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t PxrBuf, PxrTex, PxrTarget, PxrProg; /* 0 = none (target 0 = the window) */

enum PxrFormat /* how a texture is kept on the GPU */
{
    PXR_RGBA8 = 1,
    PXR_R8,
    PXR_RG8,
    PXR_R8_WHOLE, /* palette indices (OpenGL R8UI): never filtered; shaders read them as glgpu's 6632 makes them */
    PXR_R16F,
    PXR_R32F,
    PXR_RGBA16F,
    PXR_RGBA32F,
    PXR_DEPTH,  /* 32-bit float depth */
    PXR_DEPTH24 /* depth as OpenGL's DEPTH24_STENCIL8 / DEPTH_COMPONENT24 (Vulkan: 32-bit float as PXR_DEPTH) */
};
int pxrFormatBytes(int format); /* bytes per pixel as pxrTexUpload takes them */

enum PxrUniformKind { PXR_FLOAT = 0, PXR_INT, PXR_UINT };

typedef struct PxrState
{
    uint8_t blend, depthTest, depthWrite, cull, frontCW, scissorTest, polyOffset;
    uint8_t colorMask; /* bit 0 red .. bit 3 alpha */
    int32_t src, dst, srcA, dstA, eq, eqA; /* OpenGL blend numbers */
    int32_t depthFunc, cullFace;           /* OpenGL numbers */
    int32_t viewport[4], scissor[4];       /* x, y (from the bottom), w, h */
    float polyFactor, polyUnits;
} PxrState;
void pxrStateDefault(PxrState *s); /* OpenGL's starting state (viewport 0,0,1,1: set it) */

typedef struct PxrAttrib /* a vertex input, by its location */
{
    PxrBuf buf;      /* 0: every vertex reads value[] */
    uint32_t offset; /* bytes into buf */
    uint32_t stride; /* 0: tightly packed */
    uint16_t type;   /* OpenGL type: FLOAT, UNSIGNED_BYTE, BYTE, (UNSIGNED_)SHORT, HALF_FLOAT */
    uint8_t size;    /* 1..4 */
    uint8_t norm;
    float value[4];
} PxrAttrib;

typedef struct PxrUbo /* a uniform buffer binding point */
{
    PxrBuf buf;
    size_t offset, size; /* size 0: to the buffer's end */
} PxrUbo;

enum { PXR_ATTRIBS = 16, PXR_UNITS = 16, PXR_UBOS = 16 };
#define PXR_KEEP 0xFFFFFFFFu

typedef struct PxrDraw
{
    PxrProg prog;
    uint32_t mode;         /* OpenGL draw mode: POINTS, LINES, LINE_STRIP, TRIANGLES, TRIANGLE_STRIP, TRIANGLE_FAN */
    uint32_t first, count; /* vertices (no index buffer) or indices */
    PxrBuf index;          /* 0: not indexed */
    uint32_t indexType;    /* OpenGL UNSIGNED_SHORT / UNSIGNED_INT (UNSIGNED_BYTE: made 16-bit) */
    size_t indexOffset;    /* bytes */
    const PxrAttrib *attribs; /* PXR_ATTRIBS of them, by location (unused locations: not read) */
    const PxrTex *units;      /* PXR_UNITS plain 2D textures, by texture unit */
    const PxrTex *arrays;     /* PXR_UNITS texture arrays, by texture unit (may be null). A shader's sampler2DArray reads
                                 the unit's array (none: a 1 x 1 x 1 black one), any other sampler the unit's 2D texture */
    const PxrUbo *ubos;       /* PXR_UBOS binding points (may be null) */
} PxrDraw;

/* ---- the calls (each goes to the backend in use) ---- */
typedef struct PxrBackend
{
    const char *name;
    /* buffers: the backend keeps whatever copy it needs; changing a buffer a draw of this frame already read is fine */
    PxrBuf (*bufCreate)(void);
    void (*bufData)(PxrBuf b, size_t bytes, const void *data); /* data null: zeros */
    void (*bufSubData)(PxrBuf b, size_t offset, size_t bytes, const void *data);
    void (*bufDelete)(PxrBuf b);
    /* textures */
    PxrTex (*texCreate)(void);
    /* (re)makes its picture (level count 0: every level down to 1 x 1): layers 0 = a plain 2D texture, else a 2D array of that many layers. Keeps level 0 when
     * only the level count grows */
    void (*texImage)(PxrTex t, int format, int w, int h, int layers, int levels);
    void (*texUpload)(PxrTex t, int level, int layer, int x, int y, int w, int h, const void *pixels); /* GPU layout, rows packed */
    void (*texParams)(PxrTex t, int minFilter, int magFilter, int wrapS, int wrapT, int maxLevel, float anisotropy, float lodBias);
    void (*texSwizzle)(PxrTex t, const int rgba[4]); /* OpenGL RED/GREEN/BLUE/ALPHA/ZERO/ONE */
    void (*texMipmaps)(PxrTex t);
    int (*texRead)(PxrTex t, int level, int layer, int x, int y, int w, int h, void *out); /* GPU layout; 0: failed */
    void (*texCopyFromTarget)(PxrTex t, int level, int layer, int dx, int dy, PxrTarget src, int sx, int sy, int w, int h);
    void (*texCopy)(PxrTex src, int srcLevel, int sx, int sy, int sLayer, PxrTex dst, int dstLevel, int dx, int dy, int dLayer, int w, int h, int layers);
    void (*texDelete)(PxrTex t);
    void (*texInfo)(PxrTex t, int *format, int *w, int *h, int *layers, int *levels);
    /* targets: one colour texture and / or one depth texture */
    PxrTarget (*targetCreate)(void);
    void (*targetAttach)(PxrTarget f, PxrTex color, PxrTex depth); /* 0: none; PXR_KEEP: that one left as it is */
    void (*targetDelete)(PxrTarget f);
    void (*targetInfo)(PxrTarget f, int *w, int *h, int *colorFormat, int *hasDepth); /* colorFormat 0: no colour */
    void (*clear)(PxrTarget f, const PxrState *s, int color, const float rgba[4], int depth, float z); /* inside the scissor box */
    void (*blit)(PxrTarget src, PxrTarget dst, const int s[4], const int d[4], int color, int depth, int linear); /* x0 y0 x1 y1 */
    int (*readPixels)(PxrTarget f, int x, int y, int w, int h, void *out); /* the colour's GPU layout (the window: RGBA8),
                                                                              rows from the bottom; 0: failed */
    /* programs: GLSL 330 text, attribute locations named before linking. Uniform locations: as the backend gives them
     * (-1: none); an array element's location is its first one's + the element */
    PxrProg (*progCreate)(void);
    int (*progLink)(PxrProg p, const char *vs, const char *fs, const char *const *attribNames, const int *attribLocs, int numAttribs);
    const char *(*progLog)(PxrProg p);
    /* what OpenGL tells of a linked program: its uniforms (texture uniforms included) and vertex inputs. type: OpenGL's
     * (FLOAT_VEC4, SAMPLER_2D ...); returns 0 past the end */
    int (*progUniformInfo)(PxrProg p, int index, char *name, int max, int *size, uint32_t *type);
    int (*progAttribInfo)(PxrProg p, int index, char *name, int max, int *size, uint32_t *type);
    void (*progDelete)(PxrProg p);
    int (*uniformLocation)(PxrProg p, const char *name);
    int (*attribLocation)(PxrProg p, const char *name);
    /* comps per column, cols (1, or a matrix's columns, column after column), count array elements. A texture
     * uniform takes its unit as PXR_INT */
    void (*uniform)(PxrProg p, int location, int kind, int comps, int cols, int count, const void *values);
    void (*getUniform)(PxrProg p, int location, void *out); /* (4-byte values) */
    int (*blockIndex)(PxrProg p, const char *name); /* -1: none */
    void (*blockBinding)(PxrProg p, int index, int binding);
    /* draws */
    void (*draw)(PxrTarget f, const PxrState *s, const PxrDraw *d);
    void (*finish)(void); /* everything so far done on the GPU */
    int maxTextureSize;
    float maxAnisotropy;
    /* port 10500: GPU queries (null: none). A query (ids 1..) counts the samples that pass the depth test between
     * queryBegin and queryEnd, over every target drawn (OpenGL's SAMPLES_PASSED), or takes the GPU's time when
     * queryTimestamp is reached (ns). queryResult never waits: 1 ready (*value set), 0 not yet, -1 no such query */
    uint32_t (*queryCreate)(void);
    void (*queryDelete)(uint32_t q);
    void (*queryBegin)(uint32_t q);
    void (*queryEnd)(uint32_t q);
    void (*queryTimestamp)(uint32_t q);
    int (*queryResult)(uint32_t q, uint64_t *value);
    /* port 10510: OpenGL's program binaries (null: none; Vulkan keeps its own pipeline cache). progBinary: out null
     * gives the length; returns the bytes (0: none). progLoadBinary: 1 when the program is linked from it */
    int (*progBinary)(PxrProg p, void *out, int max, uint32_t *format);
    int (*progLoadBinary)(PxrProg p, uint32_t format, const void *data, int bytes);
    /* port 10510: the driver's own name strings (OpenGL VENDOR / RENDERER), null: none */
    const char *(*driverString)(uint32_t name);
} PxrBackend;

void pxrUse(const PxrBackend *b); /* the backend the calls below go to */
const PxrBackend *pxr(void);      /* (null until one is chosen) */

const PxrBackend *pxrVulkan(void); /* ps2x_gfx_vk.cpp (null when native Vulkan isn't running) */
/* ps2x_render_gl.c: OpenGL through these function pointers (the real driver's, or SDL_GPU's OpenGL layer for
 * DIRECTX 9 / VULKAN-through-SDL_GPU). getProc: the loader */
const PxrBackend *pxrOpenGL(void *(*getProc)(const char *name));
/* port 10510 (12-18: OpenGL is the reference and runs through the universal calls first): RENDERER OPENGL with
 * the game's OpenGL (the drawing layer, librw, ps2x_librw_draw.cpp, the universal calls) going through the base's
 * OpenGL front end (pxrGlProc) onto the OpenGL backend, as native VULKAN does onto Vulkan: one path for every
 * renderer, a bug fixed above the backend fixed for all. Started once on the window's thread with its context current
 * (realProc: the driver's loader); 0 when off (PS2X_10510_OFF=1, or the driver lacks a function): OpenGL as before.
 * pxrGlBaseOn10510: started. pxrGlBaseDirty10510: something drew with OpenGL itself (the F1 panel's ImGui): what the
 * backend keeps of OpenGL's state is asked again */
int pxrGlBase10510(void *(*realProc)(const char *name));
int pxrGlBaseOn10510(void);
int pxrGpuBase10511(void *(*gpuProc)(const char *name)); /* port 10511: the same onto SDL_GPU's OpenGL layer (DIRECTX 9) */
void pxrGlBaseDirty10510(void);
/* port 10513 (12-18: OpenGL, DirectX 9 and Vulkan all under the shared base): RENDERER DIRECTX 9 as the base's
 * own backend on Direct3D 9Ex (ps2x_render_d3d9.cpp, Windows only): the game's OpenGL goes through the front end
 * (pxrGlProc) onto it, as on OPENGL (10510) and native VULKAN; texture arrays are port 9952's atlas. Started on the
 * window (its HWND) instead of SDL_GPU; 0 when it can't start (DIRECTX 9 as before then). pxrD3d9Wanted10513: 0 with
 * PS2X_10513_OFF=1 (or not on Windows). Present / Resize / Vsync: the window's; Stop: everything let go */
int pxrD3d9Wanted10513(void);
int pxrD3d9Start10513(void *hwnd, int w, int h, int vsync);
int pxrD3d9On10513(void);
void pxrD3d9Present10513(void);
void pxrD3d9Resize10513(int w, int h);
void pxrD3d9Vsync10513(int on);
void pxrD3d9Stop10513(void);
void pxrGlBaseMark10513(int on); /* (ps2x_render_gl.c: the front end's "started" mark) */

/* ps2x_render_glapi.c (port 8503): OpenGL 3.3, the part librw's OpenGL 3 driver and ps2x_librw_draw.cpp use (the
 * function list SDL_GPU's OpenGL layer answers, 6625), answered on the backend in use: what the game's OpenGL code
 * draws goes through the shared base. name: "glDrawArrays" ...; null for a function not answered. pxrGlForget: every
 * object and setting forgotten (the backend stopped) */
void *pxrGlProc(const char *name);
void pxrGlForget(void);
/* port 9999i: the one OpenGL state as it is now (blend, depth, masks, cull, scissor, viewport) and the framebuffer
 * drawn into, for the drawing layer's own clears and draws (one context: they use what is set, as on OpenGL) */
const PxrState *pxrGlState(void);
PxrTarget pxrGlDrawTarget(void);

/* port 8503: graphics-chip memory (VRAM) counted where it is made, once for every renderer: what goes through the
 * base (librw's textures, picture targets and buffers). One budget per platform: PXR_VRAM_BUDGET_MB (a build's
 * default: 0 = none on PC; the 3DS build sets 6, 12-17 "under 6mb for the 3ds port"), or PS2X_VRAM_BUDGET_MB.
 * The log says when the total first passes each 8 MB and when it goes over the budget; pxrVramUsed is what later
 * steps (targets shared, textures sent away when not seen, the joining arrays) check before they make more. */
#ifndef PXR_VRAM_BUDGET_MB
#define PXR_VRAM_BUDGET_MB 0
#endif
enum PxrVramKind
{
    PXR_VRAM_TEXTURES = 0, /* pictures, colour targets among them */
    PXR_VRAM_TARGETS,      /* depth targets */
    PXR_VRAM_BUFFERS,      /* vertex, index and uniform buffers */
    PXR_VRAM_KINDS
};
void pxrVramAdd(int kind, long long bytes);
size_t pxrVramUsed(int kind); /* kind < 0: all */
size_t pxrVramBudget(void);   /* bytes; 0 = none */

/* port 8503: the off switch. PS2X_8503_OFF=1: native VULKAN as 8501 (no librw there: the GS draws the picture), and
 * RENDERER VULKAN is native only with vulkan_native=1, as before. (OPENGL keeps calling the driver straight: going
 * through the base gives the same picture (cloud check) but nothing gained there; ps2x_render_gl.c is the base's
 * OpenGL backend for tools and tests) */
static inline int pxrOff8503(void)
{
    const char *e = getenv("PS2X_8503_OFF");
    return e && e[0] == '1';
}

#ifdef __cplusplus
}
#endif
#endif
