/* ps2x_stall_8153.c (sho patch 8153, plain C): see ps2x_stall_8153.h. */
#include "ps2x_stall_8153.h"
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

/* -1 not read yet, 0 off, 1 on */
static atomic_int g_on = -1;
static uint64_t g_limitNs = 100000000u; /* 100 ms */
/* raw time the current drawing stretch began (0: not drawing), nesting depth (window thread only), all time taken
 * out, and the last time handed out (the game's time never goes back) */
static _Atomic uint64_t g_from = 0;
static int g_depth = 0;
static _Atomic uint64_t g_paused = 0;
static _Atomic uint64_t g_last = 0;
static uint64_t g_count = 0;

int ps2x_stall8153_on(void)
{
    int v = atomic_load(&g_on);
    if (v >= 0)
        return v;
    {
        const char *off = getenv("PS2X_8153_OFF");
        const char *ms = getenv("PS2X_8153_MS");
        v = (off && off[0] && off[0] != '0') ? 0 : 1;
        if (ms && ms[0])
        {
            long n = strtol(ms, NULL, 10);
            if (n >= 20 && n <= 5000)
                g_limitNs = (uint64_t)n * 1000000u;
        }
        if (v)
            fprintf(stderr, "[clock] port 8153: a window stuck drawing over %llu ms pauses the game, its sound and "
                            "its cutscenes with it (on)\n",
                    (unsigned long long)(g_limitNs / 1000000u));
        else
            fprintf(stderr, "[clock] port 8153: off (PS2X_8153_OFF=1: the game, its sound and its cutscenes run on "
                            "while the window is stuck)\n");
        atomic_store(&g_on, v);
    }
    return v;
}

uint64_t ps2x_stall8153_adjust(uint64_t rawNs)
{
    uint64_t from, paused, t, last;
    if (atomic_load_explicit(&g_on, memory_order_relaxed) != 1)
        return rawNs; /* (not read yet: the window reads it at its first drawing, before any stall can be) */
    /* order matters: the drawing's start first, then the time taken out (draw_end adds before it clears) */
    from = atomic_load(&g_from);
    paused = atomic_load(&g_paused);
    t = rawNs > paused ? rawNs - paused : 0u;
    if (from != 0u && rawNs > from + g_limitNs)
    {
        const uint64_t cap = from + g_limitNs > paused ? from + g_limitNs - paused : 0u;
        if (t > cap)
            t = cap; /* stuck: the game's host time waits here */
    }
    last = atomic_load_explicit(&g_last, memory_order_relaxed);
    while (t > last && !atomic_compare_exchange_weak_explicit(&g_last, &last, t, memory_order_relaxed,
                                                              memory_order_relaxed))
    {
    }
    return t > last ? t : last;
}

void ps2x_stall8153_draw_begin(uint64_t rawNs)
{
    if (!ps2x_stall8153_on())
        return;
    if (g_depth++ == 0)
        atomic_store(&g_from, rawNs ? rawNs : 1u);
}

void ps2x_stall8153_draw_end(uint64_t rawNs)
{
    uint64_t from;
    if (atomic_load_explicit(&g_on, memory_order_relaxed) != 1 || g_depth <= 0)
        return;
    if (--g_depth != 0)
        return;
    from = atomic_load(&g_from);
    if (from != 0u && rawNs > from + g_limitNs)
    {
        const uint64_t stuck = rawNs - (from + g_limitNs);
        atomic_fetch_add(&g_paused, stuck); /* first the time taken out ... */
        atomic_store(&g_from, 0u);          /* ... then the stretch ends (see adjust) */
        ++g_count;
        if (g_count <= 50u)
            fprintf(stderr, "[clock] port 8153: the window was stuck drawing %.0f ms; the game, its sound and its "
                            "cutscenes paused for %.0f ms of it (%llu so far, %.1f s in all)\n",
                    (double)(rawNs - from) / 1e6, (double)stuck / 1e6, (unsigned long long)g_count,
                    (double)atomic_load(&g_paused) / 1e9);
        return;
    }
    atomic_store(&g_from, 0u);
}

uint64_t ps2x_stall8153_paused_ns(void) { return atomic_load(&g_paused); }
