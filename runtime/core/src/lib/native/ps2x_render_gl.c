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
    X(void, glTexSubImage3D, (GLenum, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLenum, const void *)) \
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

static struct
{
#define GL8502_DECL(r, n, a) r(GLE8502 *n) a;
    GL8502_FNS(GL8502_DECL)
#undef GL8502_DECL
} gl8502;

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
    char *log;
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
    gl8502.glActiveTexture(E_TEXTURE0);
    gl8502.glBindTexture(target, id);
    return target;
}

/* ---------------------------------------------------------------- buffers */
static PxrBuf b_bufCreate(void)
{
    GLuint id = 0;
    gl8502.glGenBuffers(1, &id);
    return id;
}
static void b_bufData(PxrBuf b, size_t bytes, const void *data)
{
    gl8502.glBindBuffer(E_COPY_WRITE_BUFFER, b);
    if (data)
        gl8502.glBufferData(E_COPY_WRITE_BUFFER, (GLsizeiptr)bytes, data, E_DYNAMIC_DRAW);
    else
    {
        void *z = calloc(bytes ? bytes : 1, 1);
        gl8502.glBufferData(E_COPY_WRITE_BUFFER, (GLsizeiptr)bytes, z, E_DYNAMIC_DRAW);
        free(z);
    }
}
static void b_bufSubData(PxrBuf b, size_t offset, size_t bytes, const void *data)
{
    gl8502.glBindBuffer(E_COPY_WRITE_BUFFER, b);
    gl8502.glBufferSubData(E_COPY_WRITE_BUFFER, (GLintptr)offset, (GLsizeiptr)bytes, data);
}
static void b_bufDelete(PxrBuf b) { gl8502.glDeleteBuffers(1, &b); }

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
    const GLenum target = bindWork(id);
    gl8502.glPixelStorei(E_UNPACK_ALIGNMENT, 1);
    gl8502.glPixelStorei(E_UNPACK_ROW_LENGTH, 0);
    if (t->layers)
        gl8502.glTexSubImage3D(target, level, x, y, layer, w, h, 1, fmt, type, pixels);
    else
        gl8502.glTexSubImage2D(target, level, x, y, w, h, fmt, type, pixels);
    gl8502.glPixelStorei(E_UNPACK_ALIGNMENT, 4);
}
static void b_texParams(PxrTex id, int minF, int magF, int wrapS, int wrapT, int maxLevel, float aniso, float lodBias)
{
    const GLenum target = bindWork(id);
    gl8502.glTexParameteri(target, E_TEXTURE_MIN_FILTER, minF);
    gl8502.glTexParameteri(target, E_TEXTURE_MAG_FILTER, magF);
    gl8502.glTexParameteri(target, E_TEXTURE_WRAP_S, wrapS);
    gl8502.glTexParameteri(target, E_TEXTURE_WRAP_T, wrapT);
    gl8502.glTexParameteri(target, E_TEXTURE_MAX_LEVEL, maxLevel);
    if (aniso > 1.0f)
        gl8502.glTexParameterf(target, E_TEXTURE_MAX_ANISOTROPY, aniso);
    if (lodBias != 0.0f)
        gl8502.glTexParameterf(target, E_TEXTURE_LOD_BIAS, lodBias);
}
static void b_texSwizzle(PxrTex id, const int rgba[4])
{
    const GLenum target = bindWork(id);
    gl8502.glTexParameteriv(target, E_TEXTURE_SWIZZLE_RGBA, rgba);
}
static void b_texMipmaps(PxrTex id) { gl8502.glGenerateMipmap(bindWork(id)); }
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
    gl8502.glBindFramebuffer(E_FRAMEBUFFER, id);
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
#define ONOFF(cap, on) ((on) ? gl8502.glEnable(cap) : gl8502.glDisable(cap))
    ONOFF(E_BLEND, s->blend);
    ONOFF(E_DEPTH_TEST, s->depthTest);
    ONOFF(E_CULL_FACE, s->cull);
    ONOFF(E_SCISSOR_TEST, s->scissorTest);
    ONOFF(E_POLYGON_OFFSET_FILL, s->polyOffset);
    gl8502.glDisable(E_STENCIL_TEST);
#undef ONOFF
    gl8502.glBlendFuncSeparate((GLenum)s->src, (GLenum)s->dst, (GLenum)s->srcA, (GLenum)s->dstA);
    gl8502.glBlendEquationSeparate((GLenum)s->eq, (GLenum)s->eqA);
    gl8502.glDepthFunc((GLenum)s->depthFunc);
    gl8502.glDepthMask(s->depthWrite ? 1 : 0);
    gl8502.glCullFace((GLenum)s->cullFace);
    gl8502.glFrontFace(s->frontCW ? E_CW : E_CCW);
    gl8502.glColorMask(s->colorMask & 1, (s->colorMask >> 1) & 1, (s->colorMask >> 2) & 1, (s->colorMask >> 3) & 1);
    gl8502.glViewport(s->viewport[0], s->viewport[1], s->viewport[2], s->viewport[3]);
    gl8502.glScissor(s->scissor[0], s->scissor[1], s->scissor[2], s->scissor[3]);
    gl8502.glPolygonOffset(s->polyFactor, s->polyUnits);
}
static void b_clear(PxrTarget f, const PxrState *s, int color, const float rgba[4], int depth, float z)
{
    gl8502.glBindFramebuffer(E_FRAMEBUFFER, f);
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
    gl8502.glPixelStorei(E_PACK_ALIGNMENT, 1);
    gl8502.glPixelStorei(E_PACK_ROW_LENGTH, 0);
    gl8502.glReadPixels(x, y, w, h, gf, type, out);
    gl8502.glPixelStorei(E_PACK_ALIGNMENT, 4);
    return 1;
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
    gl8502.glLinkProgram(id);
    GLint ok = 0;
    gl8502.glGetProgramiv(id, E_LINK_STATUS, &ok);
    free(p->log);
    p->log = NULL;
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
    }
    gl8502.glDeleteProgram(id);
}
static int b_uniformLocation(PxrProg id, const char *name) { return gl8502.glGetUniformLocation(id, name); }
static int b_attribLocation(PxrProg id, const char *name) { return gl8502.glGetAttribLocation(id, name); }
static void b_uniform(PxrProg id, int loc, int kind, int comps, int cols, int count, const void *v)
{
    gl8502.glUseProgram(id);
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
static void b_getUniform(PxrProg id, int loc, void *out) { gl8502.glGetUniformfv(id, loc, (GLfloat *)out); }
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
    gl8502.glBindFramebuffer(E_FRAMEBUFFER, f);
    applyState(s);
    gl8502.glUseProgram(d->prog);
    gl8502.glBindVertexArray(g_vao8502);
    for (int i = 0; i < PXR_ATTRIBS; ++i)
    {
        const PxrAttrib *a = &d->attribs[i];
        if (a->buf)
        {
            gl8502.glBindBuffer(E_ARRAY_BUFFER, a->buf);
            gl8502.glVertexAttribPointer((GLuint)i, a->size, a->type, a->norm, (GLsizei)a->stride, (const void *)(uintptr_t)a->offset);
            gl8502.glEnableVertexAttribArray((GLuint)i);
        }
        else
        {
            gl8502.glDisableVertexAttribArray((GLuint)i);
            gl8502.glVertexAttrib4fv((GLuint)i, a->value);
        }
    }
    for (int u = PXR_UNITS - 1; u >= 0; --u) /* (ends on unit 0, as OpenGL code expects to find it) */
    {
        gl8502.glActiveTexture(E_TEXTURE0 + (GLenum)u);
        gl8502.glBindTexture(E_TEXTURE_2D, d->units ? d->units[u] : 0);
        gl8502.glBindTexture(E_TEXTURE_2D_ARRAY, d->arrays ? d->arrays[u] : 0);
    }
    if (d->ubos)
        for (int k = 0; k < PXR_UBOS; ++k)
            if (d->ubos[k].buf)
            {
                if (d->ubos[k].size)
                    gl8502.glBindBufferRange(E_UNIFORM_BUFFER, (GLuint)k, d->ubos[k].buf, (GLintptr)d->ubos[k].offset, (GLsizeiptr)d->ubos[k].size);
                else
                    gl8502.glBindBufferBase(E_UNIFORM_BUFFER, (GLuint)k, d->ubos[k].buf);
            }
    if (d->index)
    {
        gl8502.glBindBuffer(E_ELEMENT_ARRAY_BUFFER, d->index);
        gl8502.glDrawElements(d->mode, (GLsizei)d->count, d->indexType, (const void *)(uintptr_t)d->indexOffset);
    }
    else
        gl8502.glDrawArrays(d->mode, (GLint)d->first, (GLsizei)d->count);
    gl8502.glBindVertexArray(0);
}
static void b_finish(void) { gl8502.glFinish(); }

static PxrBackend g_gl8502 = {
    "OpenGL", b_bufCreate, b_bufData, b_bufSubData, b_bufDelete, b_texCreate, b_texImage, b_texUpload, b_texParams,
    b_texSwizzle, b_texMipmaps, b_texRead, b_texCopyFromTarget, b_texCopy, b_texDelete, b_texInfo, b_targetCreate,
    b_targetAttach, b_targetDelete, b_targetInfo, b_clear, b_blit, b_readPixels, b_progCreate, b_progLink, b_progLog,
    b_progUniformInfo, b_progAttribInfo, b_progDelete, b_uniformLocation, b_attribLocation, b_uniform, b_getUniform,
    b_blockIndex, b_blockBinding, b_draw, b_finish, 0, 0.0f};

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
    GLint maxTex = 0;
    GLfloat aniso = 1.0f;
    gl8502.glGetIntegerv(E_MAX_TEXTURE_SIZE, &maxTex);
    gl8502.glGetFloatv(E_MAX_TEXTURE_MAX_ANISOTROPY, &aniso);
    g_gl8502.maxTextureSize = maxTex;
    g_gl8502.maxAnisotropy = aniso;
    g_vao8502 = 0;
    return &g_gl8502;
}
