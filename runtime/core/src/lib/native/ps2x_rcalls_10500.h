/* port 10500 (12-18, 1:08 AM CT: "make it a rule for the backend to not make calls to a specific renderer
 * unless we have to. Like the texture arrays"; 1:09 AM CT: "take our knowledge from the opengl one"): the universal
 * drawing calls for the game code above the renderers (ps2_runtime.cpp, ps2x_vram.cpp). That code no longer asks any
 * renderer's own functions; it calls these: picture copies and reads, clears, drawing state asked and set, GPU
 * occlusion counts and timers, a texture's real format, the texture barrier.
 *
 * Numbers are OpenGL's, as the shared renderer base's (ps2x_render.h): the game's code already speaks them. Each call
 * does exactly what that code did before with OpenGL, so on OPENGL nothing changes (OpenGL is the reference). On native
 * VULKAN the same calls are answered by the shared base (ps2x_render_glapi.c on the Vulkan backend), on DIRECTX 9 and
 * VULKAN-through-SDL_GPU by SDL_GPU's OpenGL layer, as before. A fix made above this line is made for every renderer.
 * Plain C. Not thread-safe: the drawing thread only, as OpenGL. */
#ifndef PS2X_RCALLS_10500_H
#define PS2X_RCALLS_10500_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* the window's loader (ps2x::glw::proc): set once at start; each call finds its functions the first time it is used */
void pxuInit(void *(*getProc)(const char *name));

enum /* what the renderer in use can do (pxuCan: 1 when all asked for are there) */
{
    PXU_QUERIES = 1,       /* occlusion counts: pxuQueryGen / Begin / End / Ready / Value / Delete */
    PXU_TIMESTAMPS = 2,    /* GPU timestamps: pxuQueryGen / pxuQueryTimestamp / Ready / Value */
    PXU_READ = 4,          /* pxuReadPixels */
    PXU_TEX_FORMAT = 8,    /* pxuTexFormat */
    PXU_BARRIER = 16,      /* pxuTextureBarrier */
    PXU_BLIT = 32,         /* pxuBlit */
    PXU_STATE = 64,        /* pxuIsEnabled / pxuGetInt / pxuGetBool / pxuEnable / pxuDepthFunc / pxuPolygonOffset */
    PXU_TARGETS = 128,     /* pxuBindFramebuffer / pxuClear / pxuClearColor / pxuError */
    PXU_STRINGS = 256,     /* pxuString */
    PXU_TIMER_CHECK = 512  /* pxuQueryReadyInt (6004 / 3200's check of a timestamp through the signed call) */
};
int pxuCan(int what);

const char *pxuString(unsigned name);  /* VENDOR / RENDERER / VERSION ... (null: none) */
void pxuGetInt(unsigned name, int *v);  /* (left as it is when it can't be asked) */
int pxuGetBool(unsigned name);
int pxuIsEnabled(unsigned cap);
void pxuEnable(unsigned cap, int on);
void pxuDepthFunc(unsigned func);
void pxuPolygonOffset(float factor, float units);
void pxuBindFramebuffer(unsigned target, unsigned fbo);
void pxuBlit(int sx0, int sy0, int sx1, int sy1, int dx0, int dy0, int dx1, int dy1, unsigned mask, unsigned filter);
void pxuClear(unsigned mask);
void pxuClearColor(float r, float g, float b, float a);
unsigned pxuError(void);
void pxuReadPixels(int x, int y, int w, int h, unsigned format, unsigned type, void *out); /* the read framebuffer's */
int pxuTexFormat(unsigned tex);  /* the internal format the texture got (0: can't tell); the 2D binding is left at 0 */
void pxuTextureBarrier(void);

/* queries: an occlusion count (SAMPLES_PASSED) between Begin and End, or a GPU timestamp. Results are read when the
 * GPU has them: pxuQueryReady first (never waits), then pxuQueryValue */
void pxuQueryGen(int n, unsigned *ids);
void pxuQueryDelete(int n, const unsigned *ids);
void pxuQueryBegin(unsigned target, unsigned q);
void pxuQueryEnd(unsigned target);
void pxuQueryTimestamp(unsigned q);
int pxuQueryReady(unsigned q);      /* (GL_QUERY_RESULT_AVAILABLE through the unsigned call) */
int pxuQueryReadyInt(unsigned q);   /* (the same through the signed call, as 6004 / 3200 asked it) */
unsigned pxuQueryValue(unsigned q); /* a count (32 bits) */
unsigned long long pxuQueryValue64(unsigned q); /* a timestamp (ns) */
#ifdef __cplusplus
}
#endif
#endif
