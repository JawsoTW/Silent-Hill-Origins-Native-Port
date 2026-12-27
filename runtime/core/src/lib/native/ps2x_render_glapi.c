/* port 8503: OpenGL 3.3 answered on the shared renderer base (ps2x_render.h). librw's OpenGL 3 driver and
 * ps2x_librw_draw.cpp speak OpenGL; with a backend that isn't OpenGL itself (VULKAN drawn by our own Vulkan code) their
 * calls come here (through librw's loader and glw::proc), are kept as OpenGL keeps them (bindings, vertex arrays,
 * texture units, the draw state, pixel store), and each draw goes to the backend as one pxr draw with everything it
 * needs. The functions answered and how are the ones SDL_GPU's OpenGL layer (ps2x_glgpu.cpp, 6625 on) answers, which the
 * game is known to need and to be happy with, plus OpenGL's separate 2D / 2D-array binding on each texture unit (9951's
 * joined draws). Object names are the backend's own (textures, buffers, framebuffers, programs), so the drawing layer's
 * textures and OpenGL's share one numbering, as in one OpenGL context. Plain C; one drawing thread. */
#include "ps2x_render.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) && !defined(_WIN64)
#define GLAPI8503 __stdcall
#else
#define GLAPI8503
#endif

typedef unsigned int GLenum;
typedef unsigned int GLuint;
typedef int GLint;
typedef int GLsizei;
typedef unsigned char GLboolean;
typedef float GLfloat;
typedef double GLdouble;
typedef char GLchar;
typedef unsigned char GLubyte;
typedef unsigned int GLbitfield;
typedef ptrdiff_t GLintptr;
typedef ptrdiff_t GLsizeiptr;

enum
{
    K_TRIANGLE_FAN = 6,
    K_BYTE = 0x1400, K_UNSIGNED_BYTE = 0x1401, K_SHORT = 0x1402, K_UNSIGNED_SHORT = 0x1403, K_INT = 0x1404,
    K_UNSIGNED_INT = 0x1405, K_FLOAT = 0x1406, K_HALF_FLOAT = 0x140B,
    K_UNSIGNED_SHORT_5_6_5 = 0x8363, K_UNSIGNED_SHORT_4_4_4_4 = 0x8033, K_UNSIGNED_SHORT_5_5_5_1 = 0x8034,
    K_RED = 0x1903, K_GREEN = 0x1904, K_BLUE = 0x1905, K_ALPHA = 0x1906, K_RGB = 0x1907, K_RGBA = 0x1908, K_RG = 0x8227,
    K_RED_INTEGER = 0x8D94, K_DEPTH_COMPONENT = 0x1902, K_DEPTH_STENCIL = 0x84F9,
    K_R8 = 0x8229, K_RG8 = 0x822B, K_R8UI = 0x8232, K_R16F = 0x822D, K_R32F = 0x822E, K_RGBA16F = 0x881A, K_RGBA32F = 0x8814,
    K_DEPTH_COMPONENT16 = 0x81A5, K_DEPTH_COMPONENT24 = 0x81A6, K_DEPTH_COMPONENT32 = 0x81A7, K_DEPTH_COMPONENT32F = 0x8CAC,
    K_DEPTH24_STENCIL8 = 0x88F0, K_DEPTH32F_STENCIL8 = 0x8CAD,
    K_TEXTURE_2D = 0x0DE1, K_TEXTURE_2D_ARRAY = 0x8C1A, K_TEXTURE0 = 0x84C0,
    K_TEXTURE_MAG_FILTER = 0x2800, K_TEXTURE_MIN_FILTER = 0x2801, K_TEXTURE_WRAP_S = 0x2802, K_TEXTURE_WRAP_T = 0x2803,
    K_TEXTURE_MAX_LEVEL = 0x813D, K_TEXTURE_LOD_BIAS = 0x8501, K_TEXTURE_MAX_ANISOTROPY = 0x84FE,
    K_TEXTURE_SWIZZLE_R = 0x8E42, K_TEXTURE_SWIZZLE_A = 0x8E45, K_TEXTURE_SWIZZLE_RGBA = 0x8E46,
    K_NEAREST = 0x2600, K_LINEAR = 0x2601, K_NEAREST_MIPMAP_LINEAR = 0x2702, K_REPEAT = 0x2901,
    K_ARRAY_BUFFER = 0x8892, K_ELEMENT_ARRAY_BUFFER = 0x8893, K_UNIFORM_BUFFER = 0x8A11,
    K_FRAMEBUFFER = 0x8D40, K_READ_FRAMEBUFFER = 0x8CA8, K_DRAW_FRAMEBUFFER = 0x8CA9,
    K_COLOR_ATTACHMENT0 = 0x8CE0, K_DEPTH_ATTACHMENT = 0x8D00, K_DEPTH_STENCIL_ATTACHMENT = 0x821A,
    K_FRAMEBUFFER_COMPLETE = 0x8CD5, K_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT = 0x8CD7,
    K_COLOR_BUFFER_BIT = 0x4000, K_DEPTH_BUFFER_BIT = 0x0100,
    K_BLEND = 0x0BE2, K_DEPTH_TEST = 0x0B71, K_CULL_FACE = 0x0B44, K_SCISSOR_TEST = 0x0C11, K_STENCIL_TEST = 0x0B90,
    K_POLYGON_OFFSET_FILL = 0x8037, K_CW = 0x0900, K_CCW = 0x0901, K_BACK = 0x0405,
    K_VERTEX_SHADER = 0x8B31, K_FRAGMENT_SHADER = 0x8B30, K_COMPILE_STATUS = 0x8B81, K_LINK_STATUS = 0x8B82,
    K_INFO_LOG_LENGTH = 0x8B84, K_ACTIVE_UNIFORMS = 0x8B86, K_ACTIVE_ATTRIBUTES = 0x8B89, K_SHADER_TYPE = 0x8B4F,
    K_ATTACHED_SHADERS = 0x8B85, K_ACTIVE_UNIFORM_MAX_LENGTH = 0x8B87, K_ACTIVE_ATTRIBUTE_MAX_LENGTH = 0x8B8A,
    K_SHADER_SOURCE_LENGTH = 0x8B88, K_PROGRAM_BINARY_LENGTH = 0x8741, K_FLOAT_VEC4 = 0x8B52,
    K_VENDOR = 0x1F00, K_RENDERER = 0x1F01, K_VERSION = 0x1F02, K_EXTENSIONS = 0x1F03, K_SHADING_LANGUAGE_VERSION = 0x8B8C,
    K_UNPACK_ALIGNMENT = 0x0CF5, K_PACK_ALIGNMENT = 0x0D05, K_UNPACK_ROW_LENGTH = 0x0CF2, K_PACK_ROW_LENGTH = 0x0D02,
    /* glGet */
    K_VIEWPORT = 0x0BA2, K_SCISSOR_BOX = 0x0C10, K_DRAW_FRAMEBUFFER_BINDING = 0x8CA6, K_READ_FRAMEBUFFER_BINDING = 0x8CAA,
    K_CURRENT_PROGRAM = 0x8B8D, K_TEXTURE_BINDING_2D = 0x8069, K_TEXTURE_BINDING_2D_ARRAY = 0x8C1D, K_ACTIVE_TEXTURE = 0x84E0,
    K_ARRAY_BUFFER_BINDING = 0x8894, K_ELEMENT_ARRAY_BUFFER_BINDING = 0x8895, K_VERTEX_ARRAY_BINDING = 0x85B5,
    K_UNIFORM_BUFFER_BINDING = 0x8A28, K_RENDERBUFFER_BINDING = 0x8CA7, K_BLEND_SRC_RGB = 0x80C9, K_BLEND_DST_RGB = 0x80C8,
    K_BLEND_SRC_ALPHA = 0x80CB, K_BLEND_DST_ALPHA = 0x80CA, K_BLEND_EQUATION_RGB = 0x8009, K_BLEND_EQUATION_ALPHA = 0x883D,
    K_DEPTH_FUNC = 0x0B74, K_CULL_FACE_MODE = 0x0B45, K_FRONT_FACE = 0x0B46, K_DEPTH_WRITEMASK = 0x0B72,
    K_COLOR_WRITEMASK = 0x0C23, K_MAX_SAMPLES = 0x8D57, K_MAX_UNIFORM_BUFFER_BINDINGS = 0x8A2F,
    K_UNIFORM_BUFFER_OFFSET_ALIGNMENT = 0x8A34, K_NUM_EXTENSIONS = 0x821D, K_MAJOR_VERSION = 0x821B, K_MINOR_VERSION = 0x821C,
    K_MAX_TEXTURE_SIZE = 0x0D33, K_MAX_TEXTURE_IMAGE_UNITS = 0x8872, K_MAX_COMBINED_TEXTURE_IMAGE_UNITS = 0x8B4D,
    K_MAX_VERTEX_ATTRIBS = 0x8869, K_MAX_ARRAY_TEXTURE_LAYERS = 0x88FF, K_NUM_PROGRAM_BINARY_FORMATS = 0x87FE,
    K_MAX_TEXTURE_MAX_ANISOTROPY = 0x84FF, K_COLOR_CLEAR_VALUE = 0x0C22, K_DEPTH_CLEAR_VALUE = 0x0B73,
    K_POLYGON_OFFSET_FACTOR = 0x8038, K_POLYGON_OFFSET_UNITS = 0x2A00, K_MAX_RENDERBUFFER_SIZE = 0x84E8,
    K_MAX_VIEWPORT_DIMS = 0x0D3A, K_MAX_VERTEX_UNIFORM_COMPONENTS = 0x8B4A, K_MAX_FRAGMENT_UNIFORM_COMPONENTS = 0x8B49,
    K_MAX_UNIFORM_BLOCK_SIZE = 0x8A30
};

#define K_INVALID_INDEX 0xFFFFFFFFu

static void note8503(const char *what)
{
    static const char *said[64];
    static int n;
    for (int i = 0; i < n; ++i)
        if (said[i] == what || strcmp(said[i], what) == 0)
            return;
    if (n < 64)
        said[n++] = what;
    fprintf(stderr, "[gfx] port 8503: OpenGL on the shared base: %s\n", what);
}

/* ---------------------------------------------------------------- what is kept */
typedef struct
{
    uint8_t enabled, size, norm;
    GLuint buffer;
    GLenum type;
    GLsizei stride;
    uintptr_t offset;
} Attr8503;
typedef struct
{
    uint8_t live;
    Attr8503 a[PXR_ATTRIBS];
    GLuint element;
} Vao8503;
typedef struct
{
    uint8_t live, made;
    int format;           /* PxrFormat */
    GLenum internal;      /* as given */
    int w, h, layers, levels, defined;
    GLint minF, magF, wrapS, wrapT, maxLevel;
    float aniso, lodBias;
    uint8_t foreign;      /* port 9999c: made by the drawing layer, not here (not counted, not ours to size) */
    size_t bytes; /* port 8503: its room on the graphics chip, counted toward pxrVramUsed */
    int vramKind;
    uint8_t shrink; /* port 10512: kept this many halvings smaller (the platform's VRAM budget); w / h are the kept size */
} Tex8503;
typedef struct
{
    size_t bytes; /* port 8503: a buffer's room on the graphics chip */
} BufSz8503;
typedef struct
{
    uint8_t live;
    GLenum type;
    char *src;
} Shader8503;
typedef struct
{
    uint8_t live, linked;
    GLuint attached[4];
    int nAttached;
    char **attribNames;
    int *attribLocs;
    int nAttribs;
} Prog8503;
typedef struct
{
    uint8_t live;
    PxrTex tex;
} Rb8503;

#define TABLE8503(T, name)                                                                                                  \
    static T *name;                                                                                                       \
    static size_t name##N;                                                                                                \
    static T *name##At(GLuint id, int grow)                                                                               \
    {                                                                                                                     \
        if (id == 0 || id > (1u << 22))                                                                                   \
            return NULL;                                                                                                  \
        if (id >= name##N)                                                                                                \
        {                                                                                                                 \
            if (!grow)                                                                                                    \
                return NULL;                                                                                              \
            size_t n = name##N ? name##N : 64;                                                                            \
            while (n <= id)                                                                                               \
                n *= 2;                                                                                                   \
            T *m = (T *)realloc(name, n * sizeof(T));                                                                     \
            if (!m)                                                                                                       \
                return NULL;                                                                                              \
            memset(m + name##N, 0, (n - name##N) * sizeof(T));                                                            \
            name = m;                                                                                                     \
            name##N = n;                                                                                                  \
        }                                                                                                                 \
        return &name[id];                                                                                                 \
    }
TABLE8503(Vao8503, g_vao)
TABLE8503(Tex8503, g_tex)
TABLE8503(Shader8503, g_sh)
TABLE8503(Prog8503, g_prog)
TABLE8503(Rb8503, g_rb)
TABLE8503(BufSz8503, g_bufSz)
/* port 11502 (12-23, Linux Vulkan play-through; 12-20 log: "VRAM through the renderer base" depth part grew from
   2 MB to 829 MB over 2 hours while textures stayed at 360-450 MB). The drawing layer's render pictures get a depth
   renderbuffer (LoadRenderTexture), and UnloadRenderTexture frees it only through glGetFramebufferAttachmentParameteriv
   (which depth is attached, and what kind), as raylib does. This front end answered 0 to that, so no depth buffer of
   a freed picture was ever deleted: every remade picture (the light picture at each 16:9 <-> 16:10 shape change, menu
   and copy pictures) left its depth behind on the GPU, on every renderer that goes through the shared base (Vulkan,
   OpenGL base, DirectX 9). Now each frame buffer remembers what is attached to it and the query answers it, so the
   depth buffer is deleted with its picture. Plain C. PS2X_11502_OFF=1: answers 0, as before */
typedef struct
{
    GLuint color, depth;
    uint8_t colorIsRb, depthIsRb;
} Fbo11502;
TABLE8503(Fbo11502, g_fbo11502)
static int on11502(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_11502_OFF");
        on = (e && e[0] == '1') ? 0 : 1;
        fprintf(stderr, "[gpu] port 11502: frame buffers tell what is attached, so a freed picture's depth buffer is deleted%s\n",
                on ? " (PS2X_11502_OFF=1: off)" : " - OFF (PS2X_11502_OFF)");
    }
    return on;
}
static void note11502(GLuint f, GLenum point, GLuint obj, int isRb)
{
    Fbo11502 *b = on11502() ? g_fbo11502At(f, 1) : NULL;
    if (!b)
        return;
    if (point == 0x8CE0u /* GL_COLOR_ATTACHMENT0 */)
        b->color = obj, b->colorIsRb = (uint8_t)isRb;
    else if (point == 0x8D00u /* GL_DEPTH_ATTACHMENT */ || point == 0x821Au /* GL_DEPTH_STENCIL_ATTACHMENT */)
        b->depth = obj, b->depthIsRb = (uint8_t)isRb;
}

static struct
{
    int ready;
    PxrState st;
    uint8_t stencilTest;
    GLenum frontFace;
    Vao8503 defVao;
    GLuint vao, arrayBuffer, uniformBuffer, renderbuffer, program, drawFbo, readFbo;
    PxrUbo ubo[PXR_UBOS];
    GLuint unit2d[PXR_UNITS], unitArr[PXR_UNITS];
    int activeUnit;
    float generic[PXR_ATTRIBS][4];
    GLint unpackAlign, packAlign, unpackRow, packRow;
    float clearC[4];
    double clearD;
    GLint clearS;
    GLenum stFunc, stFail, stZFail, stZPass;
    GLint stRef;
    GLuint stMask, stWrite;
    GLuint nextShader, nextVao, nextRb;
    char version[96], renderer[96];
} G8503;

static void ready8503(void)
{
    if (G8503.ready)
        return;
    memset(&G8503, 0, sizeof G8503);
    G8503.ready = 1;
    pxrStateDefault(&G8503.st);
    G8503.frontFace = K_CCW;
    for (int i = 0; i < PXR_ATTRIBS; ++i)
        G8503.generic[i][3] = 1.0f;
    G8503.unpackAlign = G8503.packAlign = 4;
    G8503.clearD = 1.0;
    G8503.stFunc = 0x0207; /* ALWAYS */
    G8503.stFail = G8503.stZFail = G8503.stZPass = 0x1E00; /* KEEP */
    G8503.stMask = G8503.stWrite = 0xFFFFFFFFu;
    G8503.nextShader = G8503.nextVao = G8503.nextRb = 1;
    const PxrBackend *b = pxr();
    snprintf(G8503.version, sizeof G8503.version, "3.3 ps2x shared base (%s)", b ? b->name : "none");
    snprintf(G8503.renderer, sizeof G8503.renderer, "ps2x %s", b ? b->name : "none");
}

const PxrState *pxrGlState(void) /* port 9999i */
{
    ready8503();
    return &G8503.st;
}
PxrTarget pxrGlDrawTarget(void) /* port 9999i */
{
    ready8503();
    return G8503.drawFbo;
}
void pxrGlForget(void)
{
    for (size_t i = 0; i < g_shN; ++i)
        free(g_sh[i].src);
    for (size_t i = 0; i < g_progN; ++i)
    {
        for (int k = 0; k < g_prog[i].nAttribs; ++k)
            free(g_prog[i].attribNames[k]);
        free(g_prog[i].attribNames);
        free(g_prog[i].attribLocs);
    }
    for (size_t i = 0; i < g_texN; ++i)
        pxrVramAdd(g_tex[i].vramKind, -(long long)g_tex[i].bytes);
    for (size_t i = 0; i < g_bufSzN; ++i)
        pxrVramAdd(PXR_VRAM_BUFFERS, -(long long)g_bufSz[i].bytes);
    free(g_vao), free(g_tex), free(g_sh), free(g_prog), free(g_rb), free(g_bufSz);
    g_vao = NULL, g_tex = NULL, g_sh = NULL, g_prog = NULL, g_rb = NULL, g_bufSz = NULL;
    g_vaoN = g_texN = g_shN = g_progN = g_rbN = g_bufSzN = 0;
    G8503.ready = 0;
}

static Vao8503 *curVao(void)
{
    Vao8503 *v = G8503.vao ? g_vaoAt(G8503.vao, 0) : NULL;
    return v && v->live ? v : &G8503.defVao;
}

/* ---------------------------------------------------------------- state */
#define GLFN8503(ret, name, args) static ret GLAPI8503 name args

GLFN8503(const GLubyte *, x_glGetString, (GLenum n))
{
    ready8503();
    switch (n)
    {
    case K_VERSION: return (const GLubyte *)G8503.version;
    case K_RENDERER: /* port 10510: on OPENGL the driver's own names (the GPU's name in the log, 4438's cache key, AMD checks) */
        if (pxr() && pxr()->driverString && pxr()->driverString(n))
            return (const GLubyte *)pxr()->driverString(n);
        return (const GLubyte *)G8503.renderer;
    case K_VENDOR:
        if (pxr() && pxr()->driverString && pxr()->driverString(n))
            return (const GLubyte *)pxr()->driverString(n);
        return (const GLubyte *)"ps2x";
    case K_SHADING_LANGUAGE_VERSION: return (const GLubyte *)"3.30";
    case K_EXTENSIONS: return (const GLubyte *)"GL_ps2x_shared_base";
    default: return NULL;
    }
}
GLFN8503(const GLubyte *, x_glGetStringi, (GLenum n, GLuint i))
{
    (void)n, (void)i;
    return (const GLubyte *)"GL_ps2x_shared_base";
}
GLFN8503(void, x_glGetIntegerv, (GLenum n, GLint *v))
{
    ready8503();
    const PxrBackend *b = pxr();
    switch (n)
    {
    case K_NUM_EXTENSIONS: *v = 1; break;
    case K_MAJOR_VERSION: *v = 3; break;
    case K_MINOR_VERSION: *v = 3; break;
    case K_MAX_TEXTURE_SIZE:
    case K_MAX_RENDERBUFFER_SIZE: *v = b && b->maxTextureSize ? b->maxTextureSize : 8192; break;
    case K_MAX_VIEWPORT_DIMS: v[0] = v[1] = b && b->maxTextureSize ? b->maxTextureSize : 8192; break;
    case K_MAX_TEXTURE_IMAGE_UNITS:
    case K_MAX_COMBINED_TEXTURE_IMAGE_UNITS: *v = PXR_UNITS; break;
    case K_MAX_VERTEX_ATTRIBS: *v = PXR_ATTRIBS; break;
    case K_MAX_ARRAY_TEXTURE_LAYERS: *v = 256; break;
    case K_MAX_VERTEX_UNIFORM_COMPONENTS:
    case K_MAX_FRAGMENT_UNIFORM_COMPONENTS: *v = 4096; break;
    case K_MAX_UNIFORM_BLOCK_SIZE: *v = 65536; break;
    case 0x8DFB: /* port 9999e: MAX_VERTEX_UNIFORM_VECTORS (was 0: 8111 turned GPU posing off) */
    case 0x8DFD: *v = 1024; break; /* MAX_FRAGMENT_UNIFORM_VECTORS */
    case K_VIEWPORT: memcpy(v, G8503.st.viewport, sizeof G8503.st.viewport); break;
    case K_SCISSOR_BOX: memcpy(v, G8503.st.scissor, sizeof G8503.st.scissor); break;
    case K_DRAW_FRAMEBUFFER_BINDING: *v = (GLint)G8503.drawFbo; break;
    case K_READ_FRAMEBUFFER_BINDING: *v = (GLint)G8503.readFbo; break;
    case K_CURRENT_PROGRAM: *v = (GLint)G8503.program; break;
    case K_TEXTURE_BINDING_2D: *v = (GLint)G8503.unit2d[G8503.activeUnit]; break;
    case K_TEXTURE_BINDING_2D_ARRAY: *v = (GLint)G8503.unitArr[G8503.activeUnit]; break;
    case K_ACTIVE_TEXTURE: *v = (GLint)(K_TEXTURE0 + G8503.activeUnit); break;
    case K_ARRAY_BUFFER_BINDING: *v = (GLint)G8503.arrayBuffer; break;
    case K_ELEMENT_ARRAY_BUFFER_BINDING: *v = (GLint)curVao()->element; break;
    case K_VERTEX_ARRAY_BINDING: *v = (GLint)G8503.vao; break;
    case K_UNIFORM_BUFFER_BINDING: *v = (GLint)G8503.uniformBuffer; break;
    case K_RENDERBUFFER_BINDING: *v = (GLint)G8503.renderbuffer; break;
    case K_UNPACK_ALIGNMENT: *v = G8503.unpackAlign; break;
    case K_PACK_ALIGNMENT: *v = G8503.packAlign; break;
    case K_UNPACK_ROW_LENGTH: *v = G8503.unpackRow; break;
    case K_PACK_ROW_LENGTH: *v = G8503.packRow; break;
    case K_BLEND_SRC_RGB: *v = G8503.st.src; break;
    case K_BLEND_DST_RGB: *v = G8503.st.dst; break;
    case K_BLEND_SRC_ALPHA: *v = G8503.st.srcA; break;
    case K_BLEND_DST_ALPHA: *v = G8503.st.dstA; break;
    case K_BLEND_EQUATION_RGB: *v = G8503.st.eq; break;
    case K_BLEND_EQUATION_ALPHA: *v = G8503.st.eqA; break;
    case K_DEPTH_FUNC: *v = G8503.st.depthFunc; break;
    case K_CULL_FACE_MODE: *v = G8503.st.cullFace; break;
    case K_FRONT_FACE: *v = (GLint)G8503.frontFace; break;
    case K_DEPTH_WRITEMASK: *v = G8503.st.depthWrite; break;
    case K_COLOR_WRITEMASK:
        for (int i = 0; i < 4; ++i)
            v[i] = (G8503.st.colorMask >> i) & 1;
        break;
    case K_BLEND: *v = G8503.st.blend; break;
    case K_DEPTH_TEST: *v = G8503.st.depthTest; break;
    case K_CULL_FACE: *v = G8503.st.cull; break;
    case K_SCISSOR_TEST: *v = G8503.st.scissorTest; break;
    case K_STENCIL_TEST: *v = G8503.stencilTest; break;
    case K_MAX_SAMPLES: *v = 1; break;
    case K_MAX_UNIFORM_BUFFER_BINDINGS: *v = PXR_UBOS; break;
    case K_UNIFORM_BUFFER_OFFSET_ALIGNMENT: *v = 256; break;
    case K_NUM_PROGRAM_BINARY_FORMATS: *v = pxr() && pxr()->progBinary ? 1 : 0; break; /* (port 10510: OpenGL's; else none) */
    default: *v = 0; break;
    }
}
GLFN8503(GLenum, x_glGetError, (void)) { return 0; }
GLFN8503(void, x_glFinish, (void))
{
    if (pxr() && pxr()->finish)
        pxr()->finish();
}
GLFN8503(void, x_glFlush, (void)) {}
GLFN8503(void, x_glTextureBarrier, (void)) {} /* (a draw that reads its own target reads a copy made just before: the backend) */

static void setCap(GLenum cap, uint8_t on)
{
    ready8503();
    switch (cap)
    {
    case K_BLEND: G8503.st.blend = on; break;
    case K_DEPTH_TEST: G8503.st.depthTest = on; break;
    case K_CULL_FACE: G8503.st.cull = on; break;
    case K_SCISSOR_TEST: G8503.st.scissorTest = on; break;
    case K_STENCIL_TEST: G8503.stencilTest = on; break;
    case K_POLYGON_OFFSET_FILL: G8503.st.polyOffset = on; break;
    default: break;
    }
}
GLFN8503(void, x_glEnable, (GLenum c)) { setCap(c, 1); }
GLFN8503(void, x_glDisable, (GLenum c)) { setCap(c, 0); }
GLFN8503(GLboolean, x_glIsEnabled, (GLenum c))
{
    GLint v = 0;
    switch (c)
    {
    case K_BLEND: case K_DEPTH_TEST: case K_CULL_FACE: case K_SCISSOR_TEST: case K_STENCIL_TEST:
        x_glGetIntegerv(c, &v);
        break;
    case K_POLYGON_OFFSET_FILL: v = G8503.st.polyOffset; break;
    default: break;
    }
    return (GLboolean)(v != 0);
}
GLFN8503(void, x_glBlendFunc, (GLenum s, GLenum d))
{
    ready8503();
    G8503.st.src = G8503.st.srcA = (int32_t)s;
    G8503.st.dst = G8503.st.dstA = (int32_t)d;
}
GLFN8503(void, x_glBlendFuncSeparate, (GLenum s, GLenum d, GLenum sa, GLenum da))
{
    ready8503();
    G8503.st.src = (int32_t)s, G8503.st.dst = (int32_t)d, G8503.st.srcA = (int32_t)sa, G8503.st.dstA = (int32_t)da;
}
GLFN8503(void, x_glBlendEquation, (GLenum e))
{
    ready8503();
    G8503.st.eq = G8503.st.eqA = (int32_t)e;
}
GLFN8503(void, x_glBlendEquationSeparate, (GLenum e, GLenum ea))
{
    ready8503();
    G8503.st.eq = (int32_t)e, G8503.st.eqA = (int32_t)ea;
}
GLFN8503(void, x_glDepthFunc, (GLenum f))
{
    ready8503();
    G8503.st.depthFunc = (int32_t)f;
}
GLFN8503(void, x_glDepthMask, (GLboolean m))
{
    ready8503();
    G8503.st.depthWrite = m ? 1 : 0;
}
GLFN8503(void, x_glCullFace, (GLenum m))
{
    ready8503();
    G8503.st.cullFace = (int32_t)m;
}
GLFN8503(void, x_glFrontFace, (GLenum m))
{
    ready8503();
    G8503.frontFace = m;
    G8503.st.frontCW = m == K_CW;
}
GLFN8503(void, x_glColorMask, (GLboolean r, GLboolean g, GLboolean b, GLboolean a))
{
    ready8503();
    G8503.st.colorMask = (uint8_t)((r ? 1 : 0) | (g ? 2 : 0) | (b ? 4 : 0) | (a ? 8 : 0));
}
GLFN8503(void, x_glViewport, (GLint x, GLint y, GLsizei w, GLsizei h))
{
    ready8503();
    G8503.st.viewport[0] = x, G8503.st.viewport[1] = y, G8503.st.viewport[2] = w, G8503.st.viewport[3] = h;
}
GLFN8503(void, x_glScissor, (GLint x, GLint y, GLsizei w, GLsizei h))
{
    ready8503();
    G8503.st.scissor[0] = x, G8503.st.scissor[1] = y, G8503.st.scissor[2] = w, G8503.st.scissor[3] = h;
}
GLFN8503(void, x_glPolygonOffset, (GLfloat f, GLfloat u))
{
    ready8503();
    G8503.st.polyFactor = f, G8503.st.polyUnits = u;
}
/* (the stencil: kept for the getters; the game's drawing doesn't use it, as on SDL_GPU) */
GLFN8503(void, x_glStencilFunc, (GLenum f, GLint r, GLuint m))
{
    ready8503();
    G8503.stFunc = f, G8503.stRef = r, G8503.stMask = m;
}
GLFN8503(void, x_glStencilOp, (GLenum f, GLenum zf, GLenum zp))
{
    ready8503();
    G8503.stFail = f, G8503.stZFail = zf, G8503.stZPass = zp;
}
GLFN8503(void, x_glStencilMask, (GLuint m))
{
    ready8503();
    G8503.stWrite = m;
}
GLFN8503(void, x_glClearColor, (GLfloat r, GLfloat g, GLfloat b, GLfloat a))
{
    ready8503();
    G8503.clearC[0] = r, G8503.clearC[1] = g, G8503.clearC[2] = b, G8503.clearC[3] = a;
}
GLFN8503(void, x_glClearDepth, (GLdouble d))
{
    ready8503();
    G8503.clearD = d;
}
GLFN8503(void, x_glClearStencil, (GLint s))
{
    ready8503();
    G8503.clearS = s;
}
GLFN8503(void, x_glClear, (GLbitfield mask))
{
    ready8503();
    const PxrBackend *b = pxr();
    if (!b)
        return;
    /* as OpenGL clears: the colours the colour mask lets through, the depth only with depth writes on, inside the
     * scissor box when the scissor test is on (the backend does all of that from the state) */
    const int color = (mask & K_COLOR_BUFFER_BIT) && G8503.st.colorMask;
    const int depth = (mask & K_DEPTH_BUFFER_BIT) && G8503.st.depthWrite;
    if (!color && !depth)
        return;
    b->clear(G8503.drawFbo, &G8503.st, color, G8503.clearC, depth, (float)G8503.clearD);
}
GLFN8503(void, x_glPixelStorei, (GLenum n, GLint v))
{
    ready8503();
    if (n == K_UNPACK_ALIGNMENT)
        G8503.unpackAlign = v;
    else if (n == K_PACK_ALIGNMENT)
        G8503.packAlign = v;
    else if (n == K_UNPACK_ROW_LENGTH)
        G8503.unpackRow = v;
    else if (n == K_PACK_ROW_LENGTH)
        G8503.packRow = v;
}

/* ---------------------------------------------------------------- textures */
static int pxrFormatOf(GLenum internal)
{
    switch (internal)
    {
    case K_R8:
    case K_RED: return PXR_R8;
    case K_RG8:
    case K_RG: return PXR_RG8;
    case K_R8UI: return PXR_R8_WHOLE;
    case K_R32F: return PXR_R32F;
    case K_R16F: return PXR_R16F;
    case K_RGBA16F: return PXR_RGBA16F;
    case K_RGBA32F: return PXR_RGBA32F;
    case K_DEPTH_COMPONENT32:
    case K_DEPTH_COMPONENT32F:
    case K_DEPTH32F_STENCIL8: return PXR_DEPTH;
    case K_DEPTH_COMPONENT:
    case K_DEPTH_COMPONENT16:
    case K_DEPTH_COMPONENT24:
    case K_DEPTH24_STENCIL8:
    case K_DEPTH_STENCIL: return PXR_DEPTH24;
    default: return PXR_RGBA8; /* RGBA8, RGB8, 565, 5551, 4444: kept as RGBA8 */
    }
}
static int levelsFor(int w, int h)
{
    int n = 1;
    while ((w >> n) > 0 || (h >> n) > 0)
        ++n;
    return n;
}
/* port 9999c (8503 fix, 12-18: black screen on native VULKAN): the game's drawing layer (ps2x_gfx.h) makes
 * textures of its own on the same backend (one numbering, as one OpenGL context: the game's frame pictures, fonts,
 * the 2D) and hands their numbers to librw ("screen paste", 2D). OpenGL would draw them; here they were unknown to this
 * front end, so left unbound: everything black. Now such a texture is taken in as it is (the backend says its size
 * and format) and checked again each time, in case the drawing layer deleted it or made it again. */
static GLint internalOf10500(int format); /* (port 10500, below) */
static Tex8503 *adoptTex(GLuint id, Tex8503 *t)
{
    int format = 0, w = 0, h = 0, layers = 0, levels = 0;
    if (!pxr() || !pxr()->texInfo)
        return NULL;
    pxr()->texInfo(id, &format, &w, &h, &layers, &levels);
    if (w <= 0 || h <= 0)
    {
        if (t && t->foreign)
            memset(t, 0, sizeof *t); /* (gone from the drawing layer) */
        return NULL;
    }
    if (!t)
        t = g_texAt(id, 1);
    if (!t)
        return NULL;
    if (!t->live)
    {
        memset(t, 0, sizeof *t);
        t->live = 1, t->foreign = 1, t->made = 1;
        t->minF = t->magF = K_NEAREST, t->wrapS = t->wrapT = K_REPEAT, t->maxLevel = 1000; /* (the drawing layer's defaults) */
        t->aniso = 1.0f;
    }
    t->format = format ? format : PXR_RGBA8;
    t->internal = (GLenum)internalOf10500(t->format); /* (port 10500: the backend now says a drawing-layer texture's real
                                                         format; RGBA8 = 0x8058 as before) */
    t->w = w, t->h = h, t->layers = layers, t->levels = levels > 0 ? levels : 1, t->defined = t->levels;
    return t;
}
static Tex8503 *texInfo(GLuint id)
{
    Tex8503 *t = g_texAt(id, 0);
    if (t && t->live && !t->foreign)
        return t;
    return id ? adoptTex(id, t) : NULL; /* port 9999c: one of the drawing layer's own */
}
static GLuint boundId(GLenum target)
{
    return target == K_TEXTURE_2D_ARRAY ? G8503.unitArr[G8503.activeUnit] : G8503.unit2d[G8503.activeUnit];
}
static void sendParams(GLuint id, const Tex8503 *t)
{
    if (pxr())
        pxr()->texParams(id, t->minF, t->magF, t->wrapS, t->wrapT, t->maxLevel, t->aniso, t->lodBias);
}
/* port 8503: a texture's room counted again after it was (re)made: every level, every layer */
static void countTex(Tex8503 *t)
{
    size_t b = 0;
    int w = t->w, h = t->h;
    for (int l = 0; l < (t->levels > 0 ? t->levels : 1); ++l)
    {
        b += (size_t)w * (size_t)h * (size_t)pxrFormatBytes(t->format);
        w = w > 1 ? w / 2 : 1, h = h > 1 ? h / 2 : 1;
    }
    b *= (size_t)(t->layers > 0 ? t->layers : 1);
    pxrVramAdd(t->vramKind, -(long long)t->bytes);
    t->vramKind = t->format >= PXR_DEPTH ? PXR_VRAM_TARGETS : PXR_VRAM_TEXTURES; /* (colour targets are textures here) */
    pxrVramAdd(t->vramKind, (long long)b);
    t->bytes = b;
}
static void makeTex(GLuint id, Tex8503 *t, GLenum internal, int w, int h, int layers, int levels)
{
    t->format = pxrFormatOf(internal);
    t->internal = internal;
    t->w = w, t->h = h, t->layers = layers, t->levels = levels;
    t->foreign = 0; /* (port 9999c: made here now) */
    t->made = 1;
    pxr()->texImage(id, t->format, w, h, layers, levels);
    countTex(t);
}

/* the caller's pixels (format / type as OpenGL takes them, with the unpack settings) -> the texture's GPU layout, rows
 * packed (malloc'd; null pixels: null) */
static uint8_t *convertIn(const Tex8503 *t, int w, int h, GLenum format, GLenum type, const void *pixels)
{
    if (!pixels || w <= 0 || h <= 0)
        return NULL;
    const int outBpp = pxrFormatBytes(t->format);
    uint8_t *out = (uint8_t *)calloc((size_t)w * h, (size_t)outBpp);
    if (!out)
        return NULL;
    int comps = 4;
    switch (format)
    {
    case K_RED: case K_RED_INTEGER: case K_DEPTH_COMPONENT: comps = 1; break;
    case K_RG: comps = 2; break;
    case K_RGB: comps = 3; break;
    default: comps = 4; break;
    }
    int srcBpp;
    switch (type)
    {
    case K_FLOAT: srcBpp = 4 * comps; break;
    case K_HALF_FLOAT: srcBpp = 2 * comps; break;
    case K_UNSIGNED_SHORT_5_6_5: case K_UNSIGNED_SHORT_5_5_5_1: case K_UNSIGNED_SHORT_4_4_4_4: srcBpp = 2; break;
    default: srcBpp = comps; break;
    }
    const int rowLen = G8503.unpackRow > 0 ? G8503.unpackRow : w;
    size_t pitch = (size_t)rowLen * (size_t)srcBpp;
    const size_t a = (size_t)(G8503.unpackAlign > 0 ? G8503.unpackAlign : 1);
    pitch = (pitch + a - 1) / a * a;
    const uint8_t *src = (const uint8_t *)pixels;
    for (int y = 0; y < h; ++y)
    {
        const uint8_t *s = src + (size_t)y * pitch;
        uint8_t *d = out + (size_t)y * w * outBpp;
        if (t->format == PXR_RGBA8 && type != K_UNSIGNED_BYTE && srcBpp == 2)
        {
            for (int x = 0; x < w; ++x)
            {
                const unsigned v = (unsigned)(s[x * 2] | (s[x * 2 + 1] << 8));
                uint8_t *o = d + x * 4;
                if (type == K_UNSIGNED_SHORT_5_6_5)
                    o[0] = (uint8_t)(((v >> 11) & 31) * 255 / 31), o[1] = (uint8_t)(((v >> 5) & 63) * 255 / 63),
                    o[2] = (uint8_t)((v & 31) * 255 / 31), o[3] = 255;
                else if (type == K_UNSIGNED_SHORT_5_5_5_1)
                    o[0] = (uint8_t)(((v >> 11) & 31) * 255 / 31), o[1] = (uint8_t)(((v >> 6) & 31) * 255 / 31),
                    o[2] = (uint8_t)(((v >> 1) & 31) * 255 / 31), o[3] = (v & 1) ? 255 : 0;
                else
                    o[0] = (uint8_t)(((v >> 12) & 15) * 17), o[1] = (uint8_t)(((v >> 8) & 15) * 17),
                    o[2] = (uint8_t)(((v >> 4) & 15) * 17), o[3] = (uint8_t)((v & 15) * 17);
            }
            continue;
        }
        if (t->format == PXR_RGBA8 && type == K_UNSIGNED_BYTE && comps < 4)
        {
            for (int x = 0; x < w; ++x)
            {
                uint8_t *o = d + x * 4;
                o[0] = s[x * comps];
                o[1] = comps > 1 ? s[x * comps + 1] : 0;
                o[2] = comps > 2 ? s[x * comps + 2] : 0;
                o[3] = 255;
            }
            continue;
        }
        if (t->format == PXR_RGBA8 && format == 0x80E1 /* BGRA */ && type == K_UNSIGNED_BYTE)
        {
            for (int x = 0; x < w; ++x)
                d[x * 4] = s[x * 4 + 2], d[x * 4 + 1] = s[x * 4 + 1], d[x * 4 + 2] = s[x * 4], d[x * 4 + 3] = s[x * 4 + 3];
            continue;
        }
        memcpy(d, s, (size_t)w * (size_t)(srcBpp < outBpp ? srcBpp : outBpp));
    }
    return out;
}

/* port 10512 (12-17: the 3DS port under 6 MB of VRAM; one budget per platform, PXR_VRAM_BUDGET_MB / PS2X_VRAM_BUDGET_MB,
 * 0 = none: the PC as before): a picture that would take the count past the budget is kept smaller, halved as often
 * as it takes (down to 32 pixels a side, at most 3 times; as a console drops a texture's top levels). Only pictures
 * given with their pixels and read filtered (8-bit colour formats; never targets, depth, floats or palette indices);
 * the game is told their full size and its later changes to them are halved the same way. PS2X_10512_OFF=1: never */
static int off10512(void)
{
    static int off = -1;
    if (off < 0)
    {
        const char *e = getenv("PS2X_10512_OFF");
        off = e && e[0] && e[0] != '0';
    }
    return off;
}
static size_t texBytes10512(int format, int w, int h, int levels)
{
    size_t b = 0;
    for (int l = 0; l < (levels > 0 ? levels : 1); ++l)
    {
        b += (size_t)w * (size_t)h * (size_t)pxrFormatBytes(format);
        w = w > 1 ? w / 2 : 1, h = h > 1 ? h / 2 : 1;
    }
    return b;
}
static int shrinkFor10512(int format, int w, int h)
{
    const size_t budget = pxrVramBudget();
    if (budget == 0u || off10512() || (format != PXR_RGBA8 && format != PXR_R8 && format != PXR_RG8))
        return 0;
    const size_t used = pxrVramUsed(-1);
    int k = 0;
    while (k < 3 && (w >> k) >= 64 && (h >> k) >= 64 && used + texBytes10512(format, w >> k, h >> k, 1) > budget)
        ++k;
    return k;
}
/* pixels (GPU layout, rows packed) halved k times, a 2 x 2 average each time (8-bit channels); malloc'd */
static uint8_t *halve10512(const uint8_t *in, int w, int h, int bpp, int k, int *ow, int *oh)
{
    uint8_t *cur = (uint8_t *)malloc((size_t)w * h * bpp);
    if (!cur)
        return NULL;
    memcpy(cur, in, (size_t)w * h * bpp);
    for (int i = 0; i < k; ++i)
    {
        const int nw = w > 1 ? w / 2 : 1, nh = h > 1 ? h / 2 : 1;
        uint8_t *n = (uint8_t *)malloc((size_t)nw * nh * bpp);
        if (!n)
            break;
        for (int y = 0; y < nh; ++y)
            for (int x = 0; x < nw; ++x)
                for (int c = 0; c < bpp; ++c)
                {
                    const int x0 = x * 2 < w ? x * 2 : w - 1, x1 = x * 2 + 1 < w ? x * 2 + 1 : w - 1;
                    const int y0 = y * 2 < h ? y * 2 : h - 1, y1 = y * 2 + 1 < h ? y * 2 + 1 : h - 1;
                    const int sum = cur[((size_t)y0 * w + x0) * bpp + c] + cur[((size_t)y0 * w + x1) * bpp + c] +
                                    cur[((size_t)y1 * w + x0) * bpp + c] + cur[((size_t)y1 * w + x1) * bpp + c];
                    n[((size_t)y * nw + x) * bpp + c] = (uint8_t)((sum + 2) / 4);
                }
        free(cur);
        cur = n, w = nw, h = nh;
    }
    *ow = w, *oh = h;
    return cur;
}
static unsigned g_shrunk10512;
/* an upload to a kept-smaller texture: its region and pixels halved alike (level: the game's) */
static void upload10512(GLuint id, const Tex8503 *t, int level, int x, int y, int w, int h, const uint8_t *g)
{
    int k = t->shrink, lv = level - k;
    if (lv < 0) /* (a level above the kept ones: only the top one is kept, from level 0's pixels) */
    {
        if (level != 0)
            return;
        lv = 0;
    }
    else
        k = 0; /* (a level kept as it is, one place up) */
    if (k == 0 && lv == level)
    {
        pxr()->texUpload(id, level, 0, x, y, w, h, g);
        return;
    }
    if (k == 0)
    {
        pxr()->texUpload(id, lv, 0, x, y, w, h, g);
        return;
    }
    int nw = 0, nh = 0;
    uint8_t *small = halve10512(g, w, h, pxrFormatBytes(t->format), k, &nw, &nh);
    if (small)
        pxr()->texUpload(id, 0, 0, x >> k, y >> k, nw, nh, small);
    free(small);
}

GLFN8503(void, x_glGenTextures, (GLsizei n, GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
    {
        ids[i] = pxr() ? pxr()->texCreate() : 0;
        Tex8503 *t = g_texAt(ids[i], 1);
        if (!t)
            continue;
        memset(t, 0, sizeof *t);
        t->live = 1;
        t->minF = K_NEAREST_MIPMAP_LINEAR, t->magF = K_LINEAR, t->wrapS = t->wrapT = K_REPEAT, t->maxLevel = 1000;
        t->aniso = 1.0f;
    }
}
GLFN8503(void, x_glDeleteTextures, (GLsizei n, const GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
    {
        Tex8503 *t = texInfo(ids[i]);
        if (!t)
            continue;
        if (pxr())
            pxr()->texDelete(ids[i]);
        pxrVramAdd(t->vramKind, -(long long)t->bytes);
        memset(t, 0, sizeof *t);
        for (int u = 0; u < PXR_UNITS; ++u)
        {
            if (G8503.unit2d[u] == ids[i])
                G8503.unit2d[u] = 0;
            if (G8503.unitArr[u] == ids[i])
                G8503.unitArr[u] = 0;
        }
    }
}
GLFN8503(void, x_glActiveTexture, (GLenum u))
{
    ready8503();
    int i = (int)(u - K_TEXTURE0);
    G8503.activeUnit = i < 0 ? 0 : i >= PXR_UNITS ? PXR_UNITS - 1 : i;
}
GLFN8503(void, x_glBindTexture, (GLenum target, GLuint id))
{
    ready8503();
    if (id && !texInfo(id))
        note8503("a texture bound that glGenTextures didn't make (left unbound)"), id = 0;
    if (target == K_TEXTURE_2D_ARRAY)
        G8503.unitArr[G8503.activeUnit] = id;
    else
        G8503.unit2d[G8503.activeUnit] = id;
}
GLFN8503(void, x_glTexImage2D, (GLenum target, GLint level, GLint internalFormat, GLsizei w, GLsizei h, GLint border, GLenum format,
                                GLenum type, const void *px))
{
    ready8503();
    (void)border;
    const GLuint id = boundId(target);
    Tex8503 *t = texInfo(id);
    if (!t || !pxr() || level < 0)
        return;
    if (level == 0)
    {
        /* (made again only when the size or format changes; a texture whose other levels were given keeps room for them) */
        const int k = px ? shrinkFor10512(pxrFormatOf((GLenum)internalFormat), w, h) : 0; /* (port 10512) */
        if (!t->made || (t->w << t->shrink) != w || (t->h << t->shrink) != h || t->internal != (GLenum)internalFormat || t->layers ||
            t->shrink != k)
        {
            makeTex(id, t, (GLenum)internalFormat, w >> k, h >> k, 0, 1);
            t->shrink = (uint8_t)k;
            t->defined = 0;
            if (k && ++g_shrunk10512 <= 16u)
                fprintf(stderr, "[gfx] port 10512: texture %u (%dx%d) kept at %dx%d: VRAM %.1f of the %.1f MB budget%s\n", id, w, h, w >> k,
                        h >> k, pxrVramUsed(-1) / 1048576.0, pxrVramBudget() / 1048576.0, g_shrunk10512 == 16u ? " (no more of these lines)" : "");
        }
    }
    else if (!t->made)
        return;
    else if (level - t->shrink >= t->levels) /* a level the texture hasn't room for: room for the whole chain (levels given kept) */
    {
        const int full = levelsFor(t->w, t->h);
        if (level - t->shrink >= full)
            return;
        t->levels = full;
        pxr()->texImage(id, t->format, t->w, t->h, 0, full);
        countTex(t);
    }
    if (t->format != PXR_DEPTH && t->format != PXR_DEPTH24 && px && w > 0 && h > 0)
    {
        uint8_t *g = convertIn(t, w, h, format, type, px);
        if (g && t->shrink)
            upload10512(id, t, level, 0, 0, w, h, g); /* (port 10512) */
        else if (g)
            pxr()->texUpload(id, level, 0, 0, 0, w, h, g);
        free(g);
    }
    if (level + 1 > t->defined)
        t->defined = level + 1;
}
/* port 9951's texture arrays: an empty 2D array (level 0), filled by glCopyImageSubData; pixels given: per layer */
GLFN8503(void, x_glTexImage3D, (GLenum target, GLint level, GLint internalFormat, GLsizei w, GLsizei h, GLsizei d, GLint border,
                                GLenum format, GLenum type, const void *px))
{
    ready8503();
    (void)border;
    const GLuint id = boundId(target);
    Tex8503 *t = texInfo(id);
    if (!t || !pxr() || target != K_TEXTURE_2D_ARRAY || level != 0 || d <= 0)
    {
        note8503("glTexImage3D other than a 2D texture array's level 0");
        return;
    }
    makeTex(id, t, (GLenum)internalFormat, w, h, d, 1);
    t->defined = 1;
    if (px)
    {
        Tex8503 tmp = *t;
        const int rowLen = G8503.unpackRow > 0 ? G8503.unpackRow : w;
        for (GLsizei k = 0; k < d; ++k)
        {
            /* (one layer after the other, each as OpenGL packs them) */
            int comps = format == K_RED ? 1 : format == K_RG ? 2 : format == K_RGB ? 3 : 4;
            int bpp = type == K_FLOAT ? 4 * comps : type == K_HALF_FLOAT ? 2 * comps : (type == K_UNSIGNED_BYTE ? comps : 2);
            size_t pitch = (size_t)rowLen * (size_t)bpp, a = (size_t)(G8503.unpackAlign > 0 ? G8503.unpackAlign : 1);
            pitch = (pitch + a - 1) / a * a;
            uint8_t *g = convertIn(&tmp, w, h, format, type, (const uint8_t *)px + (size_t)k * pitch * (size_t)h);
            if (g)
                pxr()->texUpload(id, 0, k, 0, 0, w, h, g);
            free(g);
        }
    }
}
GLFN8503(void, x_glTexSubImage2D, (GLenum target, GLint level, GLint x, GLint y, GLsizei w, GLsizei h, GLenum format, GLenum type,
                                   const void *px))
{
    ready8503();
    const GLuint id = boundId(target);
    Tex8503 *t = texInfo(id);
    if (!t || !t->made || !px || !pxr())
        return;
    uint8_t *g = convertIn(t, w, h, format, type, px);
    if (g && t->shrink)
        upload10512(id, t, level, x, y, w, h, g); /* (port 10512) */
    else if (g)
        pxr()->texUpload(id, level, 0, x, y, w, h, g);
    free(g);
}
GLFN8503(void, x_glCompressedTexImage2D, (GLenum a, GLint b, GLenum c, GLsizei d, GLsizei e, GLint f, GLsizei g, const void *h))
{
    (void)a, (void)b, (void)c, (void)d, (void)e, (void)f, (void)g, (void)h;
    note8503("compressed textures (not made)");
}
GLFN8503(void, x_glCopyImageSubData, (GLuint srcName, GLenum st, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName,
                                      GLenum dt, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei w, GLsizei h, GLsizei d))
{
    ready8503();
    (void)st, (void)dt;
    Tex8503 *s = texInfo(srcName), *t = texInfo(dstName);
    if (!s || !t || !s->made || !t->made || w <= 0 || h <= 0 || d <= 0 || !pxr())
        return;
    if (s->format != t->format)
    {
        note8503("glCopyImageSubData between formats (not copied)");
        return;
    }
    if (s->shrink != t->shrink) /* (port 10512) */
    {
        note8503("a copy from a texture kept smaller for the VRAM budget (not copied)");
        return;
    }
    pxr()->texCopy(srcName, srcLevel, srcX, srcY, srcZ, dstName, dstLevel, dstX, dstY, dstZ, w, h, d);
}
GLFN8503(void, x_glTexParameteri, (GLenum target, GLenum p, GLint v))
{
    ready8503();
    const GLuint id = boundId(target);
    Tex8503 *t = texInfo(id);
    if (!t)
        return;
    switch (p)
    {
    case K_TEXTURE_MIN_FILTER: t->minF = v; break;
    case K_TEXTURE_MAG_FILTER: t->magF = v; break;
    case K_TEXTURE_WRAP_S: t->wrapS = v; break;
    case K_TEXTURE_WRAP_T: t->wrapT = v; break;
    case K_TEXTURE_MAX_LEVEL: t->maxLevel = v; break;
    case K_TEXTURE_MAX_ANISOTROPY: t->aniso = (float)v; break;
    default: return;
    }
    sendParams(id, t);
}
GLFN8503(void, x_glTexParameterf, (GLenum target, GLenum p, GLfloat v))
{
    ready8503();
    Tex8503 *t = texInfo(boundId(target));
    if (t && p == K_TEXTURE_MAX_ANISOTROPY)
    {
        t->aniso = v;
        sendParams(boundId(target), t);
    }
    else if (t && p == K_TEXTURE_LOD_BIAS)
    {
        t->lodBias = v;
        sendParams(boundId(target), t);
    }
    else
        x_glTexParameteri(target, p, (GLint)v);
}
GLFN8503(void, x_glTexParameteriv, (GLenum target, GLenum p, const GLint *v))
{
    ready8503();
    const GLuint id = boundId(target);
    if (!texInfo(id) || !pxr())
        return;
    if (p == K_TEXTURE_SWIZZLE_RGBA)
        pxr()->texSwizzle(id, v);
    else if (p >= K_TEXTURE_SWIZZLE_R && p <= K_TEXTURE_SWIZZLE_A)
        note8503("one swizzle channel at a time (not done)");
    else
        x_glTexParameteri(target, p, v[0]);
}
GLFN8503(void, x_glGenerateMipmap, (GLenum target))
{
    ready8503();
    const GLuint id = boundId(target);
    Tex8503 *t = texInfo(id);
    if (!t || !t->made || !pxr() || t->format == PXR_R8_WHOLE || t->format >= PXR_DEPTH)
        return;
    const int full = levelsFor(t->w, t->h);
    if (t->levels < full)
    {
        t->levels = full;
        pxr()->texImage(id, t->format, t->w, t->h, t->layers, full);
        countTex(t);
    }
    pxr()->texMipmaps(id);
    t->defined = full;
}

/* ---------------------------------------------------------------- buffers */
static GLuint *bufferTarget(GLenum target)
{
    switch (target)
    {
    case K_ARRAY_BUFFER: return &G8503.arrayBuffer;
    case K_ELEMENT_ARRAY_BUFFER: return &curVao()->element;
    case K_UNIFORM_BUFFER: return &G8503.uniformBuffer;
    default: return NULL;
    }
}
GLFN8503(void, x_glGenBuffers, (GLsizei n, GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
        ids[i] = pxr() ? pxr()->bufCreate() : 0;
}
GLFN8503(void, x_glDeleteBuffers, (GLsizei n, const GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
    {
        if (!ids[i])
            continue;
        if (pxr())
            pxr()->bufDelete(ids[i]);
        BufSz8503 *z = g_bufSzAt(ids[i], 0);
        if (z)
            pxrVramAdd(PXR_VRAM_BUFFERS, -(long long)z->bytes), z->bytes = 0;
        if (G8503.arrayBuffer == ids[i])
            G8503.arrayBuffer = 0;
        if (G8503.uniformBuffer == ids[i])
            G8503.uniformBuffer = 0;
        for (int k = 0; k < PXR_UBOS; ++k)
            if (G8503.ubo[k].buf == ids[i])
                G8503.ubo[k].buf = 0;
        if (curVao()->element == ids[i])
            curVao()->element = 0;
    }
}
GLFN8503(void, x_glBindBuffer, (GLenum target, GLuint id))
{
    ready8503();
    GLuint *t = bufferTarget(target);
    if (t)
        *t = id;
}
GLFN8503(void, x_glBufferData, (GLenum target, GLsizeiptr size, const void *data, GLenum usage))
{
    ready8503();
    (void)usage;
    GLuint *t = bufferTarget(target);
    if (t && *t && pxr() && size >= 0)
    {
        pxr()->bufData(*t, (size_t)size, data);
        BufSz8503 *z = g_bufSzAt(*t, 1);
        if (z)
            pxrVramAdd(PXR_VRAM_BUFFERS, (long long)size - (long long)z->bytes), z->bytes = (size_t)size;
    }
}
GLFN8503(void, x_glBufferSubData, (GLenum target, GLintptr off, GLsizeiptr size, const void *data))
{
    ready8503();
    GLuint *t = bufferTarget(target);
    if (t && *t && pxr() && off >= 0 && size > 0 && data)
        pxr()->bufSubData(*t, (size_t)off, (size_t)size, data);
}
GLFN8503(void, x_glBindBufferRange, (GLenum target, GLuint index, GLuint id, GLintptr off, GLsizeiptr size))
{
    ready8503();
    if (target == K_UNIFORM_BUFFER && index < PXR_UBOS)
    {
        G8503.ubo[index].buf = id;
        G8503.ubo[index].offset = (size_t)off;
        G8503.ubo[index].size = (size_t)size;
    }
    x_glBindBuffer(target, id);
}
GLFN8503(void, x_glBindBufferBase, (GLenum target, GLuint index, GLuint id)) { x_glBindBufferRange(target, index, id, 0, 0); }

/* ---------------------------------------------------------------- vertex arrays */
GLFN8503(void, x_glGenVertexArrays, (GLsizei n, GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
    {
        GLuint id = G8503.nextVao++;
        Vao8503 *v = g_vaoAt(id, 1);
        if (v)
        {
            memset(v, 0, sizeof *v);
            v->live = 1;
        }
        ids[i] = v ? id : 0;
    }
}
GLFN8503(void, x_glDeleteVertexArrays, (GLsizei n, const GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
    {
        Vao8503 *v = g_vaoAt(ids[i], 0);
        if (v && v->live)
        {
            memset(v, 0, sizeof *v);
            if (G8503.vao == ids[i])
                G8503.vao = 0;
        }
    }
}
GLFN8503(void, x_glBindVertexArray, (GLuint id))
{
    ready8503();
    G8503.vao = id;
}
GLFN8503(void, x_glEnableVertexAttribArray, (GLuint i))
{
    ready8503();
    if (i < PXR_ATTRIBS)
        curVao()->a[i].enabled = 1;
}
GLFN8503(void, x_glDisableVertexAttribArray, (GLuint i))
{
    ready8503();
    if (i < PXR_ATTRIBS)
        curVao()->a[i].enabled = 0;
}
GLFN8503(void, x_glVertexAttribPointer, (GLuint i, GLint size, GLenum type, GLboolean norm, GLsizei stride, const void *ptr))
{
    ready8503();
    if (i >= PXR_ATTRIBS)
        return;
    Attr8503 *a = &curVao()->a[i];
    a->buffer = G8503.arrayBuffer;
    a->size = (uint8_t)(size < 1 ? 1 : size > 4 ? 4 : size);
    a->type = type;
    a->norm = norm ? 1 : 0;
    a->stride = stride;
    a->offset = (uintptr_t)ptr;
}
static void generic(GLuint i, float x, float y, float z, float w)
{
    ready8503();
    if (i < PXR_ATTRIBS)
        G8503.generic[i][0] = x, G8503.generic[i][1] = y, G8503.generic[i][2] = z, G8503.generic[i][3] = w;
}
GLFN8503(void, x_glVertexAttrib2fv, (GLuint i, const GLfloat *v)) { generic(i, v[0], v[1], 0.0f, 1.0f); }
GLFN8503(void, x_glVertexAttrib3fv, (GLuint i, const GLfloat *v)) { generic(i, v[0], v[1], v[2], 1.0f); }
GLFN8503(void, x_glVertexAttrib4fv, (GLuint i, const GLfloat *v)) { generic(i, v[0], v[1], v[2], v[3]); }
GLFN8503(void, x_glVertexAttrib4f, (GLuint i, GLfloat x, GLfloat y, GLfloat z, GLfloat w)) { generic(i, x, y, z, w); }

/* ---------------------------------------------------------------- draws */
static void drawNow(GLenum mode, uint32_t first, uint32_t count, int indexed, GLenum indexType, size_t indexOffset)
{
    ready8503();
    const PxrBackend *b = pxr();
    if (!b || !G8503.program || count == 0)
        return;
    Prog8503 *p = g_progAt(G8503.program, 0);
    if (!p || !p->live || !p->linked)
        return;
    const Vao8503 *v = curVao();
    PxrAttrib at[PXR_ATTRIBS];
    for (int i = 0; i < PXR_ATTRIBS; ++i)
    {
        const Attr8503 *a = &v->a[i];
        PxrAttrib *o = &at[i];
        memset(o, 0, sizeof *o);
        if (a->enabled && a->buffer)
        {
            o->buf = a->buffer;
            o->offset = (uint32_t)a->offset;
            o->stride = (uint32_t)a->stride;
            o->type = (uint16_t)a->type;
            o->size = a->size;
            o->norm = a->norm;
        }
        else
            memcpy(o->value, G8503.generic[i], sizeof o->value);
    }
    PxrDraw d;
    memset(&d, 0, sizeof d);
    d.prog = G8503.program;
    d.mode = mode;
    d.first = first;
    d.count = count;
    if (indexed)
    {
        d.index = v->element;
        d.indexType = indexType;
        d.indexOffset = indexOffset;
        if (!d.index)
            return;
    }
    d.attribs = at;
    d.units = G8503.unit2d;
    d.arrays = G8503.unitArr;
    d.ubos = G8503.ubo;
    b->draw(G8503.drawFbo, &G8503.st, &d);
}
GLFN8503(void, x_glDrawArrays, (GLenum mode, GLint first, GLsizei count))
{
    if (first >= 0 && count > 0)
        drawNow(mode, (uint32_t)first, (uint32_t)count, 0, 0, 0);
}
GLFN8503(void, x_glDrawElements, (GLenum mode, GLsizei count, GLenum type, const void *off))
{
    if (count > 0)
        drawNow(mode, 0, (uint32_t)count, 1, type, (size_t)(uintptr_t)off);
}

/* ---------------------------------------------------------------- shaders and programs */
GLFN8503(GLuint, x_glCreateShader, (GLenum type))
{
    ready8503();
    const GLuint id = G8503.nextShader++;
    Shader8503 *s = g_shAt(id, 1);
    if (!s)
        return 0;
    free(s->src);
    memset(s, 0, sizeof *s);
    s->live = 1;
    s->type = type;
    return id;
}
GLFN8503(void, x_glShaderSource, (GLuint id, GLsizei n, const GLchar *const *str, const GLint *len))
{
    ready8503();
    Shader8503 *s = g_shAt(id, 0);
    if (!s || !s->live)
        return;
    size_t total = 0;
    for (GLsizei i = 0; i < n; ++i)
        total += (len && len[i] >= 0) ? (size_t)len[i] : strlen(str[i]);
    char *t = (char *)malloc(total + 1);
    if (!t)
        return;
    size_t at = 0;
    for (GLsizei i = 0; i < n; ++i)
    {
        const size_t k = (len && len[i] >= 0) ? (size_t)len[i] : strlen(str[i]);
        memcpy(t + at, str[i], k);
        at += k;
    }
    t[at] = 0;
    free(s->src);
    s->src = t;
}
GLFN8503(void, x_glCompileShader, (GLuint id)) { (void)id; } /* (built with its partner when the program is linked) */
GLFN8503(void, x_glGetShaderiv, (GLuint id, GLenum n, GLint *v))
{
    Shader8503 *s = g_shAt(id, 0);
    *v = 0;
    if (n == K_COMPILE_STATUS)
        *v = 1;
    else if (n == K_SHADER_TYPE && s)
        *v = (GLint)s->type;
    else if (n == K_SHADER_SOURCE_LENGTH && s && s->src)
        *v = (GLint)strlen(s->src) + 1;
}
GLFN8503(void, x_glGetShaderInfoLog, (GLuint id, GLsizei max, GLsizei *len, GLchar *log))
{
    (void)id;
    if (max > 0 && log)
        log[0] = 0;
    if (len)
        *len = 0;
}
GLFN8503(void, x_glDeleteShader, (GLuint id))
{
    Shader8503 *s = g_shAt(id, 0);
    if (s && s->live)
    {
        free(s->src);
        memset(s, 0, sizeof *s);
    }
}
GLFN8503(GLuint, x_glCreateProgram, (void))
{
    ready8503();
    const GLuint id = pxr() ? pxr()->progCreate() : 0;
    Prog8503 *p = g_progAt(id, 1);
    if (!p)
        return 0;
    memset(p, 0, sizeof *p);
    p->live = 1;
    return id;
}
GLFN8503(void, x_glAttachShader, (GLuint pid, GLuint sid))
{
    Prog8503 *p = g_progAt(pid, 0);
    if (p && p->live && p->nAttached < 4)
        p->attached[p->nAttached++] = sid;
}
GLFN8503(void, x_glDetachShader, (GLuint pid, GLuint sid))
{
    Prog8503 *p = g_progAt(pid, 0);
    if (!p || !p->live)
        return;
    for (int i = 0; i < p->nAttached; ++i)
        if (p->attached[i] == sid)
        {
            p->attached[i] = p->attached[--p->nAttached];
            break;
        }
}
GLFN8503(void, x_glBindAttribLocation, (GLuint pid, GLuint index, const GLchar *name))
{
    Prog8503 *p = g_progAt(pid, 0);
    if (!p || !p->live || !name)
        return;
    for (int i = 0; i < p->nAttribs; ++i)
        if (strcmp(p->attribNames[i], name) == 0)
        {
            p->attribLocs[i] = (int)index;
            return;
        }
    char **n = (char **)realloc(p->attribNames, (size_t)(p->nAttribs + 1) * sizeof *n);
    if (!n)
        return;
    p->attribNames = n;
    int *l = (int *)realloc(p->attribLocs, (size_t)(p->nAttribs + 1) * sizeof *l);
    if (!l)
        return;
    p->attribLocs = l;
    const size_t k = strlen(name);
    char *c = (char *)malloc(k + 1);
    if (!c)
        return;
    memcpy(c, name, k + 1);
    p->attribNames[p->nAttribs] = c;
    p->attribLocs[p->nAttribs] = (int)index;
    ++p->nAttribs;
}
GLFN8503(void, x_glLinkProgram, (GLuint pid))
{
    ready8503();
    Prog8503 *p = g_progAt(pid, 0);
    if (!p || !p->live || !pxr())
        return;
    const char *vs = NULL, *fs = NULL;
    for (int i = 0; i < p->nAttached; ++i)
    {
        Shader8503 *s = g_shAt(p->attached[i], 0);
        if (!s || !s->live || !s->src)
            continue;
        if (s->type == K_VERTEX_SHADER)
            vs = s->src;
        else if (s->type == K_FRAGMENT_SHADER)
            fs = s->src;
    }
    p->linked = vs && fs &&
                pxr()->progLink(pid, vs, fs, (const char *const *)p->attribNames, p->attribLocs, p->nAttribs) != 0;
    if (!p->linked)
    {
        const char *log = pxr()->progLog(pid);
        fprintf(stderr, "[gfx] port 8503: shader program %u didn't build: %s\n", pid, log ? log : "(no vertex + fragment shader)");
    }
}
/* port 9999e (8503 fix, 12-18: still black on native VULKAN after 9999c): the drawing layer's own programs (its
 * default 2D shader, the screen paste and brightness shaders) live on the same backend, with the same numbers, but
 * were unknown to this front end. librw copies such a program's values into its own copy of it (glGetProgramiv
 * ACTIVE_UNIFORMS, glGetUniformLocation, glGetUniformfv on the drawing layer's program): it got 0 uniforms, so its
 * copy kept mvp and colDiffuse at 0 and every paste came out black (on OpenGL the one context answers). Now a
 * program this front end didn't make is asked of the backend, as 9999c does for textures. PS2X_9999E_OFF=1: as before */
static int foreignProg(GLuint pid)
{
    static int off = -1;
    if (off < 0)
    {
        const char *e = getenv("PS2X_9999E_OFF");
        off = e && e[0] && e[0] != '0';
    }
    char n[8];
    int sz = 0;
    uint32_t ty = 0;
    if (off || !pid || !pxr())
        return 0;
    Prog8503 *p = g_progAt(pid, 0);
    if (p && p->live)
        return 0;
    return pxr()->progAttribInfo(pid, 0, n, (int)sizeof n, &sz, &ty) || pxr()->progUniformInfo(pid, 0, n, (int)sizeof n, &sz, &ty);
}
static int countInfo(GLuint pid, int uniforms, int *maxName)
{
    char name[256];
    int n = 0, size = 0;
    uint32_t type = 0;
    *maxName = 0;
    if (!pxr())
        return 0;
    while ((uniforms ? pxr()->progUniformInfo : pxr()->progAttribInfo)(pid, n, name, (int)sizeof name, &size, &type))
    {
        const int k = (int)strlen(name) + 1;
        if (k > *maxName)
            *maxName = k;
        ++n;
    }
    return n;
}
GLFN8503(void, x_glGetProgramiv, (GLuint pid, GLenum n, GLint *v))
{
    ready8503();
    Prog8503 *p = g_progAt(pid, 0);
    *v = 0;
    const int foreign = foreignProg(pid); /* port 9999e: the drawing layer's own (linked) */
    if ((!p || !p->live) && !foreign)
        return;
    const int linked = foreign ? 1 : p->linked;
    int maxName = 0;
    switch (n)
    {
    case K_LINK_STATUS: *v = linked; break;
    case K_INFO_LOG_LENGTH:
    {
        const char *log = pxr() ? pxr()->progLog(pid) : NULL;
        *v = (GLint)(log ? strlen(log) : 0) + 1;
        break;
    }
    case K_ATTACHED_SHADERS: *v = foreign ? 2 : p->nAttached; break;
    case K_ACTIVE_UNIFORMS: *v = linked ? countInfo(pid, 1, &maxName) : 0; break;
    case K_ACTIVE_ATTRIBUTES: *v = linked ? countInfo(pid, 0, &maxName) : 0; break;
    case K_ACTIVE_UNIFORM_MAX_LENGTH: countInfo(pid, 1, &maxName), *v = maxName; break;
    case K_ACTIVE_ATTRIBUTE_MAX_LENGTH: countInfo(pid, 0, &maxName), *v = maxName; break;
    case K_PROGRAM_BINARY_LENGTH: *v = !foreign && linked && pxr() && pxr()->progBinary ? pxr()->progBinary(pid, NULL, 0, NULL) : 0; break;
    default: break;
    }
}
static void putText(const char *s, GLsizei max, GLsizei *len, GLchar *out)
{
    const size_t k = s ? strlen(s) : 0;
    GLsizei n = max > 0 ? (GLsizei)(k < (size_t)(max - 1) ? k : (size_t)(max - 1)) : 0;
    if (out && max > 0)
    {
        if (n)
            memcpy(out, s, (size_t)n);
        out[n] = 0;
    }
    if (len)
        *len = n;
}
GLFN8503(void, x_glGetProgramInfoLog, (GLuint pid, GLsizei max, GLsizei *len, GLchar *log))
{
    putText(pxr() ? pxr()->progLog(pid) : "", max, len, log);
}
GLFN8503(void, x_glDeleteProgram, (GLuint pid))
{
    ready8503();
    Prog8503 *p = g_progAt(pid, 0);
    if (!p || !p->live)
        return;
    if (pxr())
        pxr()->progDelete(pid);
    for (int k = 0; k < p->nAttribs; ++k)
        free(p->attribNames[k]);
    free(p->attribNames);
    free(p->attribLocs);
    memset(p, 0, sizeof *p);
    if (G8503.program == pid)
        G8503.program = 0;
}
GLFN8503(void, x_glUseProgram, (GLuint pid))
{
    ready8503();
    G8503.program = pid;
}
GLFN8503(GLint, x_glGetUniformLocation, (GLuint pid, const GLchar *name))
{
    Prog8503 *p = g_progAt(pid, 0);
    if (name && foreignProg(pid)) /* port 9999e */
        return pxr()->uniformLocation(pid, name);
    if (!p || !p->live || !p->linked || !name || !pxr())
        return -1;
    return pxr()->uniformLocation(pid, name);
}
GLFN8503(GLint, x_glGetAttribLocation, (GLuint pid, const GLchar *name))
{
    Prog8503 *p = g_progAt(pid, 0);
    if (name && foreignProg(pid)) /* port 9999e */
        return pxr()->attribLocation(pid, name);
    if (!p || !p->live || !p->linked || !name || !pxr())
        return -1;
    return pxr()->attribLocation(pid, name);
}
static void uni(GLint loc, int kind, int comps, int cols, GLsizei count, const void *v)
{
    ready8503();
    if (loc < 0 || count <= 0 || !G8503.program || !pxr())
        return;
    pxr()->uniform(G8503.program, loc, kind, comps, cols, count, v);
}
GLFN8503(void, x_glUniform1i, (GLint l, GLint v)) { uni(l, PXR_INT, 1, 1, 1, &v); }
GLFN8503(void, x_glUniform1f, (GLint l, GLfloat v)) { uni(l, PXR_FLOAT, 1, 1, 1, &v); }
GLFN8503(void, x_glUniform2f, (GLint l, GLfloat x, GLfloat y))
{
    const GLfloat v[2] = {x, y};
    uni(l, PXR_FLOAT, 2, 1, 1, v);
}
GLFN8503(void, x_glUniform4f, (GLint l, GLfloat x, GLfloat y, GLfloat z, GLfloat w))
{
    const GLfloat v[4] = {x, y, z, w};
    uni(l, PXR_FLOAT, 4, 1, 1, v);
}
GLFN8503(void, x_glUniform4i, (GLint l, GLint x, GLint y, GLint z, GLint w))
{
    const GLint v[4] = {x, y, z, w};
    uni(l, PXR_INT, 4, 1, 1, v);
}
GLFN8503(void, x_glUniform1fv, (GLint l, GLsizei n, const GLfloat *v)) { uni(l, PXR_FLOAT, 1, 1, n, v); }
GLFN8503(void, x_glUniform2fv, (GLint l, GLsizei n, const GLfloat *v)) { uni(l, PXR_FLOAT, 2, 1, n, v); }
GLFN8503(void, x_glUniform3fv, (GLint l, GLsizei n, const GLfloat *v)) { uni(l, PXR_FLOAT, 3, 1, n, v); }
GLFN8503(void, x_glUniform4fv, (GLint l, GLsizei n, const GLfloat *v)) { uni(l, PXR_FLOAT, 4, 1, n, v); }
GLFN8503(void, x_glUniform1iv, (GLint l, GLsizei n, const GLint *v)) { uni(l, PXR_INT, 1, 1, n, v); }
GLFN8503(void, x_glUniform2iv, (GLint l, GLsizei n, const GLint *v)) { uni(l, PXR_INT, 2, 1, n, v); }
GLFN8503(void, x_glUniform3iv, (GLint l, GLsizei n, const GLint *v)) { uni(l, PXR_INT, 3, 1, n, v); }
GLFN8503(void, x_glUniform4iv, (GLint l, GLsizei n, const GLint *v)) { uni(l, PXR_INT, 4, 1, n, v); }
GLFN8503(void, x_glUniform1uiv, (GLint l, GLsizei n, const GLuint *v)) { uni(l, PXR_UINT, 1, 1, n, v); }
GLFN8503(void, x_glUniform2uiv, (GLint l, GLsizei n, const GLuint *v)) { uni(l, PXR_UINT, 2, 1, n, v); }
GLFN8503(void, x_glUniform3uiv, (GLint l, GLsizei n, const GLuint *v)) { uni(l, PXR_UINT, 3, 1, n, v); }
GLFN8503(void, x_glUniform4uiv, (GLint l, GLsizei n, const GLuint *v)) { uni(l, PXR_UINT, 4, 1, n, v); }
static void uniMatrix(GLint l, int dim, GLsizei n, GLboolean transpose, const GLfloat *v)
{
    if (!transpose || n <= 0)
    {
        uni(l, PXR_FLOAT, dim, dim, n, v);
        return;
    }
    const size_t each = (size_t)dim * (size_t)dim;
    GLfloat *t = (GLfloat *)malloc((size_t)n * each * sizeof(GLfloat));
    if (!t)
        return;
    for (GLsizei k = 0; k < n; ++k)
        for (int r = 0; r < dim; ++r)
            for (int c = 0; c < dim; ++c)
                t[(size_t)k * each + (size_t)(c * dim + r)] = v[(size_t)k * each + (size_t)(r * dim + c)];
    uni(l, PXR_FLOAT, dim, dim, n, t);
    free(t);
}
GLFN8503(void, x_glUniformMatrix4fv, (GLint l, GLsizei n, GLboolean t, const GLfloat *v)) { uniMatrix(l, 4, n, t, v); }
GLFN8503(void, x_glUniformMatrix3fv, (GLint l, GLsizei n, GLboolean t, const GLfloat *v)) { uniMatrix(l, 3, n, t, v); }
GLFN8503(void, x_glGetActiveUniform, (GLuint pid, GLuint index, GLsizei max, GLsizei *len, GLint *size, GLenum *type, GLchar *name))
{
    char buf[256];
    int sz = 0;
    uint32_t ty = 0;
    if (!pxr() || !pxr()->progUniformInfo(pid, (int)index, buf, (int)sizeof buf, &sz, &ty))
        return;
    if (size)
        *size = sz;
    if (type)
        *type = ty;
    putText(buf, max, len, name);
}
GLFN8503(void, x_glGetActiveAttrib, (GLuint pid, GLuint index, GLsizei max, GLsizei *len, GLint *size, GLenum *type, GLchar *name))
{
    char buf[256];
    int sz = 0;
    uint32_t ty = 0;
    if (!pxr() || !pxr()->progAttribInfo(pid, (int)index, buf, (int)sizeof buf, &sz, &ty))
        return;
    if (size)
        *size = sz;
    if (type)
        *type = ty;
    putText(buf, max, len, name);
}
GLFN8503(void, x_glGetUniformfv, (GLuint pid, GLint l, GLfloat *v))
{
    if (pxr() && l >= 0)
        pxr()->getUniform(pid, l, v);
}
GLFN8503(void, x_glGetUniformiv, (GLuint pid, GLint l, GLint *v))
{
    if (pxr() && l >= 0)
        pxr()->getUniform(pid, l, v);
}
GLFN8503(void, x_glGetBooleanv, (GLenum n, GLboolean *v))
{
    GLint iv[4] = {0, 0, 0, 0};
    x_glGetIntegerv(n, iv);
    const int k = n == K_COLOR_WRITEMASK ? 4 : 1;
    for (int i = 0; i < k; ++i)
        v[i] = iv[i] ? 1 : 0;
}
GLFN8503(void, x_glGetFloatv, (GLenum n, GLfloat *v))
{
    ready8503();
    switch (n)
    {
    case K_MAX_TEXTURE_MAX_ANISOTROPY: *v = pxr() && pxr()->maxAnisotropy > 0.0f ? pxr()->maxAnisotropy : 1.0f; break;
    case K_COLOR_CLEAR_VALUE: memcpy(v, G8503.clearC, sizeof G8503.clearC); break;
    case K_DEPTH_CLEAR_VALUE: *v = (GLfloat)G8503.clearD; break;
    case K_POLYGON_OFFSET_FACTOR: *v = G8503.st.polyFactor; break;
    case K_POLYGON_OFFSET_UNITS: *v = G8503.st.polyUnits; break;
    case K_VIEWPORT:
    case K_SCISSOR_BOX:
    {
        GLint iv[4];
        x_glGetIntegerv(n, iv);
        for (int i = 0; i < 4; ++i)
            v[i] = (GLfloat)iv[i];
        break;
    }
    default:
    {
        GLint iv[4] = {0, 0, 0, 0};
        x_glGetIntegerv(n, iv);
        *v = (GLfloat)iv[0];
        break;
    }
    }
}
/* program binaries: the backend's when it has them (port 10510: OpenGL, for 4438's disk cache); else none (each program
 * is built from its text) and one "loaded" from a binary isn't linked */
GLFN8503(void, x_glProgramParameteri, (GLuint a, GLenum b, GLint c)) { (void)a, (void)b, (void)c; } /* (the backend asks
                                                                                                      for it itself) */
GLFN8503(void, x_glGetProgramBinary, (GLuint pid, GLsizei max, GLsizei *len, GLenum *format, void *out))
{
    uint32_t f = 0;
    const int n = pxr() && pxr()->progBinary && out && max > 0 ? pxr()->progBinary(pid, out, max, &f) : 0;
    if (len)
        *len = n;
    if (format)
        *format = f;
}
GLFN8503(void, x_glProgramBinary, (GLuint pid, GLenum f, const void *b, GLsizei n))
{
    Prog8503 *p = g_progAt(pid, 0);
    if (p && p->live)
        p->linked = pxr() && pxr()->progLoadBinary && b && n > 0 ? pxr()->progLoadBinary(pid, f, b, n) != 0 : 0;
}
GLFN8503(GLuint, x_glGetUniformBlockIndex, (GLuint pid, const GLchar *name))
{
    if (!pxr() || !name)
        return K_INVALID_INDEX;
    const int i = pxr()->blockIndex(pid, name);
    return i < 0 ? K_INVALID_INDEX : (GLuint)i;
}
GLFN8503(void, x_glUniformBlockBinding, (GLuint pid, GLuint index, GLuint binding))
{
    if (pxr())
        pxr()->blockBinding(pid, (int)index, (int)binding);
}

/* ---------------------------------------------------------------- framebuffers */
GLFN8503(void, x_glGenFramebuffers, (GLsizei n, GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
        ids[i] = pxr() ? pxr()->targetCreate() : 0;
}
GLFN8503(void, x_glDeleteFramebuffers, (GLsizei n, const GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
    {
        if (!ids[i])
            continue;
        if (pxr())
            pxr()->targetDelete(ids[i]);
        {
            Fbo11502 *b = g_fbo11502At(ids[i], 0); /* (port 11502: forgotten with it) */
            if (b)
                memset(b, 0, sizeof *b);
        }
        if (G8503.drawFbo == ids[i])
            G8503.drawFbo = 0;
        if (G8503.readFbo == ids[i])
            G8503.readFbo = 0;
    }
}
GLFN8503(void, x_glBindFramebuffer, (GLenum target, GLuint id))
{
    ready8503();
    if (target == K_FRAMEBUFFER || target == K_DRAW_FRAMEBUFFER)
        G8503.drawFbo = id;
    if (target == K_FRAMEBUFFER || target == K_READ_FRAMEBUFFER)
        G8503.readFbo = id;
}
static void attach(GLenum target, GLenum point, GLuint tex)
{
    ready8503();
    const GLuint f = target == K_READ_FRAMEBUFFER ? G8503.readFbo : G8503.drawFbo;
    if (!f || !pxr())
        return;
    if (point == K_COLOR_ATTACHMENT0)
        pxr()->targetAttach(f, tex, PXR_KEEP);
    else if (point == K_DEPTH_ATTACHMENT || point == K_DEPTH_STENCIL_ATTACHMENT)
        pxr()->targetAttach(f, PXR_KEEP, tex);
}
GLFN8503(void, x_glFramebufferTexture2D, (GLenum target, GLenum point, GLenum texTarget, GLuint tex, GLint level))
{
    (void)texTarget;
    if (level != 0)
        note8503("drawing into a texture level other than 0 (level 0 used)");
    attach(target, point, tex);
    note11502(target == K_READ_FRAMEBUFFER ? G8503.readFbo : G8503.drawFbo, point, tex, 0); /* (port 11502) */
}
GLFN8503(void, x_glGenRenderbuffers, (GLsizei n, GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n; ++i)
    {
        const GLuint id = G8503.nextRb++;
        Rb8503 *r = g_rbAt(id, 1);
        GLuint t = 0;
        x_glGenTextures(1, &t); /* (a renderbuffer is kept as a texture) */
        if (r)
            r->live = 1, r->tex = t;
        ids[i] = r ? id : 0;
    }
}
GLFN8503(void, x_glDeleteRenderbuffers, (GLsizei n, const GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
    {
        Rb8503 *r = g_rbAt(ids[i], 0);
        if (!r || !r->live)
            continue;
        x_glDeleteTextures(1, &r->tex);
        memset(r, 0, sizeof *r);
        if (G8503.renderbuffer == ids[i])
            G8503.renderbuffer = 0;
    }
}
GLFN8503(void, x_glBindRenderbuffer, (GLenum target, GLuint id))
{
    ready8503();
    (void)target;
    G8503.renderbuffer = id;
}
GLFN8503(void, x_glRenderbufferStorage, (GLenum target, GLenum fmt, GLsizei w, GLsizei h))
{
    (void)target;
    Rb8503 *r = g_rbAt(G8503.renderbuffer, 0);
    Tex8503 *t = r && r->live ? texInfo(r->tex) : NULL;
    if (!t || !pxr())
        return;
    makeTex(r->tex, t, fmt, w, h, 0, 1);
    t->defined = 1;
}
GLFN8503(void, x_glFramebufferRenderbuffer, (GLenum target, GLenum point, GLenum rbTarget, GLuint rb))
{
    (void)rbTarget;
    Rb8503 *r = g_rbAt(rb, 0);
    attach(target, point, r && r->live ? r->tex : 0);
    note11502(target == K_READ_FRAMEBUFFER ? G8503.readFbo : G8503.drawFbo, point, r && r->live ? rb : 0u, 1); /* (port 11502) */
}
GLFN8503(GLenum, x_glCheckFramebufferStatus, (GLenum target))
{
    ready8503();
    const GLuint f = target == K_READ_FRAMEBUFFER ? G8503.readFbo : G8503.drawFbo;
    if (!f)
        return K_FRAMEBUFFER_COMPLETE;
    int w = 0, h = 0, color = 0, depth = 0;
    if (pxr())
        pxr()->targetInfo(f, &w, &h, &color, &depth);
    return (color || depth) ? K_FRAMEBUFFER_COMPLETE : K_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT;
}
GLFN8503(void, x_glGetFramebufferAttachmentParameteriv, (GLenum a, GLenum b, GLenum c, GLint *v))
{
    *v = 0;
    if (!on11502()) /* (as before 11502) */
        return;
    ready8503();
    const Fbo11502 *f = g_fbo11502At(a == K_READ_FRAMEBUFFER ? G8503.readFbo : G8503.drawFbo, 0);
    if (!f)
        return;
    GLuint obj = 0;
    int isRb = 0;
    if (b == K_COLOR_ATTACHMENT0)
        obj = f->color, isRb = f->colorIsRb;
    else if (b == K_DEPTH_ATTACHMENT || b == K_DEPTH_STENCIL_ATTACHMENT)
        obj = f->depth, isRb = f->depthIsRb;
    if (c == 0x8CD0u) /* GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE: GL_RENDERBUFFER / GL_TEXTURE / GL_NONE */
        *v = obj == 0u ? 0 : isRb ? 0x8D41 : 0x1702;
    else if (c == 0x8CD1u) /* GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME */
        *v = (GLint)obj;
}
GLFN8503(void, x_glBlitFramebuffer, (GLint sx0, GLint sy0, GLint sx1, GLint sy1, GLint dx0, GLint dy0, GLint dx1, GLint dy1,
                                     GLbitfield mask, GLenum filter))
{
    ready8503();
    if (!pxr())
        return;
    const int s[4] = {sx0, sy0, sx1, sy1}, d[4] = {dx0, dy0, dx1, dy1};
    pxr()->blit(G8503.readFbo, G8503.drawFbo, s, d, (mask & K_COLOR_BUFFER_BIT) != 0, (mask & K_DEPTH_BUFFER_BIT) != 0, filter == K_LINEAR);
}

/* ---------------------------------------------------------------- reading pictures back */
/* g: w x h pixels in a backend format's GPU layout -> out as OpenGL packs them (format / type, pack alignment) */
static void convertOut(int fmt, int w, int h, const uint8_t *g, GLenum format, GLenum type, void *out)
{
    const int gb = pxrFormatBytes(fmt);
    int comps = format == K_RED || format == K_RED_INTEGER || format == K_DEPTH_COMPONENT ? 1 : format == K_RG ? 2 : format == K_RGB ? 3 : 4;
    const int ob = type == K_FLOAT ? 4 * comps : type == K_HALF_FLOAT ? 2 * comps : comps;
    size_t pitch = (size_t)(G8503.packRow > 0 ? G8503.packRow : w) * (size_t)ob;
    const size_t a = (size_t)(G8503.packAlign > 0 ? G8503.packAlign : 1);
    pitch = (pitch + a - 1) / a * a;
    for (int y = 0; y < h; ++y)
    {
        const uint8_t *s = g + (size_t)y * w * gb;
        uint8_t *d = (uint8_t *)out + (size_t)y * pitch;
        if (gb == ob && !(fmt == PXR_RGBA8 && format == 0x80E1))
            memcpy(d, s, (size_t)w * gb);
        else if (fmt == PXR_RGBA8 && type == K_UNSIGNED_BYTE)
            for (int x = 0; x < w; ++x)
            {
                if (format == 0x80E1) /* BGRA */
                    d[x * 4] = s[x * 4 + 2], d[x * 4 + 1] = s[x * 4 + 1], d[x * 4 + 2] = s[x * 4], d[x * 4 + 3] = s[x * 4 + 3];
                else
                    memcpy(d + x * comps, s + x * 4, (size_t)comps);
            }
        else
        {
            note8503("reading a picture back in another format");
            memcpy(d, s, (size_t)w * (size_t)(gb < ob ? gb : ob));
        }
    }
}
GLFN8503(void, x_glReadPixels, (GLint x, GLint y, GLsizei w, GLsizei h, GLenum format, GLenum type, void *out))
{
    ready8503();
    if (!pxr() || w <= 0 || h <= 0 || !out)
        return;
    int tw = 0, th = 0, fmt = 0, depth = 0;
    pxr()->targetInfo(G8503.readFbo, &tw, &th, &fmt, &depth);
    if (!fmt)
        return;
    uint8_t *g = (uint8_t *)malloc((size_t)w * h * (size_t)pxrFormatBytes(fmt));
    if (g && pxr()->readPixels(G8503.readFbo, x, y, w, h, g))
        convertOut(fmt, w, h, g, format, type, out);
    free(g);
}
GLFN8503(void, x_glGetTexImage, (GLenum target, GLint level, GLenum format, GLenum type, void *out))
{
    ready8503();
    const GLuint id = boundId(target);
    Tex8503 *t = texInfo(id);
    if (!t || !t->made || !pxr() || !out || t->format >= PXR_DEPTH)
        return;
    const int w = t->w >> level > 0 ? t->w >> level : 1, h = t->h >> level > 0 ? t->h >> level : 1;
    uint8_t *g = (uint8_t *)malloc((size_t)w * h * (size_t)pxrFormatBytes(t->format));
    if (g && pxr()->texRead(id, level, 0, 0, 0, w, h, g))
        convertOut(t->format, w, h, g, format, type, out);
    free(g);
}
GLFN8503(void, x_glGetCompressedTexImage, (GLenum a, GLint b, void *c))
{
    (void)a, (void)b, (void)c;
    note8503("reading a compressed texture back");
}
/* a part of the read framebuffer copied into the bound texture (both in OpenGL's row order: no turning over) */
GLFN8503(void, x_glCopyTexSubImage2D, (GLenum target, GLint level, GLint xoff, GLint yoff, GLint x, GLint y, GLsizei w, GLsizei h))
{
    ready8503();
    const GLuint id = boundId(target);
    Tex8503 *t = texInfo(id);
    if (!t || !t->made || !pxr() || w <= 0 || h <= 0)
        return;
    pxr()->texCopyFromTarget(id, level, 0, xoff, yoff, G8503.readFbo, x, y, w, h);
    if (level + 1 > t->defined)
        t->defined = level + 1;
}
GLFN8503(void, x_glReadBuffer, (GLenum m)) { (void)m; }
GLFN8503(void, x_glDrawBuffer, (GLenum m)) { (void)m; }

/* ---------------------------------------------------------------- port 10500: queries, a texture's level sizes
 * 12-18 (native VULKAN): the chest glow was a diamond. The game's torch flare (sho patch 0284) counts the torch
 * point's pixels that pass the depth test with an occlusion query (SAMPLES_PASSED) and sets the glow's strength from
 * that share; this front end had no queries, so the game used its old way (the glow only inside the test quad: the
 * diamond). Queries are answered by the backend now (ps2x_render.h queryCreate ...): counts and GPU timestamps, read
 * when the GPU has them; a result asked before then is 0 (nothing here waits). Also glGetTexLevelParameteriv (port
 * 2160 / 2161 asked the light picture's real format: "got GL format 0x0"). */
static uint32_t g_query10500; /* the samples query begun (0: none) */
GLFN8503(void, x_glGenQueries, (GLsizei n, GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n && ids; ++i)
        ids[i] = pxr() && pxr()->queryCreate ? pxr()->queryCreate() : 0u;
}
GLFN8503(void, x_glDeleteQueries, (GLsizei n, const GLuint *ids))
{
    ready8503();
    for (GLsizei i = 0; i < n && ids; ++i)
    {
        if (ids[i] && ids[i] == g_query10500)
            g_query10500 = 0u;
        if (ids[i] && pxr() && pxr()->queryDelete)
            pxr()->queryDelete(ids[i]);
    }
}
GLFN8503(void, x_glBeginQuery, (GLenum target, GLuint id))
{
    ready8503();
    if (target != 0x8914u /* SAMPLES_PASSED */)
    {
        note8503("a query other than SAMPLES_PASSED");
        return;
    }
    if (pxr() && pxr()->queryBegin && id)
    {
        pxr()->queryBegin(id);
        g_query10500 = id;
    }
}
GLFN8503(void, x_glEndQuery, (GLenum target))
{
    ready8503();
    if (target == 0x8914u && g_query10500 && pxr() && pxr()->queryEnd)
        pxr()->queryEnd(g_query10500);
    if (target == 0x8914u)
        g_query10500 = 0u;
}
GLFN8503(void, x_glQueryCounter, (GLuint id, GLenum target))
{
    ready8503();
    if (target == 0x8E28u /* TIMESTAMP */ && id && pxr() && pxr()->queryTimestamp)
        pxr()->queryTimestamp(id);
}
static uint64_t queryGet10500(GLuint id, GLenum pname)
{
    uint64_t v = 0u;
    const int r = id && pxr() && pxr()->queryResult ? pxr()->queryResult(id, &v) : -1;
    if (pname == 0x8867u /* QUERY_RESULT_AVAILABLE */)
        return r == 1 ? 1u : 0u;
    return r == 1 ? v : 0u; /* QUERY_RESULT / QUERY_RESULT_NO_WAIT: not there yet = 0 (never waited for) */
}
GLFN8503(void, x_glGetQueryObjectuiv, (GLuint id, GLenum pname, GLuint *out))
{
    ready8503();
    if (out)
    {
        const uint64_t v = queryGet10500(id, pname);
        *out = v > 0xFFFFFFFFu ? 0xFFFFFFFFu : (GLuint)v;
    }
}
GLFN8503(void, x_glGetQueryObjectiv, (GLuint id, GLenum pname, GLint *out))
{
    ready8503();
    if (out)
    {
        const uint64_t v = queryGet10500(id, pname);
        *out = v > 0x7FFFFFFFu ? 0x7FFFFFFF : (GLint)v;
    }
}
GLFN8503(void, x_glGetQueryObjectui64v, (GLuint id, GLenum pname, uint64_t *out))
{
    ready8503();
    if (out)
        *out = queryGet10500(id, pname);
}
static GLint internalOf10500(int format)
{
    switch (format)
    {
    case PXR_RGBA8: return 0x8058; /* RGBA8 */
    case PXR_R8: return K_R8;
    case PXR_RG8: return K_RG8;
    case PXR_R8_WHOLE: return K_R8UI;
    case PXR_R16F: return K_R16F;
    case PXR_R32F: return K_R32F;
    case PXR_RGBA16F: return K_RGBA16F;
    case PXR_RGBA32F: return K_RGBA32F;
    case PXR_DEPTH: return K_DEPTH_COMPONENT32F;
    case PXR_DEPTH24: return K_DEPTH24_STENCIL8;
    default: return 0;
    }
}
GLFN8503(void, x_glGetTexLevelParameteriv, (GLenum target, GLint level, GLenum pname, GLint *out))
{
    ready8503();
    if (!out)
        return;
    const GLuint id = boundId(target);
    int format = 0, w = 0, h = 0, layers = 0, levels = 0;
    if (id && pxr() && pxr()->texInfo) /* (the backend's own record: the drawing layer's textures too) */
        pxr()->texInfo(id, &format, &w, &h, &layers, &levels);
    if (level < 0)
        level = 0;
    {
        const Tex8503 *k = g_texAt(id, 0); /* port 10512: one kept smaller for the VRAM budget: the size the game gave */
        if (k && k->live && !k->foreign && k->shrink)
            w <<= k->shrink, h <<= k->shrink;
    }
    switch (pname)
    {
    case 0x1003: *out = internalOf10500(format); break; /* TEXTURE_INTERNAL_FORMAT */
    case 0x1000: *out = w > 0 ? (w >> level > 0 ? w >> level : 1) : 0; break; /* TEXTURE_WIDTH */
    case 0x1001: *out = h > 0 ? (h >> level > 0 ? h >> level : 1) : 0; break; /* TEXTURE_HEIGHT */
    case 0x8C1D: *out = layers; break; /* TEXTURE_DEPTH (array layers) */
    default: *out = 0; break;
    }
}

/* ---------------------------------------------------------------- the list */
typedef struct
{
    const char *name;
    void *fn;
} Proc8503;
#define P8503(n) {#n, (void *)&x_##n}
static const Proc8503 kProcs8503[] = {
    P8503(glGetString), P8503(glGetStringi), P8503(glGetIntegerv), P8503(glGetError), P8503(glFinish), P8503(glFlush),
    P8503(glTextureBarrier), P8503(glEnable), P8503(glDisable), P8503(glIsEnabled), P8503(glBlendFunc),
    P8503(glBlendFuncSeparate), P8503(glBlendEquation), P8503(glBlendEquationSeparate), P8503(glDepthFunc),
    P8503(glDepthMask), P8503(glCullFace), P8503(glFrontFace), P8503(glColorMask), P8503(glViewport), P8503(glScissor),
    P8503(glPolygonOffset), P8503(glStencilFunc), P8503(glStencilOp), P8503(glStencilMask), P8503(glClearColor),
    P8503(glClearDepth), P8503(glClearStencil), P8503(glClear), P8503(glPixelStorei), P8503(glGenTextures),
    P8503(glDeleteTextures), P8503(glActiveTexture), P8503(glBindTexture), P8503(glTexImage2D), P8503(glTexImage3D),
    P8503(glCopyImageSubData), P8503(glTexSubImage2D), P8503(glCompressedTexImage2D), P8503(glTexParameteri),
    P8503(glTexParameterf), P8503(glTexParameteriv), P8503(glGenerateMipmap), P8503(glGenBuffers), P8503(glDeleteBuffers),
    P8503(glBindBuffer), P8503(glBufferData), P8503(glBufferSubData), P8503(glBindBufferBase), P8503(glBindBufferRange),
    P8503(glGenVertexArrays), P8503(glDeleteVertexArrays), P8503(glBindVertexArray), P8503(glEnableVertexAttribArray),
    P8503(glDisableVertexAttribArray), P8503(glVertexAttribPointer), P8503(glVertexAttrib2fv), P8503(glVertexAttrib3fv),
    P8503(glVertexAttrib4fv), P8503(glVertexAttrib4f), P8503(glDrawArrays), P8503(glDrawElements),
    P8503(glCreateShader), P8503(glShaderSource), P8503(glCompileShader), P8503(glGetShaderiv), P8503(glGetShaderInfoLog),
    P8503(glDeleteShader), P8503(glCreateProgram), P8503(glAttachShader), P8503(glDetachShader),
    P8503(glBindAttribLocation), P8503(glLinkProgram), P8503(glGetProgramiv), P8503(glGetProgramInfoLog),
    P8503(glDeleteProgram), P8503(glUseProgram), P8503(glGetUniformLocation), P8503(glGetAttribLocation),
    P8503(glUniform1i), P8503(glUniform1f), P8503(glUniform2f), P8503(glUniform4f), P8503(glUniform4i),
    P8503(glUniform1fv), P8503(glUniform2fv), P8503(glUniform3fv), P8503(glUniform4fv), P8503(glUniform1iv),
    P8503(glUniform2iv), P8503(glUniform3iv), P8503(glUniform4iv), P8503(glUniform1uiv), P8503(glUniform2uiv),
    P8503(glUniform3uiv), P8503(glUniform4uiv), P8503(glUniformMatrix4fv), P8503(glUniformMatrix3fv),
    P8503(glGenFramebuffers), P8503(glDeleteFramebuffers), P8503(glBindFramebuffer), P8503(glFramebufferTexture2D),
    P8503(glGenRenderbuffers), P8503(glDeleteRenderbuffers), P8503(glBindRenderbuffer), P8503(glRenderbufferStorage),
    P8503(glFramebufferRenderbuffer), P8503(glCheckFramebufferStatus), P8503(glGetFramebufferAttachmentParameteriv),
    P8503(glBlitFramebuffer), P8503(glReadPixels), P8503(glGetTexImage), P8503(glGetActiveUniform),
    P8503(glGetActiveAttrib), P8503(glGetUniformfv), P8503(glGetUniformiv), P8503(glGetBooleanv), P8503(glGetFloatv),
    P8503(glProgramParameteri), P8503(glGetProgramBinary), P8503(glProgramBinary), P8503(glGetUniformBlockIndex),
    P8503(glUniformBlockBinding), P8503(glGetCompressedTexImage), P8503(glCopyTexSubImage2D), P8503(glReadBuffer),
    P8503(glDrawBuffer),
    P8503(glGenQueries), P8503(glDeleteQueries), P8503(glBeginQuery), P8503(glEndQuery), P8503(glQueryCounter), /* port 10500 */
    P8503(glGetQueryObjectuiv), P8503(glGetQueryObjectiv), P8503(glGetQueryObjectui64v), P8503(glGetTexLevelParameteriv),
};

void *pxrGlProc(const char *name)
{
    if (!name)
        return NULL;
    for (size_t i = 0; i < sizeof kProcs8503 / sizeof kProcs8503[0]; ++i)
        if (strcmp(kProcs8503[i].name, name) == 0)
            return kProcs8503[i].fn;
    return NULL;
}
