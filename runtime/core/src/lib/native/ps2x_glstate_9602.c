/* port 9602: see ps2x_glstate_9602.h */
#include "ps2x_glstate_9602.h"
#include "src/gl/glad/glad.h" /* (librw's renamed loader: rwglad_gl* pointers, used by every OpenGL caller) */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_MSC_VER)
#define TLS9602 __declspec(thread)
#else
#define TLS9602 __thread
#endif

enum
{
    kUnits9602 = 16
};
enum /* what is known (bits) */
{
    kBlend = 1u << 0,
    kDepth = 1u << 1,
    kCull = 1u << 2,
    kStencil = 1u << 3,
    kScissor = 1u << 4,
    kFunc = 1u << 5,
    kEq = 1u << 6,
    kMask = 1u << 7,
    kDFunc = 1u << 8,
    kColour = 1u << 9,
    kCullMode = 1u << 10,
    kFront = 1u << 11,
    kProgram = 1u << 12,
    kActive = 1u << 13,
    kArray = 1u << 14,
    kVao = 1u << 15,
    kAll = (1u << 16) - 1u
};

typedef struct
{
    unsigned known, epoch, unitKnown;
    Ps2xGl9602 v;
    int unit[kUnits9602];
} Shadow9602;

static TLS9602 Shadow9602 t_s;
static volatile unsigned s_epoch9602 = 1u;
static int s_state9602 = -1; /* -1 not read yet, 0 off, 1 on */
static int s_installed9602 = 0;
static unsigned long long s_asks9602 = 0u, s_checks9602 = 0u, s_kept9602 = 0u;

int ps2xGl9602On(void)
{
    if (s_state9602 < 0)
    {
        const char *e = getenv("PS2X_9602_OFF");
        s_state9602 = (e && e[0] == '1') ? 0 : 1;
        fprintf(stderr, "[librw draw] port 9602: %s\n",
                s_state9602 ? "OpenGL state kept as it is set, not asked of the driver at each host draw (PS2X_9602_OFF=1: asked)"
                            : "off (PS2X_9602_OFF=1): OpenGL state asked of the driver as before");
    }
    return s_state9602 == 1;
}

static Shadow9602 *me9602(void)
{
    if (t_s.epoch != s_epoch9602)
    {
        t_s.known = 0u;
        t_s.unitKnown = 0u;
        t_s.epoch = s_epoch9602;
    }
    return &t_s;
}

/* ---- the wrapped functions: the real ones, and ours (record, then call) ---- */
static PFNGLENABLEPROC r_Enable;
static PFNGLDISABLEPROC r_Disable;
static PFNGLENABLEIPROC r_Enablei;
static PFNGLDISABLEIPROC r_Disablei;
static PFNGLBLENDFUNCPROC r_BlendFunc;
static PFNGLBLENDFUNCSEPARATEPROC r_BlendFuncSeparate;
static PFNGLBLENDEQUATIONPROC r_BlendEquation;
static PFNGLBLENDEQUATIONSEPARATEPROC r_BlendEquationSeparate;
static PFNGLDEPTHMASKPROC r_DepthMask;
static PFNGLDEPTHFUNCPROC r_DepthFunc;
static PFNGLCOLORMASKPROC r_ColorMask;
static PFNGLCOLORMASKIPROC r_ColorMaski;
static PFNGLCULLFACEPROC r_CullFace;
static PFNGLFRONTFACEPROC r_FrontFace;
static PFNGLUSEPROGRAMPROC r_UseProgram;
static PFNGLACTIVETEXTUREPROC r_ActiveTexture;
static PFNGLBINDTEXTUREPROC r_BindTexture;
static PFNGLBINDBUFFERPROC r_BindBuffer;
static PFNGLBINDVERTEXARRAYPROC r_BindVertexArray;
static PFNGLDELETETEXTURESPROC r_DeleteTextures;
static PFNGLDELETEBUFFERSPROC r_DeleteBuffers;
static PFNGLDELETEVERTEXARRAYSPROC r_DeleteVertexArrays;

static void capSet9602(GLenum cap, unsigned char on)
{
    Shadow9602 *s = me9602();
    switch (cap)
    {
    case GL_BLEND: s->v.blend = on; s->known |= kBlend; break;
    case GL_DEPTH_TEST: s->v.depthTest = on; s->known |= kDepth; break;
    case GL_CULL_FACE: s->v.cull = on; s->known |= kCull; break;
    case GL_STENCIL_TEST: s->v.stencil = on; s->known |= kStencil; break;
    case GL_SCISSOR_TEST: s->v.scissor = on; s->known |= kScissor; break;
    default: break;
    }
}
static void APIENTRY w_Enable(GLenum cap) { capSet9602(cap, 1u); r_Enable(cap); }
static void APIENTRY w_Disable(GLenum cap) { capSet9602(cap, 0u); r_Disable(cap); }
static void APIENTRY w_Enablei(GLenum cap, GLuint i)
{
    if (i == 0u)
        capSet9602(cap, 1u); /* (glIsEnabled answers for draw buffer / viewport 0) */
    r_Enablei(cap, i);
}
static void APIENTRY w_Disablei(GLenum cap, GLuint i)
{
    if (i == 0u)
        capSet9602(cap, 0u);
    r_Disablei(cap, i);
}
static void APIENTRY w_BlendFunc(GLenum s, GLenum d)
{
    Shadow9602 *m = me9602();
    m->v.srcRgb = m->v.srcA = (int)s;
    m->v.dstRgb = m->v.dstA = (int)d;
    m->known |= kFunc;
    r_BlendFunc(s, d);
}
static void APIENTRY w_BlendFuncSeparate(GLenum s, GLenum d, GLenum sa, GLenum da)
{
    Shadow9602 *m = me9602();
    m->v.srcRgb = (int)s;
    m->v.dstRgb = (int)d;
    m->v.srcA = (int)sa;
    m->v.dstA = (int)da;
    m->known |= kFunc;
    r_BlendFuncSeparate(s, d, sa, da);
}
static void APIENTRY w_BlendEquation(GLenum e)
{
    Shadow9602 *m = me9602();
    m->v.eqRgb = m->v.eqA = (int)e;
    m->known |= kEq;
    r_BlendEquation(e);
}
static void APIENTRY w_BlendEquationSeparate(GLenum e, GLenum ea)
{
    Shadow9602 *m = me9602();
    m->v.eqRgb = (int)e;
    m->v.eqA = (int)ea;
    m->known |= kEq;
    r_BlendEquationSeparate(e, ea);
}
static void APIENTRY w_DepthMask(GLboolean f)
{
    Shadow9602 *m = me9602();
    m->v.depthMask = f ? 1u : 0u;
    m->known |= kMask;
    r_DepthMask(f);
}
static void APIENTRY w_DepthFunc(GLenum f)
{
    Shadow9602 *m = me9602();
    m->v.depthFunc = (int)f;
    m->known |= kDFunc;
    r_DepthFunc(f);
}
static void APIENTRY w_ColorMask(GLboolean r, GLboolean g, GLboolean b, GLboolean a)
{
    Shadow9602 *m = me9602();
    m->v.colorMask[0] = r ? 1u : 0u;
    m->v.colorMask[1] = g ? 1u : 0u;
    m->v.colorMask[2] = b ? 1u : 0u;
    m->v.colorMask[3] = a ? 1u : 0u;
    m->known |= kColour;
    r_ColorMask(r, g, b, a);
}
static void APIENTRY w_ColorMaski(GLuint i, GLboolean r, GLboolean g, GLboolean b, GLboolean a)
{
    if (i == 0u)
    {
        Shadow9602 *m = me9602();
        m->v.colorMask[0] = r ? 1u : 0u;
        m->v.colorMask[1] = g ? 1u : 0u;
        m->v.colorMask[2] = b ? 1u : 0u;
        m->v.colorMask[3] = a ? 1u : 0u;
        m->known |= kColour;
    }
    r_ColorMaski(i, r, g, b, a);
}
static void APIENTRY w_CullFace(GLenum f)
{
    Shadow9602 *m = me9602();
    m->v.cullMode = (int)f;
    m->known |= kCullMode;
    r_CullFace(f);
}
static void APIENTRY w_FrontFace(GLenum f)
{
    Shadow9602 *m = me9602();
    m->v.frontFace = (int)f;
    m->known |= kFront;
    r_FrontFace(f);
}
static void APIENTRY w_UseProgram(GLuint p)
{
    Shadow9602 *m = me9602();
    m->v.program = (int)p;
    m->known |= kProgram;
    r_UseProgram(p);
}
static void APIENTRY w_ActiveTexture(GLenum t)
{
    Shadow9602 *m = me9602();
    m->v.activeTex = (int)t;
    m->known |= kActive;
    r_ActiveTexture(t);
}
static void APIENTRY w_BindTexture(GLenum target, GLuint tex)
{
    if (target == GL_TEXTURE_2D)
    {
        Shadow9602 *m = me9602();
        const int u = (int)m->v.activeTex - (int)GL_TEXTURE0;
        if ((m->known & kActive) && u >= 0 && u < kUnits9602)
        {
            m->unit[u] = (int)tex;
            m->unitKnown |= 1u << u;
        }
        else if (!(m->known & kActive))
            m->unitKnown = 0u; /* (which unit: not known) */
    }
    r_BindTexture(target, tex);
}
static void APIENTRY w_BindBuffer(GLenum target, GLuint b)
{
    if (target == GL_ARRAY_BUFFER)
    {
        Shadow9602 *m = me9602();
        m->v.arrayBuf = (int)b;
        m->known |= kArray;
    }
    r_BindBuffer(target, b);
}
static void APIENTRY w_BindVertexArray(GLuint a)
{
    Shadow9602 *m = me9602();
    m->v.vao = (int)a;
    m->known |= kVao;
    r_BindVertexArray(a);
}
static void APIENTRY w_DeleteTextures(GLsizei n, const GLuint *ids)
{
    /* a texture deleted while bound: every unit of this context it was bound to goes back to 0 */
    Shadow9602 *m = me9602();
    GLsizei i;
    int u;
    for (i = 0; ids && i < n; ++i)
        for (u = 0; u < kUnits9602; ++u)
            if ((m->unitKnown & (1u << u)) && ids[i] != 0u && m->unit[u] == (int)ids[i])
                m->unit[u] = 0;
    r_DeleteTextures(n, ids);
}
static void APIENTRY w_DeleteBuffers(GLsizei n, const GLuint *ids)
{
    Shadow9602 *m = me9602();
    GLsizei i;
    for (i = 0; ids && i < n; ++i)
        if ((m->known & kArray) && ids[i] != 0u && m->v.arrayBuf == (int)ids[i])
            m->v.arrayBuf = 0;
    r_DeleteBuffers(n, ids);
}
static void APIENTRY w_DeleteVertexArrays(GLsizei n, const GLuint *ids)
{
    Shadow9602 *m = me9602();
    GLsizei i;
    for (i = 0; ids && i < n; ++i)
        if ((m->known & kVao) && ids[i] != 0u && m->v.vao == (int)ids[i])
            m->v.vao = 0;
    r_DeleteVertexArrays(n, ids);
}

/* one table: the loader's pointer, our real copy, our wrapper, the name glw::proc is asked by */
#define ROW9602(N) {(void **)&rwglad_gl##N, (void **)&r_##N, (void *)w_##N, "gl" #N}
static const struct
{
    void **slot;
    void **real;
    void *wrap;
    const char *name;
} kRows9602[] = {
    ROW9602(Enable),       ROW9602(Disable),          ROW9602(Enablei),           ROW9602(Disablei),
    ROW9602(BlendFunc),    ROW9602(BlendFuncSeparate), ROW9602(BlendEquation),    ROW9602(BlendEquationSeparate),
    ROW9602(DepthMask),    ROW9602(DepthFunc),        ROW9602(ColorMask),         ROW9602(ColorMaski),
    ROW9602(CullFace),     ROW9602(FrontFace),        ROW9602(UseProgram),        ROW9602(ActiveTexture),
    ROW9602(BindTexture),  ROW9602(BindBuffer),       ROW9602(BindVertexArray),   ROW9602(DeleteTextures),
    ROW9602(DeleteBuffers), ROW9602(DeleteVertexArrays),
};
#define ROWS9602 (sizeof kRows9602 / sizeof kRows9602[0])

/* (re)wraps every loader pointer that isn't ours (a load put the real one back): all values unknown again */
static int wrapAll9602(void)
{
    size_t i;
    int changed = 0;
    for (i = 0; i < ROWS9602; ++i)
    {
        if (*kRows9602[i].slot == kRows9602[i].wrap)
            continue;
        if (*kRows9602[i].slot == NULL)
            return 0; /* (not loaded: not a full OpenGL context) */
        *kRows9602[i].real = *kRows9602[i].slot;
        *kRows9602[i].slot = kRows9602[i].wrap;
        changed = 1;
    }
    if (changed)
        ++s_epoch9602;
    return 1;
}

void ps2xGl9602Install(void)
{
    if (!ps2xGl9602On() || s_state9602 != 1)
        return;
    s_installed9602 = wrapAll9602();
    ++s_epoch9602;
    fprintf(stderr, "[librw draw] port 9602: %s\n",
            s_installed9602 ? "the OpenGL state functions are wrapped (values kept per thread)"
                            : "OpenGL not fully loaded: not wrapped (state asked as before)");
}

void *ps2xGl9602Proc(const char *name)
{
    size_t i;
    if (!s_installed9602 || s_state9602 != 1 || !name)
        return NULL;
    for (i = 0; i < ROWS9602; ++i)
        if (strcmp(name, kRows9602[i].name) == 0)
            return *kRows9602[i].real ? kRows9602[i].wrap : NULL;
    return NULL;
}

void ps2xGl9602Forget(void)
{
    t_s.known = 0u;
    t_s.unitKnown = 0u;
}

int ps2xGl9602Get(Ps2xGl9602 *out)
{
    Shadow9602 *s;
    int u;
    if (!s_installed9602 || s_state9602 != 1)
        return -1;
    if (!wrapAll9602()) /* (a reload put the real pointers back: wrapped again, values unknown) */
        return -1;
    ++s_asks9602;
    s = me9602();
    if ((s->known & kAll) != kAll || (s->unitKnown & 0xFu) != 0xFu)
        return 0;
    *out = s->v;
    for (u = 0; u < 4; ++u)
        out->units[u] = s->unit[u];
    ++s_kept9602;
    return 1;
}

int ps2xGl9602Verify(void)
{
    if (s_kept9602 <= 3000u)
        return 1;
    return (s_kept9602 & 255u) == 0u;
}

void ps2xGl9602Put(const Ps2xGl9602 *in)
{
    Shadow9602 *s;
    int u;
    if (!s_installed9602 || s_state9602 != 1 || !in)
        return;
    s = me9602();
    s->v = *in;
    s->known = kAll;
    for (u = 0; u < 4; ++u)
    {
        s->unit[u] = in->units[u];
        s->unitKnown |= 1u << u;
    }
}

int ps2xGl9602Compare(const Ps2xGl9602 *k, const Ps2xGl9602 *a)
{
    char diff[400];
    int n = 0, u;
#define CMP9602(F)                                                                                                     \
    if (k->F != a->F && n < (int)sizeof diff - 48)                                                                     \
        n += snprintf(diff + n, sizeof diff - (size_t)n, " " #F " kept %d driver %d;", (int)k->F, (int)a->F);
    ++s_checks9602;
    CMP9602(blend) CMP9602(depthTest) CMP9602(cull) CMP9602(stencil) CMP9602(scissor) CMP9602(depthMask)
    CMP9602(colorMask[0]) CMP9602(colorMask[1]) CMP9602(colorMask[2]) CMP9602(colorMask[3]) CMP9602(depthFunc)
    CMP9602(cullMode) CMP9602(frontFace) CMP9602(program) CMP9602(activeTex) CMP9602(arrayBuf) CMP9602(vao)
    CMP9602(srcRgb) CMP9602(dstRgb) CMP9602(srcA) CMP9602(dstA) CMP9602(eqRgb) CMP9602(eqA)
    for (u = 0; u < 4; ++u)
        if (k->units[u] != a->units[u] && n < (int)sizeof diff - 48)
            n += snprintf(diff + n, sizeof diff - (size_t)n, " unit %d kept %d driver %d;", u, k->units[u], a->units[u]);
#undef CMP9602
    if (n == 0)
    {
        if (s_checks9602 == 3000u)
            fprintf(stderr, "[librw draw] port 9602: 3000 checks against the driver, all the same (checked 1 in 256 from now)\n");
        return 1;
    }
    fprintf(stderr, "[librw draw] port 9602: kept OpenGL state differs from the driver's (check %llu):%s -> off for this run (asked as before)\n",
            s_checks9602, diff);
    s_state9602 = 0;
    return 0;
}
