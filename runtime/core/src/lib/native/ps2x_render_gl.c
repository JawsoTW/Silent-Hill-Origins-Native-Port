/* port 8502: the shared renderer base's OPENGL backend (ps2x_render.h), in plain C, through OpenGL function pointers
 * from the game's own loader (so 9602's kept OpenGL state stays right). Names are OpenGL's own (textures, buffers,
 * framebuffers, programs). The game's OpenGL drawing doesn't need it (it talks to OpenGL straight away, as before);
 * it is the base's OpenGL side for drawing code written against the base, and with PS2X_8503_GL_BASE=1 the game's
 * OpenGL calls go through the base onto it (to check the base against plain OpenGL: same picture).
 * Other drawing (the drawing layer's menus, 2D) shares the context and sets OpenGL's state its own way, so each draw
 * here sets all the state it needs (nothing is assumed from the draw before). */
#include "ps2x_render.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) && !defined(_WIN64)
#define GLE8502 __stdcall
#else
#define GLE8502
#endif
typedef unsigned int GLenum;
typedef unsigned int GLuint;
typedef int GLint;
typedef int GLsizei;
typedef unsigned char GLboolean;
typedef float GLfloat;
typedef char GLchar;
typedef unsigned int GLbitfield;
typedef ptrdiff_t GLintptr;
typedef ptrdiff_t GLsizeiptr;

/* the OpenGL functions used: X(return, name, arguments) */
#define GL8502_FNS(X)                                                                                                   \
    X(void, glGenBuffers, (GLsizei, GLuint *)) X(void, glDeleteBuffers, (GLsizei, const GLuint *))                      \
    X(void, glBindBuffer, (GLenum, GLuint)) X(void, glBufferData, (GLenum, GLsizeiptr, const void *, GLenum))           \
    X(void, glBufferSubData, (GLenum, GLintptr, GLsizeiptr, const void *))                                              \
    X(void, glBindBufferRange, (GLenum, GLuint, GLuint, GLintptr, GLsizeiptr))                                          \
    X(void, glBindBufferBase, (GLenum, GLuint, GLuint))                                                                 \
    X(void, glGenTextures, (GLsizei, GLuint *)) X(void, glDeleteTextures, (GLsizei, const GLuint *))                    \
    X(void, glActiveTexture, (GLenum)) X(void, glBindTexture, (GLenum, GLuint))                                         \
    X(void, glTexImage2D, (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *))                \
    X(void, glTexImage3D, (GLenum, GLint, GLint, GLsizei, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *))      \
    X(void, glTexSubImage2D, (GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *))            \
    X(void, glTexParameteri, (GLenum, GLenum, GLint)) X(void, glTexParameterf, (GLenum, GLenum, GLfloat))               \
    X(void, glTexParameteriv, (GLenum, GLenum, const GLint *)) X(void, glGenerateMipmap, (GLenum))                      \
    X(void, glGetTexImage, (GLenum, GLint, GLenum, GLenum, void *)) X(void, glPixelStorei, (GLenum, GLint))             \
    X(void, glCopyTexSubImage2D, (GLenum, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei))                          \
    X(void, glCopyImageSubData, (GLuint, GLenum, GLint, GLint, GLint, GLint, GLuint, GLenum, GLint, GLint, GLint, GLint,  \
                                 GLsizei, GLsizei, GLsizei))                                                            \
    X(void, glGenFramebuffers, (GLsizei, GLuint *)) X(void, glDeleteFramebuffers, (GLsizei, const GLuint *))            \
    X(void, glBindFramebuffer, (GLenum, GLuint)) X(void, glFramebufferTexture2D, (GLenum, GLenum, GLenum, GLuint, GLint)) \
    X(void, glBlitFramebuffer, (GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum))            \
    X(void, glReadPixels, (GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void *))                                     \
    X(void, glClear, (GLbitfield)) X(void, glClearColor, (GLfloat, GLfloat, GLfloat, GLfloat))                          \
    X(void, glClearDepth, (double)) X(GLuint, glCreateProgram, (void)) X(void, glDeleteProgram, (GLuint))               \
    X(GLuint, glCreateShader, (GLenum)) X(void, glShaderSource, (GLuint, GLsizei, const GLchar *const *, const GLint *)) \
    X(void, glCompileShader, (GLuint)) X(void, glAttachShader, (GLuint, GLuint)) X(void, glDetachShader, (GLuint, GLuint)) \
    X(void, glDeleteShader, (GLuint)) X(void, glBindAttribLocation, (GLuint, GLuint, const GLchar *))                   \
    X(void, glLinkProgram, (GLuint)) X(void, glGetProgramiv, (GLuint, GLenum, GLint *))                                 \
    X(void, glGetProgramInfoLog, (GLuint, GLsizei, GLsizei *, GLchar *))                                                \
    X(void, glGetShaderInfoLog, (GLuint, GLsizei, GLsizei *, GLchar *)) X(void, glUseProgram, (GLuint))                 \
    X(GLint, glGetUniformLocation, (GLuint, const GLchar *)) X(GLint, glGetAttribLocation, (GLuint, const GLchar *))    \
    X(void, glGetActiveUniform, (GLuint, GLuint, GLsizei, GLsizei *, GLint *, GLenum *, GLchar *))                     \
    X(void, glGetActiveAttrib, (GLuint, GLuint, GLsizei, GLsizei *, GLint *, GLenum *, GLchar *))                      \
    X(void, glGetUniformfv, (GLuint, GLint, GLfloat *)) X(GLuint, glGetUniformBlockIndex, (GLuint, const GLchar *))     \
    X(void, glUniformBlockBinding, (GLuint, GLuint, GLuint))                                                            \
    X(void, glUniform1fv, (GLint, GLsizei, const GLfloat *)) X(void, glUniform2fv, (GLint, GLsizei, const GLfloat *))   \
    X(void, glUniform3fv, (GLint, GLsizei, const GLfloat *)) X(void, glUniform4fv, (GLint, GLsizei, const GLfloat *))   \
    X(void, glUniform1iv, (GLint, GLsizei, const GLint *)) X(void, glUniform2iv, (GLint, GLsizei, const GLint *))       \
    X(void, glUniform3iv, (GLint, GLsizei, const GLint *)) X(void, glUniform4iv, (GLint, GLsizei, const GLint *))       \
    X(void, glUniform1uiv, (GLint, GLsizei, const GLuint *)) X(void, glUniform2uiv, (GLint, GLsizei, const GLuint *))   \
    X(void, glUniform3uiv, (GLint, GLsizei, const GLuint *)) X(void, glUniform4uiv, (GLint, GLsizei, const GLuint *))   \
    X(void, glUniformMatrix3fv, (GLint, GLsizei, GLboolean, const GLfloat *))                                           \
    X(void, glUniformMatrix4fv, (GLint, GLsizei, GLboolean, const GLfloat *))                                           \
    X(void, glGenVertexArrays, (GLsizei, GLuint *)) X(void, glBindVertexArray, (GLuint))                                \
    X(void, glEnableVertexAttribArray, (GLuint)) X(void, glDisableVertexAttribArray, (GLuint))                          \
    X(void, glVertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void *))                          \
    X(void, glVertexAttrib4fv, (GLuint, const GLfloat *)) X(void, glDrawArrays, (GLenum, GLint, GLsizei))               \
    X(void, glDrawElements, (GLenum, GLsizei, GLenum, const void *)) X(void, glEnable, (GLenum))                        \
    X(void, glDisable, (GLenum)) X(void, glBlendFuncSeparate, (GLenum, GLenum, GLenum, GLenum))                         \
    X(void, glBlendEquationSeparate, (GLenum, GLenum)) X(void, glDepthFunc, (GLenum)) X(void, glDepthMask, (GLboolean)) \
    X(void, glCullFace, (GLenum)) X(void, glFrontFace, (GLenum))                                                        \
    X(void, glColorMask, (GLboolean, GLboolean, GLboolean, GLboolean)) X(void, glViewport, (GLint, GLint, GLsizei, GLsizei)) \
    X(void, glScissor, (GLint, GLint, GLsizei, GLsizei)) X(void, glPolygonOffset, (GLfloat, GLfloat))                   \
    X(void, glFinish, (void)) X(void, glGetIntegerv, (GLenum, GLint *)) X(void, glGetFloatv, (GLenum, GLfloat *))

/* port 10510: used when the driver has them (queries: port 10500's; program binaries: port 4438's disk cache; the
 * driver's own name strings) */
#define GL10510_OPT(X)                                                                                                  \
    X(void, glGenQueries, (GLsizei, GLuint *)) X(void, glDeleteQueries, (GLsizei, const GLuint *))                      \
    X(void, glBeginQuery, (GLenum, GLuint)) X(void, glEndQuery, (GLenum)) X(void, glQueryCounter, (GLuint, GLenum))      \
    X(void, glGetQueryObjectiv, (GLuint, GLenum, GLint *)) X(void, glGetQueryObjectui64v, (GLuint, GLenum, uint64_t *)) \
    X(void, glProgramParameteri, (GLuint, GLenum, GLint))                                                               \
    X(void, glGetProgramBinary, (GLuint, GLsizei, GLsizei *, GLenum *, void *))                                         \
    X(void, glProgramBinary, (GLuint, GLenum, const void *, GLsizei)) X(const unsigned char *, glGetString, (GLenum))   \
    X(void, glTexSubImage3D, (GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLenum, const void *)) \
    X(void, glGetUniformiv, (GLuint, GLint, GLint *)) X(void, glGetUniformuiv, (GLuint, GLint, GLuint *)) /* (port 10533) */ \
    /* port 13902: OpenGL 4.5's direct calls (a texture / buffer changed by its name, nothing bound for it) */        \
    X(void, glCreateBuffers, (GLsizei, GLuint *)) X(void, glNamedBufferData, (GLuint, GLsizeiptr, const void *, GLenum))  \
    X(void, glNamedBufferSubData, (GLuint, GLintptr, GLsizeiptr, const void *))                                          \
    X(void, glTextureSubImage2D, (GLuint, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *))         \
    X(void, glTextureSubImage3D, (GLuint, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLenum, const void *)) \
    X(void, glTextureParameteri, (GLuint, GLenum, GLint)) X(void, glTextureParameterf, (GLuint, GLenum, GLfloat))      \
    X(void, glTextureParameteriv, (GLuint, GLenum, const GLint *)) X(void, glGenerateTextureMipmap, (GLuint))

static struct
{
#define GL8502_DECL(r, n, a) r(GLE8502 *n) a;
    GL8502_FNS(GL8502_DECL)
    GL10510_OPT(GL8502_DECL)
#undef GL8502_DECL
} gl8502;

/* port 10510: what this backend last set in OpenGL, so a draw only changes what differs (when the game's OpenGL all
 * goes through the base, nothing else changes OpenGL's state behind it; the F1 panel's ImGui says so with
 * pxrGlBaseDirty10510). Off (g_keep10510 0): every draw sets everything, as 8502 did (tools / tests sharing the
 * context). K10510_UNKNOWN: not known (set again on next use) */
#define K10510_UNKNOWN 0xFFFFFFFFu
typedef struct
{
    uint32_t buf, offset, stride, type, size, norm, on;
    float value[4];
} Attr10510;
static struct
{
    int stValid;
    PxrState st;
    uint32_t fbo, prog, active, vao, arrayBuf;
    uint32_t tex2d[PXR_UNITS], texArr[PXR_UNITS];
    Attr10510 attr[PXR_ATTRIBS];
    uint32_t elem;
    PxrUbo ubo[PXR_UBOS];
} K10510;
static int g_keep10510;
/* port 13902 (12-25: OpenGL to the newest version): on an OpenGL 4.5 or newer context (4.6 since port 13900),
 * uploads, texture settings, mipmaps and buffer data go by the texture's / buffer's name (4.5's direct calls) instead
 * of binding it to texture unit 0 / ARRAY_BUFFER first: fewer OpenGL calls, and the next draw no longer has to bind
 * unit 0 / the vertex buffer again. Same pixels and bytes. Older contexts (or SDL_GPU's OpenGL layer): as before.
 * PS2X_13902_OFF=1: as before everywhere */
static int g_dsa13902;
static void forget10510(void)
{
    memset(&K10510, 0xFF, sizeof K10510); /* (every number unknown) */
    K10510.stValid = 0;
}

enum
{
    E_TEXTURE_2D = 0x0DE1, E_TEXTURE_2D_ARRAY = 0x8C1A, E_TEXTURE0 = 0x84C0, E_ARRAY_BUFFER = 0x8892,
    E_ELEMENT_ARRAY_BUFFER = 0x8893, E_UNIFORM_BUFFER = 0x8A11, E_COPY_WRITE_BUFFER = 0x8F37, E_STREAM_DRAW = 0x88E0,
    E_DYNAMIC_DRAW = 0x88E8, E_FRAMEBUFFER = 0x8D40, E_READ_FRAMEBUFFER = 0x8CA8, E_DRAW_FRAMEBUFFER = 0x8CA9,
    E_COLOR_ATTACHMENT0 = 0x8CE0, E_DEPTH_ATTACHMENT = 0x8D00, E_DEPTH_STENCIL_ATTACHMENT = 0x821A,
    E_COLOR_BUFFER_BIT = 0x4000, E_DEPTH_BUFFER_BIT = 0x0100, E_STENCIL_BUFFER_BIT = 0x0400, E_NEAREST = 0x2600,
    E_LINEAR = 0x2601, E_BLEND = 0x0BE2, E_DEPTH_TEST = 0x0B71, E_CULL_FACE = 0x0B44, E_SCISSOR_TEST = 0x0C11,
    E_STENCIL_TEST = 0x0B90, E_POLYGON_OFFSET_FILL = 0x8037, E_CW = 0x0900, E_CCW = 0x0901,
    E_VERTEX_SHADER = 0x8B31, E_FRAGMENT_SHADER = 0x8B30, E_LINK_STATUS = 0x8B82, E_FLOAT = 0x1406,
    E_UNSIGNED_BYTE = 0x1401, E_HALF_FLOAT = 0x140B, E_UNSIGNED_INT_24_8 = 0x84FA,
    E_RED = 0x1903, E_RG = 0x8227, E_RGBA = 0x1908, E_RED_INTEGER = 0x8D94, E_DEPTH_COMPONENT = 0x1902,
    E_DEPTH_STENCIL = 0x84F9, E_RGBA8 = 0x8058, E_R8 = 0x8229, E_RG8 = 0x822B, E_R8UI = 0x8232, E_R16F = 0x822D,
    E_R32F = 0x822E, E_RGBA16F = 0x881A, E_RGBA32F = 0x8814, E_DEPTH_COMPONENT32F = 0x8CAC, E_DEPTH24_STENCIL8 = 0x88F0,
    E_TEXTURE_MAG_FILTER = 0x2800, E_TEXTURE_MIN_FILTER = 0x2801, E_TEXTURE_WRAP_S = 0x2802, E_TEXTURE_WRAP_T = 0x2803,
    E_TEXTURE_MAX_LEVEL = 0x813D, E_TEXTURE_LOD_BIAS = 0x8501, E_TEXTURE_MAX_ANISOTROPY = 0x84FE,
    E_TEXTURE_SWIZZLE_RGBA = 0x8E46, E_PACK_ALIGNMENT = 0x0D05, E_UNPACK_ALIGNMENT = 0x0CF5, E_UNPACK_ROW_LENGTH = 0x0CF2,
    E_PACK_ROW_LENGTH = 0x0D02, E_MAX_TEXTURE_SIZE = 0x0D33, E_MAX_TEXTURE_MAX_ANISOTROPY = 0x84FF,
    E_INFO_LOG_LENGTH = 0x8B84
};

/* what OpenGL doesn't say cheaply: each texture's format / size, each framebuffer's pictures, each program's log */
typedef struct
{
    int format, w, h, layers, levels;
} TexR8502;
typedef struct
{
    GLuint color, depth;
} FboR8502;
typedef struct
{
    int loc;
    uint8_t kind; /* (port 10533: 1 int / bool / sampler, 2 unsigned) */
} IntUni10533;
typedef struct
{
    char *log;
    IntUni10533 *ints; /* (port 10533: the program's whole-number uniforms by location, made on the first ask) */
    int nInts, intsMade;
} ProgR8502;
static TexR8502 *g_t8502;
static size_t g_t8502N;
static FboR8502 *g_f8502;
static size_t g_f8502N;
static ProgR8502 *g_p8502;
static size_t g_p8502N;
static void *grow8502(void *p, size_t *n, size_t want, size_t each)
{
    if (want < *n)
        return p;
    size_t m = *n ? *n : 64;
    while (m <= want)
        m *= 2;
    void *q = realloc(p, m * each);
    if (!q)
        return NULL;
    memset((char *)q + *n * each, 0, (m - *n) * each);
    *n = m;
    return q;
}
static TexR8502 *texR(GLuint id)
{
    if (id == 0 || id > (1u << 24))
        return NULL;
    void *q = grow8502(g_t8502, &g_t8502N, id, sizeof *g_t8502);
    if (!q)
        return NULL;
    g_t8502 = (TexR8502 *)q;
    return &g_t8502[id];
}
static FboR8502 *fboR(GLuint id)
{
    if (id == 0 || id > (1u << 24))
        return NULL;
    void *q = grow8502(g_f8502, &g_f8502N, id, sizeof *g_f8502);
    if (!q)
        return NULL;
    g_f8502 = (FboR8502 *)q;
    return &g_f8502[id];
}
static ProgR8502 *progR(GLuint id)
{
    if (id == 0 || id > (1u << 24))
        return NULL;
    void *q = grow8502(g_p8502, &g_p8502N, id, sizeof *g_p8502);
    if (!q)
        return NULL;
    g_p8502 = (ProgR8502 *)q;
    return &g_p8502[id];
}
static GLuint g_vao8502;

/* port 10510: OpenGL's bindings through the kept copy */
static void bindFbo10510(GLuint f)
{
    if (g_keep10510 && K10510.fbo == f)
        return;
    gl8502.glBindFramebuffer(E_FRAMEBUFFER, f);
    K10510.fbo = f;
}
static void active10510(uint32_t u)
{
    if (g_keep10510 && K10510.active == u)
        return;
    gl8502.glActiveTexture(E_TEXTURE0 + (GLenum)u);
    K10510.active = u;
}
static void bindTex10510(uint32_t u, GLenum target, GLuint id)
{
    uint32_t *k = target == E_TEXTURE_2D_ARRAY ? &K10510.texArr[u] : &K10510.tex2d[u];
    if (g_keep10510 && *k == id)
        return;
    active10510(u);
    gl8502.glBindTexture(target, id);
    *k = id;
}
static void useProg10510(GLuint id)
{
    if (g_keep10510 && K10510.prog == id)
        return;
    gl8502.glUseProgram(id);
    K10510.prog = id;
}
static void arrayBuf10510(GLuint b)
{
    if (g_keep10510 && K10510.arrayBuf == b)
        return;
    gl8502.glBindBuffer(E_ARRAY_BUFFER, b);
    K10510.arrayBuf = b;
}
static void gone10510(uint32_t *list, int n, uint32_t id) /* (a deleted name: OpenGL unbinds it) */
{
    for (int i = 0; i < n; ++i)
        if (list[i] == id)
            list[i] = K10510_UNKNOWN;
}

static void glFormatOf(int f, GLint *internal, GLenum *format, GLenum *type)
{
    switch (f)
    {
    case PXR_R8: *internal = E_R8, *format = E_RED, *type = E_UNSIGNED_BYTE; return;
    case PXR_RG8: *internal = E_RG8, *format = E_RG, *type = E_UNSIGNED_BYTE; return;
    case PXR_R8_WHOLE: *internal = E_R8UI, *format = E_RED_INTEGER, *type = E_UNSIGNED_BYTE; return;
    case PXR_R16F: *internal = E_R16F, *format = E_RED, *type = E_HALF_FLOAT; return;
    case PXR_R32F: *internal = E_R32F, *format = E_RED, *type = E_FLOAT; return;
    case PXR_RGBA16F: *internal = E_RGBA16F, *format = E_RGBA, *type = E_HALF_FLOAT; return;
    case PXR_RGBA32F: *internal = E_RGBA32F, *format = E_RGBA, *type = E_FLOAT; return;
    case PXR_DEPTH: *internal = E_DEPTH_COMPONENT32F, *format = E_DEPTH_COMPONENT, *type = E_FLOAT; return;
    case PXR_DEPTH24: *internal = E_DEPTH24_STENCIL8, *format = E_DEPTH_STENCIL, *type = E_UNSIGNED_INT_24_8; return;
    default: *internal = E_RGBA8, *format = E_RGBA, *type = E_UNSIGNED_BYTE; return;
    }
}
static GLenum targetOfTex(GLuint id)
{
    const TexR8502 *t = texR(id);
    return t && t->layers ? E_TEXTURE_2D_ARRAY : E_TEXTURE_2D;
}
/* binds a texture to work on (texture unit 0: the next draw binds every unit again) */
static GLenum bindWork(GLuint id)
{
    const GLenum target = targetOfTex(id);
    bindTex10510(0, target, id); /* (port 10510: through the kept copy) */
    active10510(0);
    return target;
}

/* ---------------------------------------------------------------- buffers */
static PxrBuf b_bufCreate(void)
{
    GLuint id = 0;
    if (g_dsa13902) /* port 13902: made at once (a direct call needs a buffer that exists, not just a name) */
        gl8502.glCreateBuffers(1, &id);
    else
        gl8502.glGenBuffers(1, &id);
    return id;
}
static void b_bufData(PxrBuf b, size_t bytes, const void *data)
{
    if (g_dsa13902) /* port 13902 */
    {
        void *z = data ? NULL : calloc(bytes ? bytes : 1, 1);
        gl8502.glNamedBufferData(b, (GLsizeiptr)bytes, data ? data : z, E_DYNAMIC_DRAW);
        free(z);
        return;
    }
    arrayBuf10510(b); /* (port 10511: through ARRAY_BUFFER: SDL_GPU's OpenGL layer has no COPY_WRITE_BUFFER) */
    if (data)
        gl8502.glBufferData(E_ARRAY_BUFFER, (GLsizeiptr)bytes, data, E_DYNAMIC_DRAW);
    else
    {
        void *z = calloc(bytes ? bytes : 1, 1);
        gl8502.glBufferData(E_ARRAY_BUFFER, (GLsizeiptr)bytes, z, E_DYNAMIC_DRAW);
        free(z);
    }
}
static void b_bufSubData(PxrBuf b, size_t offset, size_t bytes, const void *data)
{
    if (g_dsa13902) /* port 13902 */
    {
        gl8502.glNamedBufferSubData(b, (GLintptr)offset, (GLsizeiptr)bytes, data);
        return;
    }
    arrayBuf10510(b); /* (port 10511) */
    gl8502.glBufferSubData(E_ARRAY_BUFFER, (GLintptr)offset, (GLsizeiptr)bytes, data);
}
static void b_bufDelete(PxrBuf b)
{
    gl8502.glDeleteBuffers(1, &b);
    for (int i = 0; i < PXR_ATTRIBS; ++i) /* (port 10510) */
        if (K10510.attr[i].buf == b)
            K10510.attr[i].buf = K10510_UNKNOWN;
    for (int i = 0; i < PXR_UBOS; ++i)
        if (K10510.ubo[i].buf == b)
            K10510.ubo[i].buf = K10510_UNKNOWN;
    if (K10510.arrayBuf == b)
        K10510.arrayBuf = K10510_UNKNOWN;
    if (K10510.elem == b)
        K10510.elem = K10510_UNKNOWN;
}

/* ---------------------------------------------------------------- textures */
static PxrTex b_texCreate(void)
{
    GLuint id = 0;
    gl8502.glGenTextures(1, &id);
    TexR8502 *t = texR(id);
    if (t)
        memset(t, 0, sizeof *t);
    return id;
}
static void b_texImage(PxrTex id, int format, int w, int h, int layers, int levels)
{
    TexR8502 *t = texR(id);
    if (!t)
        return;
    if (levels <= 0)
    {
        levels = 1;
        while ((w >> levels) > 0 || (h >> levels) > 0)
            ++levels;
    }
    /* (only the level count grows: the levels already there are kept, as the base asks) */
    const int keep = t->format == format && t->w == w && t->h == h && t->layers == layers && t->levels > 0 ? t->levels : 0;
    t->format = format, t->w = w, t->h = h, t->layers = layers, t->levels = levels;
    GLint internal;
    GLenum fmt, type;
    glFormatOf(format, &internal, &fmt, &type);
    const GLenum target = bindWork(id);
    for (int l = keep; l < levels; ++l)
    {
        const int lw = (w >> l) > 0 ? w >> l : 1, lh = (h >> l) > 0 ? h >> l : 1;
        if (layers)
            gl8502.glTexImage3D(target, l, internal, lw, lh, layers, 0, fmt, type, NULL);
        else
            gl8502.glTexImage2D(target, l, internal, lw, lh, 0, fmt, type, NULL);
    }
}
static void b_texUpload(PxrTex id, int level, int layer, int x, int y, int w, int h, const void *pixels)
{
    const TexR8502 *t = texR(id);
    if (!t || !pixels)
        return;
    GLint internal;
    GLenum fmt, type;
    glFormatOf(t->format, &internal, &fmt, &type);
    if (g_dsa13902 && t->levels > 0) /* port 13902: by its name (it exists: b_texImage bound it) */
    {
        gl8502.glPixelStorei(E_UNPACK_ALIGNMENT, 1);
        gl8502.glPixelStorei(E_UNPACK_ROW_LENGTH, 0);
        if (t->layers)
            gl8502.glTextureSubImage3D(id, level, x, y, layer, w, h, 1, fmt, type, pixels);
        else
            gl8502.glTextureSubImage2D(id, level, x, y, w, h, fmt, type, pixels);
        gl8502.glPixelStorei(E_UNPACK_ALIGNMENT, 4);
        return;
    }
    const GLenum target = bindWork(id);
    gl8502.glPixelStorei(E_UNPACK_ALIGNMENT, 1);
    gl8502.glPixelStorei(E_UNPACK_ROW_LENGTH, 0);
    if (t->layers)
    {
        if (gl8502.glTexSubImage3D) /* (port 10511: SDL_GPU's OpenGL layer has none: arrays stay empty there, as before) */
            gl8502.glTexSubImage3D(target, level, x, y, layer, w, h, 1, fmt, type, pixels);
    }
    else
        gl8502.glTexSubImage2D(target, level, x, y, w, h, fmt, type, pixels);
    gl8502.glPixelStorei(E_UNPACK_ALIGNMENT, 4);
}
static float s_maxAniso11740 = 1.0f; /* port 11740: the GPU's most (set at start) */
/* port 13902: a texture that exists (b_texImage bound it once) can be changed by its name */
static int dsaTex13902(PxrTex id)
{
    const TexR8502 *t = g_dsa13902 ? texR(id) : NULL;
    return t && t->levels > 0;
}
static void b_texParams(PxrTex id, int minF, int magF, int wrapS, int wrapT, int maxLevel, float aniso, float lodBias)
{
    if (dsaTex13902(id)) /* port 13902: the same settings, by name */
    {
        gl8502.glTextureParameteri(id, E_TEXTURE_MIN_FILTER, minF);
        gl8502.glTextureParameteri(id, E_TEXTURE_MAG_FILTER, magF);
        gl8502.glTextureParameteri(id, E_TEXTURE_WRAP_S, wrapS);
        gl8502.glTextureParameteri(id, E_TEXTURE_WRAP_T, wrapT);
        gl8502.glTextureParameteri(id, E_TEXTURE_MAX_LEVEL, maxLevel);
        if (aniso > 1.0f || s_maxAniso11740 > 1.0f)
            gl8502.glTextureParameterf(id, E_TEXTURE_MAX_ANISOTROPY, aniso > 1.0f ? aniso : 1.0f);
        if (lodBias != 0.0f)
            gl8502.glTextureParameterf(id, E_TEXTURE_LOD_BIAS, lodBias);
        return;
    }
    const GLenum target = bindWork(id);
    gl8502.glTexParameteri(target, E_TEXTURE_MIN_FILTER, minF);
    gl8502.glTexParameteri(target, E_TEXTURE_MAG_FILTER, magF);
    gl8502.glTexParameteri(target, E_TEXTURE_WRAP_S, wrapS);
    gl8502.glTexParameteri(target, E_TEXTURE_WRAP_T, wrapT);
    gl8502.glTexParameteri(target, E_TEXTURE_MAX_LEVEL, maxLevel);
    if (aniso > 1.0f || s_maxAniso11740 > 1.0f) /* port 11740: back to 1 too (TEXTURE FILTERING OFF after 16X) */
        gl8502.glTexParameterf(target, E_TEXTURE_MAX_ANISOTROPY, aniso > 1.0f ? aniso : 1.0f);
    if (lodBias != 0.0f)
        gl8502.glTexParameterf(target, E_TEXTURE_LOD_BIAS, lodBias);
}
static void b_texSwizzle(PxrTex id, const int rgba[4])
{
    if (dsaTex13902(id)) /* port 13902 */
    {
        gl8502.glTextureParameteriv(id, E_TEXTURE_SWIZZLE_RGBA, rgba);
        return;
    }
    const GLenum target = bindWork(id);
    gl8502.glTexParameteriv(target, E_TEXTURE_SWIZZLE_RGBA, rgba);
}
static void b_texMipmaps(PxrTex id)
{
    if (dsaTex13902(id)) /* port 13902 */
        gl8502.glGenerateTextureMipmap(id);
    else
        gl8502.glGenerateMipmap(bindWork(id));
}
static int b_texRead(PxrTex id, int level, int layer, int x, int y, int w, int h, void *out)
{
    const TexR8502 *t = texR(id);
    if (!t || !t->format || layer != 0)
        return 0;
    GLint internal;
    GLenum fmt, type;
    glFormatOf(t->format, &internal, &fmt, &type);
    const int lw = (t->w >> level) > 0 ? t->w >> level : 1, lh = (t->h >> level) > 0 ? t->h >> level : 1;
    const int bpp = pxrFormatBytes(t->format);
    const size_t layers = t->layers ? (size_t)t->layers : 1;
    uint8_t *all = (uint8_t *)malloc((size_t)lw * lh * bpp * layers);
    if (!all)
        return 0;
    gl8502.glPixelStorei(E_PACK_ALIGNMENT, 1);
    gl8502.glPixelStorei(E_PACK_ROW_LENGTH, 0);
    gl8502.glGetTexImage(bindWork(id), level, fmt, type, all);
    gl8502.glPixelStorei(E_PACK_ALIGNMENT, 4);
    for (int r = 0; r < h && y + r < lh; ++r)
        memcpy((uint8_t *)out + (size_t)r * w * bpp, all + ((size_t)(y + r) * lw + (size_t)x) * bpp, (size_t)w * bpp);
    free(all);
    return 1;
}
static void b_texCopyFromTarget(PxrTex id, int level, int layer, int dx, int dy, PxrTarget src, int sx, int sy, int w, int h)
{
    if (layer != 0)
        return;
    gl8502.glBindFramebuffer(E_READ_FRAMEBUFFER, src);
    K10510.fbo = K10510_UNKNOWN; /* (port 10510: read and draw differ now) */
    gl8502.glCopyTexSubImage2D(bindWork(id), level, dx, dy, sx, sy, w, h);
}
static void b_texCopy(PxrTex src, int srcLevel, int sx, int sy, int sLayer, PxrTex dst, int dstLevel, int dx, int dy, int dLayer, int w, int h,
                      int layers)
{
    if (!gl8502.glCopyImageSubData)
        return;
    gl8502.glCopyImageSubData(src, targetOfTex(src), srcLevel, sx, sy, sLayer, dst, targetOfTex(dst), dstLevel, dx, dy, dLayer, w, h, layers);
}
static void b_texDelete(PxrTex id)
{
    TexR8502 *t = texR(id);
    if (t)
        memset(t, 0, sizeof *t);
    gl8502.glDeleteTextures(1, &id);
    gone10510(K10510.tex2d, PXR_UNITS, id); /* (port 10510) */
    gone10510(K10510.texArr, PXR_UNITS, id);
}
static void b_texInfo(PxrTex id, int *format, int *w, int *h, int *layers, int *levels)
{
    const TexR8502 *t = texR(id);
    TexR8502 z;
    memset(&z, 0, sizeof z);
    if (!t)
        t = &z;
    if (format)
        *format = t->format;
    if (w)
        *w = t->w;
    if (h)
        *h = t->h;
    if (layers)
        *layers = t->layers;
    if (levels)
        *levels = t->levels;
}

/* ---------------------------------------------------------------- targets */
static PxrTarget b_targetCreate(void)
{
    GLuint id = 0;
    gl8502.glGenFramebuffers(1, &id);
    FboR8502 *f = fboR(id);
    if (f)
        f->color = f->depth = 0;
    return id;
}
static void b_targetAttach(PxrTarget id, PxrTex color, PxrTex depth)
{
    FboR8502 *f = fboR(id);
    if (!f)
        return;
    bindFbo10510(id); /* (port 10510) */
    if (color != PXR_KEEP)
    {
        f->color = color;
        gl8502.glFramebufferTexture2D(E_FRAMEBUFFER, E_COLOR_ATTACHMENT0, E_TEXTURE_2D, color, 0);
    }
    if (depth != PXR_KEEP)
    {
        f->depth = depth;
        const TexR8502 *t = texR(depth);
        gl8502.glFramebufferTexture2D(E_FRAMEBUFFER, t && t->format == PXR_DEPTH24 ? E_DEPTH_STENCIL_ATTACHMENT : E_DEPTH_ATTACHMENT,
                                      E_TEXTURE_2D, depth, 0);
    }
}
static void b_targetDelete(PxrTarget id)
{
    FboR8502 *f = fboR(id);
    if (f)
        f->color = f->depth = 0;
    gl8502.glDeleteFramebuffers(1, &id);
    if (K10510.fbo == id) /* (port 10510) */
        K10510.fbo = K10510_UNKNOWN;
}
static void b_targetInfo(PxrTarget id, int *w, int *h, int *colorFormat, int *hasDepth)
{
    *w = *h = *colorFormat = *hasDepth = 0;
    if (id == 0)
    {
        GLint vp[4] = {0, 0, 0, 0};
        *colorFormat = PXR_RGBA8;
        *hasDepth = 1;
        (void)vp;
        return;
    }
    const FboR8502 *f = fboR(id);
    if (!f)
        return;
    const TexR8502 *c = f->color ? texR(f->color) : NULL, *d = f->depth ? texR(f->depth) : NULL;
    if (c && c->format)
        *w = c->w, *h = c->h, *colorFormat = c->format;
    if (d && d->format)
    {
        *hasDepth = 1;
        if (!*w)
            *w = d->w, *h = d->h;
    }
}
static void applyState(const PxrState *s)
{
    /* port 10510: only what differs from what this backend set last (everything while not kept / not known) */
    const int all = !g_keep10510 || !K10510.stValid;
    const PxrState *k = &K10510.st;
#define CH(f) (all || k->f != s->f)
#define ONOFF(cap, on) ((on) ? gl8502.glEnable(cap) : gl8502.glDisable(cap))
    if (CH(blend))
        ONOFF(E_BLEND, s->blend);
    if (CH(depthTest))
        ONOFF(E_DEPTH_TEST, s->depthTest);
    if (CH(cull))
        ONOFF(E_CULL_FACE, s->cull);
    if (CH(scissorTest))
        ONOFF(E_SCISSOR_TEST, s->scissorTest);
    if (CH(polyOffset))
        ONOFF(E_POLYGON_OFFSET_FILL, s->polyOffset);
    if (all)
        gl8502.glDisable(E_STENCIL_TEST);
#undef ONOFF
    if (CH(src) || CH(dst) || CH(srcA) || CH(dstA))
        gl8502.glBlendFuncSeparate((GLenum)s->src, (GLenum)s->dst, (GLenum)s->srcA, (GLenum)s->dstA);
    if (CH(eq) || CH(eqA))
        gl8502.glBlendEquationSeparate((GLenum)s->eq, (GLenum)s->eqA);
    if (CH(depthFunc))
        gl8502.glDepthFunc((GLenum)s->depthFunc);
    if (CH(depthWrite))
        gl8502.glDepthMask(s->depthWrite ? 1 : 0);
    if (CH(cullFace))
        gl8502.glCullFace((GLenum)s->cullFace);
    if (CH(frontCW))
        gl8502.glFrontFace(s->frontCW ? E_CW : E_CCW);
    if (CH(colorMask))
        gl8502.glColorMask(s->colorMask & 1, (s->colorMask >> 1) & 1, (s->colorMask >> 2) & 1, (s->colorMask >> 3) & 1);
    if (all || memcmp(k->viewport, s->viewport, sizeof s->viewport) != 0)
        gl8502.glViewport(s->viewport[0], s->viewport[1], s->viewport[2], s->viewport[3]);
    if (all || memcmp(k->scissor, s->scissor, sizeof s->scissor) != 0)
        gl8502.glScissor(s->scissor[0], s->scissor[1], s->scissor[2], s->scissor[3]);
    if (CH(polyFactor) || CH(polyUnits))
        gl8502.glPolygonOffset(s->polyFactor, s->polyUnits);
#undef CH
    K10510.st = *s;
    K10510.stValid = 1;
}
static void b_clear(PxrTarget f, const PxrState *s, int color, const float rgba[4], int depth, float z)
{
    bindFbo10510(f);
    applyState(s);
    gl8502.glClearColor(rgba[0], rgba[1], rgba[2], rgba[3]);
    gl8502.glClearDepth(z);
    gl8502.glClear((color ? E_COLOR_BUFFER_BIT : 0) | (depth ? E_DEPTH_BUFFER_BIT : 0));
}
static void b_blit(PxrTarget src, PxrTarget dst, const int s[4], const int d[4], int color, int depth, int linear)
{
    gl8502.glBindFramebuffer(E_READ_FRAMEBUFFER, src);
    gl8502.glBindFramebuffer(E_DRAW_FRAMEBUFFER, dst);
    gl8502.glDisable(E_SCISSOR_TEST);
    gl8502.glColorMask(1, 1, 1, 1);
    gl8502.glDepthMask(1);
    K10510.fbo = K10510_UNKNOWN, K10510.stValid = 0; /* (port 10510: set again at the next draw) */
    gl8502.glBlitFramebuffer(s[0], s[1], s[2], s[3], d[0], d[1], d[2], d[3], (color ? E_COLOR_BUFFER_BIT : 0) | (depth ? E_DEPTH_BUFFER_BIT : 0),
                             linear && !depth ? E_LINEAR : E_NEAREST);
}
static int b_readPixels(PxrTarget f, int x, int y, int w, int h, void *out)
{
    int tw, th, fmt, dep;
    b_targetInfo(f, &tw, &th, &fmt, &dep);
    if (!fmt)
        return 0;
    GLint internal;
    GLenum gf, type;
    glFormatOf(fmt, &internal, &gf, &type);
    gl8502.glBindFramebuffer(E_READ_FRAMEBUFFER, f);
    K10510.fbo = K10510_UNKNOWN; /* (port 10510) */
    gl8502.glPixelStorei(E_PACK_ALIGNMENT, 1);
    gl8502.glPixelStorei(E_PACK_ROW_LENGTH, 0);
    gl8502.glReadPixels(x, y, w, h, gf, type, out);
    gl8502.glPixelStorei(E_PACK_ALIGNMENT, 4);
    return 1;
}

/* port 10533 (12-19, OPENGL through the shared base: the GPU hangs (nvlddmkm 153) when the 3D comes up; 10531's
 * driver messages: "GL_INVALID_VALUE ... exceeds maximum supported number of combined texture image units" from that
 * moment): the base asks a uniform's value as its 4 raw bytes (Vulkan and DIRECTX 9 keep them so), but this backend read
 * every uniform with glGetUniformfv, which turns a whole number into a float: an int 1 came back as 1.0f, i.e.
 * 0x3F800000. librw_draw's copies between programs (8151's early program, the preview's program on librw: glGetUniformiv
 * then glUniform1iv for int / bool / sampler values) then set 1065353216 into samplers (the driver's error) and into int
 * uniforms such as light counts and switches (a shader loop that never ends: the GPU reset). Now whole-number uniforms
 * are read with glGetUniformiv / glGetUniformuiv, as OpenGL gave them before the base. OpenGL backend only. Log
 * "[gfx] port 10533" once. PS2X_10533_OFF=1: every value read as float, as before */
static int floatType10533(GLenum t)
{
    return t == 0x1406 /* FLOAT */ || (t >= 0x8B50 && t <= 0x8B52) /* FLOAT_VEC2-4 */ || (t >= 0x8B5A && t <= 0x8B5C) /* MAT2-4 */ ||
           (t >= 0x8B65 && t <= 0x8B6A) /* MAT2x3 .. MAT4x3 */ || t == 0x140A /* DOUBLE */;
}
static int on10533(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_10533_OFF");
        v = !(e && e[0] == '1') && gl8502.glGetUniformiv && gl8502.glGetUniformuiv;
        fprintf(stderr, "[gfx] port 10533: OpenGL: whole-number uniforms read back as whole numbers%s\n",
                v ? "" : " OFF (PS2X_10533_OFF=1 or no glGetUniformiv): read as float, as before");
    }
    return v;
}
static void forgetInts10533(ProgR8502 *p)
{
    if (!p)
        return;
    free(p->ints);
    p->ints = NULL;
    p->nInts = 0;
    p->intsMade = 0;
}
static void addInt10533(ProgR8502 *p, int loc, uint8_t kind, int *cap)
{
    if (loc < 0)
        return;
    if (p->nInts == *cap)
    {
        const int m = *cap ? *cap * 2 : 16;
        IntUni10533 *q = (IntUni10533 *)realloc(p->ints, (size_t)m * sizeof *q);
        if (!q)
            return;
        p->ints = q;
        *cap = m;
    }
    p->ints[p->nInts].loc = loc;
    p->ints[p->nInts].kind = kind;
    ++p->nInts;
}
static void makeInts10533(PxrProg id, ProgR8502 *p)
{
    GLint n = 0, cap = 0;
    p->intsMade = 1;
    gl8502.glGetProgramiv(id, 0x8B86 /* ACTIVE_UNIFORMS */, &n);
    for (GLint i = 0; i < n; ++i)
    {
        char name[256];
        GLint size = 0;
        GLenum t = 0;
        name[0] = 0;
        gl8502.glGetActiveUniform(id, (GLuint)i, (GLsizei)sizeof name, NULL, &size, &t, name);
        if (floatType10533(t) || !name[0])
            continue;
        const uint8_t kind = (t == 0x1405 /* UNSIGNED_INT */ || (t >= 0x8DC6 && t <= 0x8DC8) /* UINT_VEC2-4 */) ? 2 : 1;
        char *br = strchr(name, '[');
        if (size <= 1 || !br)
        {
            addInt10533(p, gl8502.glGetUniformLocation(id, name), kind, &cap);
            continue;
        }
        *br = 0;
        for (GLint k = 0; k < size && k < 256; ++k)
        {
            char el[300];
            snprintf(el, sizeof el, "%s[%d]", name, (int)k);
            addInt10533(p, gl8502.glGetUniformLocation(id, el), kind, &cap);
        }
    }
}
/* ---------------------------------------------------------------- programs */
static PxrProg b_progCreate(void)
{
    const GLuint id = gl8502.glCreateProgram();
    ProgR8502 *p = progR(id);
    if (p)
    {
        free(p->log);
        p->log = NULL;
    }
    return id;
}
static char *logOf(GLuint obj, int program)
{
    GLint n = 0;
    if (program)
        gl8502.glGetProgramiv(obj, E_INFO_LOG_LENGTH, &n);
    if (n <= 1)
        n = 4096;
    char *s = (char *)calloc((size_t)n + 1, 1);
    if (!s)
        return NULL;
    (program ? gl8502.glGetProgramInfoLog : gl8502.glGetShaderInfoLog)(obj, n, NULL, s);
    return s;
}
static int b_progLink(PxrProg id, const char *vs, const char *fs, const char *const *names, const int *locs, int n)
{
    ProgR8502 *p = progR(id);
    if (!p)
        return 0;
    const GLuint v = gl8502.glCreateShader(E_VERTEX_SHADER), fr = gl8502.glCreateShader(E_FRAGMENT_SHADER);
    gl8502.glShaderSource(v, 1, &vs, NULL);
    gl8502.glShaderSource(fr, 1, &fs, NULL);
    gl8502.glCompileShader(v);
    gl8502.glCompileShader(fr);
    gl8502.glAttachShader(id, v);
    gl8502.glAttachShader(id, fr);
    for (int i = 0; i < n; ++i)
        gl8502.glBindAttribLocation(id, (GLuint)locs[i], names[i]);
    if (gl8502.glProgramParameteri && gl8502.glGetProgramBinary) /* (port 10510: its binary can be kept, 4438's disk cache) */
        gl8502.glProgramParameteri(id, 0x8257 /* PROGRAM_BINARY_RETRIEVABLE_HINT */, 1);
    gl8502.glLinkProgram(id);
    GLint ok = 0;
    gl8502.glGetProgramiv(id, E_LINK_STATUS, &ok);
    free(p->log);
    p->log = NULL;
    forgetInts10533(p); /* (port 10533) */
    if (!ok)
    {
        char *a = logOf(v, 0), *b = logOf(fr, 0), *c = logOf(id, 1);
        const size_t k = (a ? strlen(a) : 0) + (b ? strlen(b) : 0) + (c ? strlen(c) : 0) + 4;
        p->log = (char *)calloc(k, 1);
        if (p->log)
            snprintf(p->log, k, "%s\n%s\n%s", a ? a : "", b ? b : "", c ? c : "");
        free(a), free(b), free(c);
    }
    gl8502.glDetachShader(id, v);
    gl8502.glDetachShader(id, fr);
    gl8502.glDeleteShader(v);
    gl8502.glDeleteShader(fr);
    return ok != 0;
}
static const char *b_progLog(PxrProg id)
{
    const ProgR8502 *p = progR(id);
    return p && p->log ? p->log : "";
}
static int b_progUniformInfo(PxrProg id, int index, char *name, int max, int *size, uint32_t *type)
{
    GLint n = 0;
    gl8502.glGetProgramiv(id, 0x8B86 /* ACTIVE_UNIFORMS */, &n);
    if (index < 0 || index >= n)
        return 0;
    GLenum t = 0;
    gl8502.glGetActiveUniform(id, (GLuint)index, max, NULL, size, &t, name);
    *type = t;
    return 1;
}
static int b_progAttribInfo(PxrProg id, int index, char *name, int max, int *size, uint32_t *type)
{
    GLint n = 0;
    gl8502.glGetProgramiv(id, 0x8B89 /* ACTIVE_ATTRIBUTES */, &n);
    if (index < 0 || index >= n)
        return 0;
    GLenum t = 0;
    gl8502.glGetActiveAttrib(id, (GLuint)index, max, NULL, size, &t, name);
    *type = t;
    return 1;
}
static void b_progDelete(PxrProg id)
{
    ProgR8502 *p = progR(id);
    if (p)
    {
        free(p->log);
        p->log = NULL;
        forgetInts10533(p); /* (port 10533) */
    }
    gl8502.glDeleteProgram(id);
    if (K10510.prog == id) /* (port 10510) */
        K10510.prog = K10510_UNKNOWN;
}
static int b_uniformLocation(PxrProg id, const char *name) { return gl8502.glGetUniformLocation(id, name); }
static int b_attribLocation(PxrProg id, const char *name) { return gl8502.glGetAttribLocation(id, name); }
static void b_uniform(PxrProg id, int loc, int kind, int comps, int cols, int count, const void *v)
{
    useProg10510(id); /* (port 10510) */
    if (cols == 4 && comps == 4)
        gl8502.glUniformMatrix4fv(loc, count, 0, (const GLfloat *)v);
    else if (cols == 3 && comps == 3)
        gl8502.glUniformMatrix3fv(loc, count, 0, (const GLfloat *)v);
    else if (kind == PXR_INT)
    {
        void(GLE8502 * fn[4])(GLint, GLsizei, const GLint *) = {gl8502.glUniform1iv, gl8502.glUniform2iv, gl8502.glUniform3iv, gl8502.glUniform4iv};
        fn[(comps - 1) & 3](loc, count, (const GLint *)v);
    }
    else if (kind == PXR_UINT)
    {
        void(GLE8502 * fn[4])(GLint, GLsizei, const GLuint *) = {gl8502.glUniform1uiv, gl8502.glUniform2uiv, gl8502.glUniform3uiv, gl8502.glUniform4uiv};
        fn[(comps - 1) & 3](loc, count, (const GLuint *)v);
    }
    else
    {
        void(GLE8502 * fn[4])(GLint, GLsizei, const GLfloat *) = {gl8502.glUniform1fv, gl8502.glUniform2fv, gl8502.glUniform3fv, gl8502.glUniform4fv};
        fn[(comps - 1) & 3](loc, count, (const GLfloat *)v);
    }
}
static void b_getUniform(PxrProg id, int loc, void *out)
{
    ProgR8502 *p = on10533() ? progR(id) : NULL;
    if (p)
    {
        if (!p->intsMade)
            makeInts10533(id, p);
        for (int i = 0; i < p->nInts; ++i)
            if (p->ints[i].loc == loc)
            {
                if (p->ints[i].kind == 2)
                    gl8502.glGetUniformuiv(id, loc, (GLuint *)out);
                else
                    gl8502.glGetUniformiv(id, loc, (GLint *)out);
                return;
            }
    }
    gl8502.glGetUniformfv(id, loc, (GLfloat *)out);
}
static int b_blockIndex(PxrProg id, const char *name)
{
    const GLuint i = gl8502.glGetUniformBlockIndex(id, name);
    return i == 0xFFFFFFFFu ? -1 : (int)i;
}
static void b_blockBinding(PxrProg id, int index, int binding) { gl8502.glUniformBlockBinding(id, (GLuint)index, (GLuint)binding); }

/* ---------------------------------------------------------------- draws */
static void b_draw(PxrTarget f, const PxrState *s, const PxrDraw *d)
{
    if (!g_vao8502)
        gl8502.glGenVertexArrays(1, &g_vao8502);
    bindFbo10510(f);
    applyState(s);
    useProg10510(d->prog);
    if (!g_keep10510 || K10510.vao != g_vao8502)
    {
        gl8502.glBindVertexArray(g_vao8502);
        K10510.vao = g_vao8502;
    }
    for (int i = 0; i < PXR_ATTRIBS; ++i)
    {
        const PxrAttrib *a = &d->attribs[i];
        Attr10510 *k = &K10510.attr[i];
        if (a->buf)
        {
            if (g_keep10510 && k->on == 1 && k->buf == a->buf && k->offset == a->offset && k->stride == a->stride && k->type == a->type &&
                k->size == a->size && k->norm == a->norm)
                continue;
            arrayBuf10510(a->buf);
            gl8502.glVertexAttribPointer((GLuint)i, a->size, a->type, a->norm, (GLsizei)a->stride, (const void *)(uintptr_t)a->offset);
            if (!g_keep10510 || k->on != 1)
                gl8502.glEnableVertexAttribArray((GLuint)i);
            k->on = 1, k->buf = a->buf, k->offset = a->offset, k->stride = a->stride, k->type = a->type, k->size = a->size, k->norm = a->norm;
        }
        else
        {
            if (g_keep10510 && k->on == 0 && memcmp(k->value, a->value, sizeof a->value) == 0)
                continue;
            if (!g_keep10510 || k->on != 0)
                gl8502.glDisableVertexAttribArray((GLuint)i);
            gl8502.glVertexAttrib4fv((GLuint)i, a->value);
            k->on = 0, k->buf = 0;
            memcpy(k->value, a->value, sizeof a->value);
        }
    }
    for (int u = PXR_UNITS - 1; u >= 0; --u) /* (ends on unit 0, as OpenGL code expects to find it) */
    {
        bindTex10510((uint32_t)u, E_TEXTURE_2D, d->units ? d->units[u] : 0);
        bindTex10510((uint32_t)u, E_TEXTURE_2D_ARRAY, d->arrays ? d->arrays[u] : 0);
    }
    active10510(0);
    if (d->ubos)
        for (int k = 0; k < PXR_UBOS; ++k)
            if (d->ubos[k].buf)
            {
                PxrUbo *c = &K10510.ubo[k];
                if (g_keep10510 && c->buf == d->ubos[k].buf && c->offset == d->ubos[k].offset && c->size == d->ubos[k].size)
                    continue;
                if (d->ubos[k].size)
                    gl8502.glBindBufferRange(E_UNIFORM_BUFFER, (GLuint)k, d->ubos[k].buf, (GLintptr)d->ubos[k].offset, (GLsizeiptr)d->ubos[k].size);
                else
                    gl8502.glBindBufferBase(E_UNIFORM_BUFFER, (GLuint)k, d->ubos[k].buf);
                *c = d->ubos[k];
            }
    if (d->index)
    {
        if (!g_keep10510 || K10510.elem != d->index)
        {
            gl8502.glBindBuffer(E_ELEMENT_ARRAY_BUFFER, d->index);
            K10510.elem = d->index;
        }
        gl8502.glDrawElements(d->mode, (GLsizei)d->count, d->indexType, (const void *)(uintptr_t)d->indexOffset);
    }
    else
        gl8502.glDrawArrays(d->mode, (GLint)d->first, (GLsizei)d->count);
    if (!g_keep10510)
        gl8502.glBindVertexArray(0);
}
static void b_finish(void) { gl8502.glFinish(); }

/* ---------------------------------------------------------------- port 10510: queries, program binaries, names */
static uint32_t b_queryCreate(void)
{
    GLuint q = 0;
    gl8502.glGenQueries(1, &q);
    return q;
}
static void b_queryDelete(uint32_t q) { gl8502.glDeleteQueries(1, &q); }
static void b_queryBegin(uint32_t q) { gl8502.glBeginQuery(0x8914 /* SAMPLES_PASSED */, q); }
static void b_queryEnd(uint32_t q)
{
    (void)q;
    gl8502.glEndQuery(0x8914);
}
static void b_queryTimestamp(uint32_t q) { gl8502.glQueryCounter(q, 0x8E28 /* TIMESTAMP */); }
static int b_queryResult(uint32_t q, uint64_t *value)
{
    GLint ready = 0;
    if (!q)
        return -1;
    gl8502.glGetQueryObjectiv(q, 0x8867 /* QUERY_RESULT_AVAILABLE */, &ready);
    if (!ready)
        return 0;
    gl8502.glGetQueryObjectui64v(q, 0x8866 /* QUERY_RESULT */, value);
    return 1;
}
static int b_progBinary(PxrProg id, void *out, int max, uint32_t *format)
{
    GLint n = 0;
    gl8502.glGetProgramiv(id, 0x8741 /* PROGRAM_BINARY_LENGTH */, &n);
    if (!out || n <= 0)
        return n > 0 ? n : 0;
    GLsizei got = 0;
    GLenum f = 0;
    gl8502.glGetProgramBinary(id, max, &got, &f, out);
    if (format)
        *format = f;
    return got;
}
static int b_progLoadBinary(PxrProg id, uint32_t format, const void *data, int bytes)
{
    ProgR8502 *p = progR(id);
    if (p)
    {
        free(p->log);
        p->log = NULL;
        forgetInts10533(p); /* (port 10533) */
    }
    gl8502.glProgramBinary(id, format, data, bytes);
    GLint ok = 0;
    gl8502.glGetProgramiv(id, E_LINK_STATUS, &ok);
    return ok != 0;
}
static const char *b_driverString(uint32_t name) { return (const char *)gl8502.glGetString(name); }

static PxrBackend g_gl8502 = {
    "OpenGL", b_bufCreate, b_bufData, b_bufSubData, b_bufDelete, b_texCreate, b_texImage, b_texUpload, b_texParams,
    b_texSwizzle, b_texMipmaps, b_texRead, b_texCopyFromTarget, b_texCopy, b_texDelete, b_texInfo, b_targetCreate,
    b_targetAttach, b_targetDelete, b_targetInfo, b_clear, b_blit, b_readPixels, b_progCreate, b_progLink, b_progLog,
    b_progUniformInfo, b_progAttribInfo, b_progDelete, b_uniformLocation, b_attribLocation, b_uniform, b_getUniform,
    b_blockIndex, b_blockBinding, b_draw, b_finish, 0, 0.0f,
    /* (port 10510: filled in below when the driver has them) */
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};

const PxrBackend *pxrOpenGL(void *(*getProc)(const char *name))
{
    if (!getProc)
        return NULL;
    int missing = 0;
#define GL8502_LOAD(r, n, a)                                                                                            \
    {                                                                                                                   \
        void *p = getProc(#n);                                                                                          \
        memcpy(&gl8502.n, &p, sizeof p);                                                                                \
        if (!p && strcmp(#n, "glCopyImageSubData") != 0)                                                                \
        {                                                                                                               \
            fprintf(stderr, "[gfx] port 8502: OpenGL has no %s (the shared base's OpenGL side is off)\n", #n);          \
            ++missing;                                                                                                  \
        }                                                                                                               \
    }
    GL8502_FNS(GL8502_LOAD)
#undef GL8502_LOAD
    if (missing)
        return NULL;
#define GL10510_LOAD(r, n, a)                                                                                           \
    {                                                                                                                   \
        void *p = getProc(#n);                                                                                          \
        memcpy(&gl8502.n, &p, sizeof p);                                                                                \
    }
    GL10510_OPT(GL10510_LOAD)
#undef GL10510_LOAD
    const int q = gl8502.glGenQueries && gl8502.glDeleteQueries && gl8502.glBeginQuery && gl8502.glEndQuery && gl8502.glQueryCounter &&
                  gl8502.glGetQueryObjectiv && gl8502.glGetQueryObjectui64v;
    g_gl8502.queryCreate = q ? b_queryCreate : NULL;
    g_gl8502.queryDelete = q ? b_queryDelete : NULL;
    g_gl8502.queryBegin = q ? b_queryBegin : NULL;
    g_gl8502.queryEnd = q ? b_queryEnd : NULL;
    g_gl8502.queryTimestamp = q ? b_queryTimestamp : NULL;
    g_gl8502.queryResult = q ? b_queryResult : NULL;
    const int bin = gl8502.glProgramParameteri && gl8502.glGetProgramBinary && gl8502.glProgramBinary;
    g_gl8502.progBinary = bin ? b_progBinary : NULL;
    g_gl8502.progLoadBinary = bin ? b_progLoadBinary : NULL;
    g_gl8502.driverString = gl8502.glGetString ? b_driverString : NULL;
    { /* port 13902: OpenGL 4.5's direct calls, when the context really is 4.5 or newer and has them all */
        GLint major = 0, minor = 0;
        gl8502.glGetIntegerv(0x821B /* MAJOR_VERSION */, &major);
        gl8502.glGetIntegerv(0x821C /* MINOR_VERSION */, &minor);
        const int all = gl8502.glCreateBuffers && gl8502.glNamedBufferData && gl8502.glNamedBufferSubData && gl8502.glTextureSubImage2D &&
                        gl8502.glTextureSubImage3D && gl8502.glTextureParameteri && gl8502.glTextureParameterf && gl8502.glTextureParameteriv &&
                        gl8502.glGenerateTextureMipmap;
        const char *off = getenv("PS2X_13902_OFF");
        const int isOff = off && off[0] && off[0] != '0';
        g_dsa13902 = !isOff && all && (major > 4 || (major == 4 && minor >= 5));
        fprintf(stderr, "[gfx] port 13902: shared base on OpenGL %d.%d: OpenGL 4.5 direct calls %s\n", major, minor,
                g_dsa13902 ? "on (uploads and texture settings by name)"
                : isOff    ? "off (PS2X_13902_OFF=1)"
                           : "off (this context is older than 4.5 or lacks them): as before");
    }
    forget10510();
    GLint maxTex = 0;
    GLfloat aniso = 1.0f;
    gl8502.glGetIntegerv(E_MAX_TEXTURE_SIZE, &maxTex);
    gl8502.glGetFloatv(E_MAX_TEXTURE_MAX_ANISOTROPY, &aniso);
    g_gl8502.maxTextureSize = maxTex;
    g_gl8502.maxAnisotropy = aniso;
    s_maxAniso11740 = aniso; /* port 11740 */
    g_vao8502 = 0;
    return &g_gl8502;
}

/* port 10510: RENDERER OPENGL through the shared base (ps2x_render.h) */
static int g_on10510;
/* port 10531 (12-19, OPENGL through the shared base: the GPU hangs ~1 s after the 3D starts (Windows: nvlddmkm
 * 153, a GPU reset); Vulkan, on the same front end and game code, is fine, so it is in this OpenGL side). Two
 * measuring switches, both off unless asked:
 *   PS2X_10531_NOKEEP=1: every draw sets all of OpenGL's state again (10510's kept-state skipping off);
 *   PS2X_10531_GLDEBUG=1: the driver's own error / warning messages written to the log (synchronous, first 200) */
static int g_dbgN10531;
static void GLE8502 dbg10531(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const char *msg, const void *user)
{
    (void)source, (void)length, (void)user;
    if (severity == 0x826B /* NOTIFICATION */ || g_dbgN10531 >= 200)
        return;
    ++g_dbgN10531;
    fprintf(stderr, "[gfx] port 10531: OpenGL says (type 0x%x, id %u, severity 0x%x): %s\n", type, id, severity, msg ? msg : "");
    fflush(stderr);
}
static void debug10531(void *(*realProc)(const char *name))
{
    const char *e = getenv("PS2X_10531_GLDEBUG");
    if (!(e && e[0] == '1'))
        return;
    typedef void(GLE8502 * Cb)(GLenum, GLenum, GLuint, GLenum, GLsizei, const char *, const void *);
    typedef void(GLE8502 * SetCb)(Cb, const void *);
    typedef void(GLE8502 * En)(GLenum);
    SetCb set = (SetCb)realProc("glDebugMessageCallback");
    En en = (En)realProc("glEnable");
    if (!set || !en)
    {
        fprintf(stderr, "[gfx] port 10531: no glDebugMessageCallback on this driver: no OpenGL messages\n");
        return;
    }
    en(0x92E0 /* DEBUG_OUTPUT */);
    en(0x8242 /* DEBUG_OUTPUT_SYNCHRONOUS */);
    set(dbg10531, NULL);
    fprintf(stderr, "[gfx] port 10531: the driver's OpenGL messages go to the log (PS2X_10531_GLDEBUG=1)\n");
}
static int start10510(void *(*realProc)(const char *name), int port)
{
    const PxrBackend *b = pxrOpenGL(realProc);
    if (!b)
    {
        fprintf(stderr, "[gfx] port %d: the shared base's OpenGL side couldn't start: as before\n", port);
        return 0;
    }
    pxrUse(b);
    g_keep10510 = 1;
    {
        const char *nk = getenv("PS2X_10531_NOKEEP");
        if (nk && nk[0] == '1')
        {
            g_keep10510 = 0;
            fprintf(stderr, "[gfx] port 10531: every draw sets all of OpenGL's state again (PS2X_10531_NOKEEP=1)\n");
        }
    }
    debug10531(realProc);
    forget10510();
    g_on10510 = 1;
    fprintf(stderr, "[gfx] port %d: the game's drawing through the shared renderer base (universal calls; queries %s, program binaries %s)\n",
            port, b->queryCreate ? "yes" : "no", b->progBinary ? "yes" : "no");
    return 1;
}
int pxrGlBase10510(void *(*realProc)(const char *name))
{
    static int tried;
    if (tried)
        return g_on10510;
    tried = 1;
    const char *e = getenv("PS2X_10510_OFF");
    if (e && e[0] && e[0] != '0')
    {
        fprintf(stderr, "[gfx] port 10510: OpenGL straight to the driver (PS2X_10510_OFF=1)\n");
        return 0;
    }
    return start10510(realProc, 10510);
}
/* port 10511: RENDERER DIRECTX 9 (and VULKAN / DIRECTX 12 through SDL_GPU): the same, onto SDL_GPU's OpenGL layer
 * (ps2x_glgpu.cpp, DirectX 9 under it through ps2x_gpu9.cpp). A test switch for now (PS2X_10511_ON=1): it can't be run
 * in the cloud on DirectX 9 */
int pxrGpuBase10511(void *(*gpuProc)(const char *name))
{
    static int tried;
    if (tried)
        return g_on10510;
    tried = 1;
    const char *e = getenv("PS2X_10511_ON");
    if (!(e && e[0] && e[0] != '0'))
        return 0;
    return start10510(gpuProc, 10511);
}
int pxrGlBaseOn10510(void) { return g_on10510; }
/* port 10513: DIRECTX 9's own backend (ps2x_render_d3d9.cpp) started / stopped under the same front end */
void pxrGlBaseMark10513(int on) { g_on10510 = on; }
void pxrGlBaseDirty10510(void)
{
    if (g_on10510)
        forget10510();
}
