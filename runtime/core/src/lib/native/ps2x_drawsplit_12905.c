/* port 12905: the per-draw CPU split (log only); see ps2x_drawsplit_12905.h */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 199309L /* clock_gettime */
#endif
#include "ps2x_drawsplit_12905.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static double nowUs12905(void)
{
    static LARGE_INTEGER s_freq;
    LARGE_INTEGER t;
    if (s_freq.QuadPart == 0)
        QueryPerformanceFrequency(&s_freq);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart * 1000000.0 / (double)s_freq.QuadPart;
}
#else
#include <time.h>
static double nowUs12905(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000000.0 + (double)ts.tv_nsec / 1000.0;
}
#endif

/* the instancing list: one picture's still meshes drawn so far (open addressing; a generation number clears it) */
#define SLOTS12905 4096u
typedef struct
{
    const void *mesh;
    int pass;
    const void *tex;
    uint32_t gen;
} Seen12905;

typedef struct
{
    int checked, on;
    /* the draw being measured */
    int measuring;
    double t;
    double part[PS2X_SPLIT12905_PARTS];
    /* sums for the line */
    double sum[PS2X_SPLIT12905_PARTS];
    unsigned long long draws, litDraws, tris, worldDraws, still, repeats, repeatsSameTex, pictures;
    unsigned long long valCalls, valSame;
    long long at;
    long long window;   /* the 2 s window of the last measured draw */
    long long picWin;   /* the window the last picture was counted in */
    char room[64];
    uint32_t gen;
    Seen12905 seen[SLOTS12905];
} Split12905;

static Split12905 g12905;

static int on12905(void)
{
    if (!g12905.checked)
    {
        const char *e = getenv("PS2X_12905_OFF");
        g12905.checked = 1;
        g12905.on = !(e && e[0] && e[0] != '0');
        fprintf(stderr, "[librw draw] port 12905: per-draw CPU split, values left the same, instancing candidates %s\n",
                g12905.on ? "(on: 0.1 s of every 2 s measured, a line every 30 s; PS2X_12905_OFF=1: off)" : "(off)");
    }
    return g12905.on;
}

static int measured12905(long long nowMs)
{
    long long r = nowMs % 2000;
    return r >= 1000 && r < 1100; /* (12902 measures 0..100: kept apart) */
}

static void report12905(long long nowMs)
{
    Split12905 *s = &g12905;
    double all = 0.0, d;
    int i;
    if (s->at == 0)
    {
        s->at = nowMs;
        return;
    }
    if (nowMs - s->at < 30000)
        return;
    s->at = nowMs;
    if (s->draws == 0)
        return;
    for (i = 0; i < PS2X_SPLIT12905_PARTS; ++i)
        all += s->sum[i];
    d = (double)s->draws;
    fprintf(stderr,
            "[librw draw] port 12905: per-draw CPU in the measured moments, last 30 s (%llu mesh draws, %.0f a picture, %llu lit; "
            "last room %s): a draw %.2f us = set-up %.2f, vertices %.2f, buffer + matrix %.2f, values %.2f, draw call %.2f, after %.2f, "
            "rest %.2f; lit values the same as that program's last draw: %.0f%% of %llu calls; instancing: %llu of %llu still-mesh draws "
            "repeat a mesh already drawn in the same picture (%llu with the same texture too); %.0f%% of draws with their own matrix\n",
            s->draws, s->pictures ? d / (double)s->pictures : 0.0, s->litDraws, s->room[0] ? s->room : "(not known)", all / d,
            s->sum[PS2X_SPLIT12905_SETUP] / d, s->sum[PS2X_SPLIT12905_VERTS] / d, s->sum[PS2X_SPLIT12905_BUFFER] / d,
            s->sum[PS2X_SPLIT12905_VALUES] / d, s->sum[PS2X_SPLIT12905_DRAW] / d, s->sum[PS2X_SPLIT12905_AFTER] / d,
            s->sum[PS2X_SPLIT12905_REST] / d, s->valCalls ? 100.0 * (double)s->valSame / (double)s->valCalls : 0.0, s->valCalls,
            s->repeats, s->still, s->repeatsSameTex, 100.0 * (double)s->worldDraws / d);
    memset(s->sum, 0, sizeof s->sum);
    s->draws = s->litDraws = s->tris = s->worldDraws = s->still = s->repeats = s->repeatsSameTex = s->pictures = 0;
    s->valCalls = s->valSame = 0;
}

void ps2xSplit12905Picture(long long nowMs)
{
    Split12905 *s = &g12905;
    if (!on12905())
        return;
    ++s->gen;
    if (s->gen == 0)
    {
        memset(s->seen, 0, sizeof s->seen);
        s->gen = 1;
    }
    if (measured12905(nowMs))
        ++s->pictures;
    report12905(nowMs);
}

int ps2xSplit12905Begin(long long nowMs)
{
    Split12905 *s = &g12905;
    if (!on12905() || !measured12905(nowMs))
        return 0;
    memset(s->part, 0, sizeof s->part);
    s->measuring = 1;
    s->t = nowUs12905();
    return 1;
}

void ps2xSplit12905Mark(int part)
{
    Split12905 *s = &g12905;
    double t;
    if (!s->measuring || part < 0 || part >= PS2X_SPLIT12905_PARTS)
        return;
    t = nowUs12905();
    s->part[part] += t - s->t;
    s->t = t;
}

void ps2xSplit12905End(int lit, unsigned long tris, const void *mesh, int pass, const void *tex, int world, const char *room)
{
    Split12905 *s = &g12905;
    int i;
    if (!s->measuring)
        return;
    ps2xSplit12905Mark(PS2X_SPLIT12905_REST);
    s->measuring = 0;
    for (i = 0; i < PS2X_SPLIT12905_PARTS; ++i)
        s->sum[i] += s->part[i];
    ++s->draws;
    if (lit)
        ++s->litDraws;
    if (world)
        ++s->worldDraws;
    s->tris += tris;
    if (room && room[0])
    {
        strncpy(s->room, room, sizeof s->room - 1u);
        s->room[sizeof s->room - 1u] = 0;
    }
    if (mesh)
    {
        uint32_t h = (uint32_t)(((uintptr_t)mesh >> 4) * 2654435761u) ^ (uint32_t)pass * 40503u;
        uint32_t k;
        ++s->still;
        for (k = 0; k < SLOTS12905; ++k)
        {
            Seen12905 *e = &s->seen[(h + k) & (SLOTS12905 - 1u)];
            if (e->gen != s->gen)
            {
                e->gen = s->gen;
                e->mesh = mesh;
                e->pass = pass;
                e->tex = tex;
                break;
            }
            if (e->mesh == mesh && e->pass == pass)
            {
                ++s->repeats;
                if (e->tex == tex)
                    ++s->repeatsSameTex;
                break;
            }
        }
    }
}

void ps2xSplit12905Values(int total, int same)
{
    if (!g12905.measuring)
        return;
    g12905.valCalls += (unsigned long long)(total > 0 ? total : 0);
    g12905.valSame += (unsigned long long)(same > 0 ? same : 0);
}
