/* port 10500: the universal drawing calls (see ps2x_rcalls_10500.h). Each one is the OpenGL call the game's code made
 * before, found through the window's loader the first time it is used: the real driver's on OPENGL, SDL_GPU's OpenGL
 * layer on DIRECTX 9 / VULKAN-through-SDL_GPU, the shared renderer base's on native VULKAN. Plain C. */
#include "ps2x_rcalls_10500.h"
#include <stddef.h>

#if defined(_WIN32)
#define PXU_GL __stdcall
#else
#define PXU_GL
#endif

static void *(*s_getProc)(const char *name);

void pxuInit(void *(*getProc)(const char *name)) { s_getProc = getProc; }

static void *proc(const char *name) { return s_getProc ? s_getProc(name) : NULL; }

/* one function, found on its first use (as the game's code kept it in a static) */
#define PXU_FN(type, var, name)                                                                                       \
    static int var##Asked = 0;                                                                                         \
    static type var = NULL;                                                                                            \
    if (!var##Asked)                                                                                                   \
    {                                                                                                                  \
        var = (type)proc(name);                                                                                        \
        var##Asked = 1;                                                                                                \
    }

typedef const unsigned char *(PXU_GL *GetStringFn)(unsigned);
typedef void(PXU_GL *GetIntFn)(unsigned, int *);
typedef void(PXU_GL *GetBoolFn)(unsigned, unsigned char *);
typedef unsigned char(PXU_GL *IsEnabledFn)(unsigned);
typedef void(PXU_GL *CapFn)(unsigned);
typedef void(PXU_GL *OffsetFn)(float, float);
typedef void(PXU_GL *BindFn)(unsigned, unsigned);
typedef void(PXU_GL *BlitFn)(int, int, int, int, int, int, int, int, unsigned, unsigned);
typedef void(PXU_GL *ClearColorFn)(float, float, float, float);
typedef unsigned(PXU_GL *ErrorFn)(void);
typedef void(PXU_GL *ReadPixelsFn)(int, int, int, int, unsigned, unsigned, void *);
typedef void(PXU_GL *LevelParamFn)(unsigned, int, unsigned, int *);
typedef void(PXU_GL *VoidFn)(void);
typedef void(PXU_GL *GenFn)(int, unsigned *);
typedef void(PXU_GL *DelFn)(int, const unsigned *);
typedef void(PXU_GL *EndQueryFn)(unsigned);
typedef void(PXU_GL *QueryUiFn)(unsigned, unsigned, unsigned *);
typedef void(PXU_GL *QueryIFn)(unsigned, unsigned, int *);
typedef void(PXU_GL *QueryU64Fn)(unsigned, unsigned, unsigned long long *);

#define GL_QUERY_RESULT_ 0x8866u
#define GL_QUERY_RESULT_AVAILABLE_ 0x8867u
#define GL_TEXTURE_2D_ 0x0DE1u
#define GL_TEXTURE_INTERNAL_FORMAT_ 0x1003u
#define GL_TIMESTAMP_ 0x8E28u

const char *pxuString(unsigned name)
{
    PXU_FN(GetStringFn, fn, "glGetString");
    return fn ? (const char *)fn(name) : NULL;
}
void pxuGetInt(unsigned name, int *v)
{
    PXU_FN(GetIntFn, fn, "glGetIntegerv");
    if (fn)
        fn(name, v);
}
int pxuGetBool(unsigned name)
{
    PXU_FN(GetBoolFn, fn, "glGetBooleanv");
    unsigned char b = 0;
    if (fn)
        fn(name, &b);
    return b != 0;
}
int pxuIsEnabled(unsigned cap)
{
    PXU_FN(IsEnabledFn, fn, "glIsEnabled");
    return fn ? fn(cap) != 0 : 0;
}
void pxuEnable(unsigned cap, int on)
{
    PXU_FN(CapFn, en, "glEnable");
    PXU_FN(CapFn, dis, "glDisable");
    if (on && en)
        en(cap);
    else if (!on && dis)
        dis(cap);
}
void pxuDepthFunc(unsigned func)
{
    PXU_FN(CapFn, fn, "glDepthFunc");
    if (fn)
        fn(func);
}
void pxuPolygonOffset(float factor, float units)
{
    PXU_FN(OffsetFn, fn, "glPolygonOffset");
    if (fn)
        fn(factor, units);
}
void pxuBindFramebuffer(unsigned target, unsigned fbo)
{
    PXU_FN(BindFn, fn, "glBindFramebuffer");
    if (fn)
        fn(target, fbo);
}
void pxuBlit(int sx0, int sy0, int sx1, int sy1, int dx0, int dy0, int dx1, int dy1, unsigned mask, unsigned filter)
{
    PXU_FN(BlitFn, fn, "glBlitFramebuffer");
    if (fn)
        fn(sx0, sy0, sx1, sy1, dx0, dy0, dx1, dy1, mask, filter);
}
void pxuClear(unsigned mask)
{
    PXU_FN(CapFn, fn, "glClear");
    if (fn)
        fn(mask);
}
void pxuClearColor(float r, float g, float b, float a)
{
    PXU_FN(ClearColorFn, fn, "glClearColor");
    if (fn)
        fn(r, g, b, a);
}
unsigned pxuError(void)
{
    PXU_FN(ErrorFn, fn, "glGetError");
    return fn ? fn() : 0u;
}
void pxuReadPixels(int x, int y, int w, int h, unsigned format, unsigned type, void *out)
{
    PXU_FN(ReadPixelsFn, fn, "glReadPixels");
    if (fn)
        fn(x, y, w, h, format, type, out);
}
int pxuTexFormat(unsigned tex)
{
    PXU_FN(LevelParamFn, level, "glGetTexLevelParameteriv");
    PXU_FN(BindFn, bind, "glBindTexture");
    int f = 0;
    if (!level || !bind || !tex)
        return 0;
    bind(GL_TEXTURE_2D_, tex);
    level(GL_TEXTURE_2D_, 0, GL_TEXTURE_INTERNAL_FORMAT_, &f);
    bind(GL_TEXTURE_2D_, 0u);
    return f;
}
static VoidFn barrierFn(void)
{
    PXU_FN(VoidFn, fn, "glTextureBarrier");
    PXU_FN(VoidFn, nv, "glTextureBarrierNV");
    return fn ? fn : nv;
}
void pxuTextureBarrier(void)
{
    VoidFn fn = barrierFn();
    if (fn)
        fn();
}

/* ---- queries */
static GenFn genFn(void) { PXU_FN(GenFn, fn, "glGenQueries"); return fn; }
static DelFn delFn(void) { PXU_FN(DelFn, fn, "glDeleteQueries"); return fn; }
static BindFn beginFn(void) { PXU_FN(BindFn, fn, "glBeginQuery"); return fn; }
static EndQueryFn endFn(void) { PXU_FN(EndQueryFn, fn, "glEndQuery"); return fn; }
static BindFn counterFn(void) { PXU_FN(BindFn, fn, "glQueryCounter"); return fn; }
static QueryUiFn getUiFn(void) { PXU_FN(QueryUiFn, fn, "glGetQueryObjectuiv"); return fn; }
static QueryIFn getIFn(void) { PXU_FN(QueryIFn, fn, "glGetQueryObjectiv"); return fn; }
static QueryU64Fn getU64Fn(void) { PXU_FN(QueryU64Fn, fn, "glGetQueryObjectui64v"); return fn; }

void pxuQueryGen(int n, unsigned *ids)
{
    GenFn fn = genFn();
    if (fn)
        fn(n, ids);
}
void pxuQueryDelete(int n, const unsigned *ids)
{
    DelFn fn = delFn();
    if (fn)
        fn(n, ids);
}
void pxuQueryBegin(unsigned target, unsigned q)
{
    BindFn fn = beginFn();
    if (fn)
        fn(target, q);
}
void pxuQueryEnd(unsigned target)
{
    EndQueryFn fn = endFn();
    if (fn)
        fn(target);
}
void pxuQueryTimestamp(unsigned q)
{
    BindFn fn = counterFn();
    if (fn)
        fn(q, GL_TIMESTAMP_);
}
int pxuQueryReady(unsigned q)
{
    QueryUiFn fn = getUiFn();
    unsigned v = 0u;
    if (fn && q)
        fn(q, GL_QUERY_RESULT_AVAILABLE_, &v);
    return v != 0u;
}
int pxuQueryReadyInt(unsigned q)
{
    QueryIFn fn = getIFn();
    int v = 0;
    if (fn)
        fn(q, GL_QUERY_RESULT_AVAILABLE_, &v);
    return v != 0;
}
unsigned pxuQueryValue(unsigned q)
{
    QueryUiFn fn = getUiFn();
    unsigned v = 0u;
    if (fn && q)
        fn(q, GL_QUERY_RESULT_, &v);
    return v;
}
unsigned long long pxuQueryValue64(unsigned q)
{
    QueryU64Fn fn = getU64Fn();
    unsigned long long v = 0u;
    if (fn)
        fn(q, GL_QUERY_RESULT_, &v);
    return v;
}

int pxuCan(int what)
{
    int ok = 1;
    if (what & PXU_QUERIES)
        ok = ok && genFn() && beginFn() && endFn() && getUiFn() && delFn();
    if (what & PXU_TIMESTAMPS)
        ok = ok && genFn() && counterFn() && getU64Fn();
    if (what & PXU_TIMER_CHECK)
        ok = ok && getIFn();
    if (what & PXU_READ)
    {
        PXU_FN(ReadPixelsFn, fn, "glReadPixels");
        ok = ok && fn;
    }
    if (what & PXU_TEX_FORMAT)
    {
        PXU_FN(LevelParamFn, level, "glGetTexLevelParameteriv");
        PXU_FN(BindFn, bind, "glBindTexture");
        ok = ok && level && bind;
    }
    if (what & PXU_BARRIER)
        ok = ok && barrierFn();
    if (what & PXU_BLIT)
    {
        PXU_FN(BlitFn, fn, "glBlitFramebuffer");
        ok = ok && fn;
    }
    if (what & PXU_STATE)
    {
        PXU_FN(IsEnabledFn, is, "glIsEnabled");
        PXU_FN(GetIntFn, gi, "glGetIntegerv");
        PXU_FN(GetBoolFn, gb, "glGetBooleanv");
        PXU_FN(CapFn, en, "glEnable");
        PXU_FN(CapFn, dis, "glDisable");
        PXU_FN(CapFn, df, "glDepthFunc");
        PXU_FN(OffsetFn, po, "glPolygonOffset");
        ok = ok && is && gi && gb && en && dis && df && po;
    }
    if (what & PXU_TARGETS)
    {
        PXU_FN(BindFn, bf, "glBindFramebuffer");
        PXU_FN(CapFn, cl, "glClear");
        PXU_FN(ClearColorFn, cc, "glClearColor");
        PXU_FN(ErrorFn, er, "glGetError");
        ok = ok && bf && cl && cc && er;
    }
    if (what & PXU_STRINGS)
    {
        PXU_FN(GetStringFn, fn, "glGetString");
        ok = ok && fn;
    }
    return ok;
}
