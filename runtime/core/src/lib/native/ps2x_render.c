/* port 8502: the shared renderer base (ps2x_render.h): which backend the calls go to, and what every backend shares. */
#include "ps2x_render.h"
#include "ps2x_rec_12600.h" /* port 12600 */
#include <stdio.h>
#include <string.h>

static const PxrBackend *g_backend8502;

void pxrUse(const PxrBackend *b) { g_backend8502 = ps2xRecWrap12600(b); } /* port 12600: wrapped while the frame recorder is on */
const PxrBackend *pxr(void) { return g_backend8502; }

int pxrFormatBytes(int format)
{
    switch (format)
    {
    case PXR_R8:
    case PXR_R8_WHOLE: return 1;
    case PXR_RG8:
    case PXR_R16F: return 2;
    case PXR_RGBA16F: return 8;
    case PXR_RGBA32F: return 16;
    default: return 4; /* RGBA8, R32F, the depths */
    }
}

void pxrStateDefault(PxrState *s)
{
    memset(s, 0, sizeof *s);
    s->depthWrite = 1;
    s->colorMask = 0xF;
    s->src = s->srcA = 1;     /* ONE */
    s->dst = s->dstA = 0;     /* ZERO */
    s->eq = s->eqA = 0x8006;  /* FUNC_ADD */
    s->depthFunc = 0x0201;    /* LESS */
    s->cullFace = 0x0405;     /* BACK */
    s->viewport[2] = s->viewport[3] = 1;
}

/* port 8503: VRAM counted (ps2x_render.h) */
static long long g_vram8503[PXR_VRAM_KINDS];
static long long g_vramMarked8503; /* the last 8 MB step logged */
static int g_vramOver8503;

size_t pxrVramBudget(void)
{
    static long long budget = -1;
    if (budget < 0)
    {
        const char *e = getenv("PS2X_VRAM_BUDGET_MB");
        budget = (long long)(e && *e ? atoi(e) : PXR_VRAM_BUDGET_MB) * 1024 * 1024;
        if (budget < 0)
            budget = 0;
    }
    return (size_t)budget;
}

size_t pxrVramUsed(int kind)
{
    long long t = 0;
    for (int k = 0; k < PXR_VRAM_KINDS; ++k)
        if (kind < 0 || kind == k)
            t += g_vram8503[k];
    return t > 0 ? (size_t)t : 0;
}

void pxrVramAdd(int kind, long long bytes)
{
    if (kind < 0 || kind >= PXR_VRAM_KINDS || bytes == 0)
        return;
    g_vram8503[kind] += bytes;
    const long long total = (long long)pxrVramUsed(-1);
    const long long step = 8ll * 1024 * 1024;
    if (total >= g_vramMarked8503 + step)
    {
        g_vramMarked8503 = total / step * step;
        fprintf(stderr, "[gpu] port 8503: VRAM through the renderer base passed %lld MB (textures %.1f, depth %.1f, buffers %.1f)\n",
                g_vramMarked8503 >> 20, g_vram8503[PXR_VRAM_TEXTURES] / 1048576.0, g_vram8503[PXR_VRAM_TARGETS] / 1048576.0,
                g_vram8503[PXR_VRAM_BUFFERS] / 1048576.0);
    }
    const long long budget = (long long)pxrVramBudget();
    if (budget > 0 && total > budget && !g_vramOver8503)
    {
        g_vramOver8503 = 1;
        fprintf(stderr, "[gpu] port 8503: VRAM over the budget (%.1f MB of %lld MB)\n", total / 1048576.0, budget >> 20);
    }
    else if (budget > 0 && total <= budget)
        g_vramOver8503 = 0;
}
