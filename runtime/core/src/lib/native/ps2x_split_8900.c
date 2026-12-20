/* port 8900: see ps2x_split_8900.h */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 199309L
#endif
#include "ps2x_split_8900.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#if defined(_WIN32)
typedef struct
{
    unsigned long lo, hi;
} Ft8900;
__declspec(dllimport) int __stdcall GetThreadTimes(void *thread, Ft8900 *made, Ft8900 *ended, Ft8900 *kernel, Ft8900 *user);
__declspec(dllimport) int __stdcall GetProcessTimes(void *process, Ft8900 *made, Ft8900 *ended, Ft8900 *kernel, Ft8900 *user);
__declspec(dllimport) void *__stdcall GetCurrentThread(void);
__declspec(dllimport) void *__stdcall GetCurrentProcess(void);
static uint64_t ft8900(const Ft8900 *f) { return ((uint64_t)f->hi << 32 | f->lo) * 100u; /* (100 ns steps -> ns) */ }
static uint64_t threadCpuNs8900(void)
{
    Ft8900 a, b, k, u;
    return GetThreadTimes(GetCurrentThread(), &a, &b, &k, &u) ? ft8900(&k) + ft8900(&u) : 0u;
}
static uint64_t processCpuNs8900(void)
{
    Ft8900 a, b, k, u;
    return GetProcessTimes(GetCurrentProcess(), &a, &b, &k, &u) ? ft8900(&k) + ft8900(&u) : 0u;
}
#else
#include <time.h>
static uint64_t clockNs8900(clockid_t id)
{
    struct timespec t;
    return clock_gettime(id, &t) == 0 ? (uint64_t)t.tv_sec * 1000000000u + (uint64_t)t.tv_nsec : 0u;
}
static uint64_t threadCpuNs8900(void) { return clockNs8900(CLOCK_THREAD_CPUTIME_ID); }
static uint64_t processCpuNs8900(void) { return clockNs8900(CLOCK_PROCESS_CPUTIME_ID); }
#endif

#if defined(_WIN32) && !defined(_WIN64)
#define GLAPI8900 __stdcall
#else
#define GLAPI8900
#endif
typedef void(GLAPI8900 *GenQueries8900)(int, unsigned *);
typedef void(GLAPI8900 *QueryCounter8900)(unsigned, unsigned);
typedef void(GLAPI8900 *GetQueryiv8900)(unsigned, unsigned, int *);
typedef void(GLAPI8900 *GetQueryu64_8900)(unsigned, unsigned, uint64_t *);

enum
{
    kSlots8900 = 4
};
static struct
{
    int on;
    GenQueries8900 gen;
    QueryCounter8900 counter;
    GetQueryiv8900 getiv;
    GetQueryu64_8900 getu64;
    unsigned q[kSlots8900][2];
    int pending[kSlots8900]; /* both timestamps sent, result not read yet */
    int slot, started;
    /* the 5 s being summed */
    uint64_t frames, gpuFrames, gpuMissed, swapWaits;
    double before, draw, swap, cap, poll, gpu, total;
    double worstDraw, worstSwap, worstGpu, worstTotal;
    uint64_t thread0, process0;
} s8900;

int ps2xSplit8900On(void)
{
    static int known = 0;
    if (!known)
    {
        const char *e = getenv("PS2X_8900_OFF");
        known = 1;
        s8900.on = !(e && e[0] && e[0] != '0');
        fprintf(stderr, "[frame] port 8900: window frame split every 5 s (drawing on the CPU, swap wait, GPU, CPU busy) %s\n",
                s8900.on ? "(on)" : "(off: PS2X_8900_OFF=1)");
    }
    return s8900.on;
}

void ps2xSplit8900Gl(void *genQueries, void *queryCounter, void *getQueryiv, void *getQueryui64v)
{
    if (!ps2xSplit8900On() || s8900.gen || !genQueries || !queryCounter || !getQueryiv || !getQueryui64v)
        return;
    s8900.gen = (GenQueries8900)genQueries;
    s8900.counter = (QueryCounter8900)queryCounter;
    s8900.getiv = (GetQueryiv8900)getQueryiv;
    s8900.getu64 = (GetQueryu64_8900)getQueryui64v;
    s8900.gen(kSlots8900 * 2, &s8900.q[0][0]);
}

static double maxd8900(double a, double b) { return a > b ? a : b; }

void ps2xSplit8900Mark(int which)
{
    if (!s8900.on || !s8900.counter)
        return;
    if (which == 0)
    {
        const int s = s8900.slot;
        s8900.started = 0;
        if (s8900.pending[s]) /* (this slot's frame from 4 frames ago: read when ready, never waited for) */
        {
            int ready = 0;
            s8900.getiv(s8900.q[s][1], 0x8867u /* GL_QUERY_RESULT_AVAILABLE */, &ready);
            if (!ready)
            {
                ++s8900.gpuMissed;
                return;
            }
            uint64_t t0 = 0, t1 = 0;
            s8900.getu64(s8900.q[s][0], 0x8866u /* GL_QUERY_RESULT */, &t0);
            s8900.getu64(s8900.q[s][1], 0x8866u, &t1);
            s8900.pending[s] = 0;
            if (t1 > t0)
            {
                const double ms = (double)(t1 - t0) / 1e6;
                s8900.gpu += ms;
                s8900.worstGpu = maxd8900(s8900.worstGpu, ms);
                ++s8900.gpuFrames;
            }
        }
        s8900.counter(s8900.q[s][0], 0x8E28u /* GL_TIMESTAMP */);
        s8900.started = 1;
    }
    else if (s8900.started)
    {
        const int s = s8900.slot;
        s8900.counter(s8900.q[s][1], 0x8E28u);
        s8900.pending[s] = 1;
        s8900.started = 0;
        s8900.slot = (s + 1) % kSlots8900;
    }
}

void ps2xSplit8900Frame(double beforeMs, double drawMs, double swapMs, double capMs, double pollMs, int cores)
{
    if (!ps2xSplit8900On())
        return;
    const double total = beforeMs + drawMs + swapMs + capMs + pollMs;
    if (s8900.frames == 0u && s8900.total == 0.0)
    {
        s8900.thread0 = threadCpuNs8900();
        s8900.process0 = processCpuNs8900();
    }
    ++s8900.frames;
    s8900.before += beforeMs;
    s8900.draw += drawMs;
    s8900.swap += swapMs;
    s8900.cap += capMs;
    s8900.poll += pollMs;
    s8900.total += total;
    s8900.worstDraw = maxd8900(s8900.worstDraw, drawMs);
    s8900.worstSwap = maxd8900(s8900.worstSwap, swapMs);
    s8900.worstTotal = maxd8900(s8900.worstTotal, total);
    if (swapMs > 1.0)
        ++s8900.swapWaits;
    if (s8900.total < 5000.0)
        return;
    const uint64_t th = threadCpuNs8900(), pr = processCpuNs8900();
    const double wallNs = s8900.total * 1e6, n = (double)s8900.frames;
    const double threadPct = th > s8900.thread0 ? (double)(th - s8900.thread0) / wallNs * 100.0 : -1.0;
    const double procCores = pr > s8900.process0 ? (double)(pr - s8900.process0) / wallNs : -1.0;
    char gpu[160];
    if (s8900.gpuFrames > 0u)
        snprintf(gpu, sizeof gpu, "%.2f (worst %.2f; %llu frames timed, %llu results not back in time)", s8900.gpu / (double)s8900.gpuFrames,
                 s8900.worstGpu, (unsigned long long)s8900.gpuFrames, (unsigned long long)s8900.gpuMissed);
    else
        snprintf(gpu, sizeof gpu, "not timed (not OpenGL)");
    fprintf(stderr,
            "[frame] port 8900: last %.1f s: %.0f window fps; per frame ms: before drawing %.2f, drawing sent by the CPU %.2f (worst %.2f), "
            "swap %.2f (worst %.2f; %llu frames waited over 1 ms in it), cap wait %.2f, events %.2f, whole frame %.2f (worst %.2f); "
            "GPU from first to last command %s; window thread busy on the CPU %.0f%% of the time; whole program %.2f cores busy of %d\n",
            s8900.total / 1000.0, n / (s8900.total / 1000.0), s8900.before / n, s8900.draw / n, s8900.worstDraw, s8900.swap / n, s8900.worstSwap,
            (unsigned long long)s8900.swapWaits, s8900.cap / n, s8900.poll / n, s8900.total / n, s8900.worstTotal, gpu, threadPct, procCores, cores);
    s8900.frames = s8900.gpuFrames = s8900.gpuMissed = s8900.swapWaits = 0u;
    s8900.before = s8900.draw = s8900.swap = s8900.cap = s8900.poll = s8900.gpu = s8900.total = 0.0;
    s8900.worstDraw = s8900.worstSwap = s8900.worstGpu = s8900.worstTotal = 0.0;
}
