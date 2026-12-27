/* port 12401: what is asked for per game frame (arenas, step 1: measure first). Plain C, log only. See the header. */
#if !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1 /* dladdr */
#endif
#include "ps2x_allocs_12401.h"

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#if defined(__GLIBC__)
#include <execinfo.h> /* port 12405: backtrace */
#endif
#endif

enum
{
    kSlots = 1024, /* callers kept per side (a power of two); more than this go into "other" */
    kFlush = 256,  /* a thread adds its counts to the shared ones every this many calls */
    kTop = 6
};

typedef struct Caller12401
{
    _Atomic(uintptr_t) key; /* 0 = empty */
    _Atomic(unsigned long long) calls;
    _Atomic(unsigned long long) bytes;
} Caller12401;

static Caller12401 g_host[kSlots], g_game[kSlots];
static _Atomic(unsigned long long) g_hostOther, g_gameOther;

/* running totals (since the start) */
static _Atomic(unsigned long long) g_hostCalls, g_hostBytes;
static _Atomic(unsigned long long) g_gameCalls[4], g_gameBytes, g_gameMallocCalls;

static _Thread_local unsigned t_hostN;
static _Thread_local unsigned long long t_hostBytes;

int ps2xAlloc12401On(void)
{
    static int s_on = -1; /* (a race here only makes two threads read the same setting) */
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_12401_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

static unsigned slotOf(uintptr_t key)
{
    unsigned long long h = (unsigned long long)key * 0x9E3779B97F4A7C15ull;
    return (unsigned)(h >> 40) & (kSlots - 1);
}

static void addCaller(Caller12401 *table, _Atomic(unsigned long long) *other, uintptr_t key, unsigned long long calls,
                      unsigned long long bytes)
{
    unsigned i = slotOf(key), n;
    if (key == 0)
        key = 1;
    for (n = 0; n < 16; ++n, i = (i + 1) & (kSlots - 1))
    {
        uintptr_t k = atomic_load_explicit(&table[i].key, memory_order_relaxed);
        if (k == 0)
        {
            uintptr_t expect = 0;
            if (atomic_compare_exchange_strong_explicit(&table[i].key, &expect, key, memory_order_relaxed, memory_order_relaxed))
                k = key;
            else
                k = expect;
        }
        if (k == key)
        {
            atomic_fetch_add_explicit(&table[i].calls, calls, memory_order_relaxed);
            atomic_fetch_add_explicit(&table[i].bytes, bytes, memory_order_relaxed);
            return;
        }
    }
    atomic_fetch_add_explicit(other, calls, memory_order_relaxed);
}

/* ---- port 12405: who asked, 4 steps up the call chain (the PC new callers are mostly std:: templates shared by
 * many places, so one step names only the template). One new in 64 records its chain (counted as 64).
 * PS2X_12405_OFF=1: not recorded, no lines. ---- */
enum
{
    kChainSlots = 1024,
    kChainDepth = 4,
    kChainTop = 8
};

typedef struct Chain12405
{
    _Atomic(unsigned long long) key; /* 0 = empty */
    _Atomic(int) ready;              /* the frames below are written */
    uintptr_t frame[kChainDepth];
    _Atomic(unsigned long long) calls;
    _Atomic(unsigned long long) bytes;
} Chain12405;

static Chain12405 g_chain[kChainSlots];
static _Atomic(unsigned long long) g_chainOther;
static _Thread_local unsigned t_chainN;

static int chainOn(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_12405_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

static void noteChain(size_t n, uintptr_t caller)
{
    void *fr[kChainDepth + 8];
    uintptr_t got[kChainDepth] = {0};
    unsigned long long key = 0x84222325CBF29CE4ull;
    int have, i, start = -1, j;
    unsigned slot, tries;
#if defined(_WIN32)
    have = (int)RtlCaptureStackBackTrace(1, (DWORD)(kChainDepth + 8), fr, NULL);
#elif defined(__GLIBC__)
    have = backtrace(fr, kChainDepth + 8);
#else
    have = 0;
#endif
    /* start at operator new's caller (the frames before it are this file and operator new) */
    for (i = 0; i < have; ++i)
        if ((uintptr_t)fr[i] == caller)
        {
            start = i;
            break;
        }
    if (start < 0)
    {
        got[0] = caller;
        start = have; /* (only the caller known) */
    }
    for (i = start, j = got[0] ? 1 : 0; i < have && j < kChainDepth; ++i, ++j)
        got[j] = (uintptr_t)fr[i];
    for (j = 0; j < kChainDepth; ++j)
        key = (key ^ (unsigned long long)got[j]) * 0x100000001B3ull;
    if (!key)
        key = 1;
    slot = (unsigned)(key >> 40) & (kChainSlots - 1);
    for (tries = 0; tries < 16; ++tries, slot = (slot + 1) & (kChainSlots - 1))
    {
        Chain12405 *c = &g_chain[slot];
        unsigned long long k = atomic_load_explicit(&c->key, memory_order_acquire);
        if (k == 0)
        {
            unsigned long long expect = 0;
            if (atomic_compare_exchange_strong_explicit(&c->key, &expect, key, memory_order_acq_rel, memory_order_acquire))
            {
                memcpy(c->frame, got, sizeof got);
                atomic_store_explicit(&c->ready, 1, memory_order_release);
                k = key;
            }
            else
                k = expect;
        }
        if (k == key)
        {
            atomic_fetch_add_explicit(&c->calls, 64u, memory_order_relaxed);
            atomic_fetch_add_explicit(&c->bytes, (unsigned long long)n * 64u, memory_order_relaxed);
            return;
        }
    }
    atomic_fetch_add_explicit(&g_chainOther, 64u, memory_order_relaxed);
}

void ps2xAlloc12401Host(size_t n, uintptr_t caller)
{
    if (!ps2xAlloc12401On())
        return;
    t_hostBytes += n;
    /* one call in 8 records its caller (counted as 8), so the hottest callers cost the least */
    if ((t_hostN & 7u) == 0u)
        addCaller(g_host, &g_hostOther, caller, 8u, (unsigned long long)n * 8u);
    if ((++t_chainN & 63u) == 0u && chainOn()) /* port 12405 */
        noteChain(n, caller);
    if (++t_hostN >= kFlush)
    {
        atomic_fetch_add_explicit(&g_hostCalls, t_hostN, memory_order_relaxed);
        atomic_fetch_add_explicit(&g_hostBytes, t_hostBytes, memory_order_relaxed);
        t_hostN = 0;
        t_hostBytes = 0;
    }
}

void ps2xAlloc12401Game(uint32_t size, uint32_t ra, int from)
{
    if (!ps2xAlloc12401On())
        return;
    atomic_fetch_add_explicit(&g_gameCalls[from & 3], 1u, memory_order_relaxed);
    atomic_fetch_add_explicit(&g_gameBytes, size, memory_order_relaxed);
    addCaller(g_game, &g_gameOther, (uintptr_t)ra, 1u, size);
}

void ps2xAlloc12401GameMalloc(uint32_t size)
{
    (void)size;
    if (!ps2xAlloc12401On())
        return;
    atomic_fetch_add_explicit(&g_gameMallocCalls, 1u, memory_order_relaxed);
}

/* ---- per frame (game thread only) ---- */
typedef struct Window12401
{
    unsigned long long frames;
    unsigned long long sum[4], max[4]; /* 0 host calls, 1 host KB, 2 game new calls, 3 game malloc calls */
} Window12401;

static Window12401 g_win;
static unsigned long long g_prev[4];
static unsigned long long g_prevLoads;
static int g_started;
static time_t g_lastLine;

static unsigned long long gameNewCalls(void)
{
    return atomic_load_explicit(&g_gameCalls[0], memory_order_relaxed) + atomic_load_explicit(&g_gameCalls[1], memory_order_relaxed) +
           atomic_load_explicit(&g_gameCalls[2], memory_order_relaxed) + atomic_load_explicit(&g_gameCalls[3], memory_order_relaxed);
}

static void hostPlace(uintptr_t addr, char *out, size_t cap)
{
#if defined(_WIN32)
    HMODULE m = NULL;
    char path[MAX_PATH];
    const char *name;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)addr, &m) && m &&
        GetModuleFileNameA(m, path, sizeof path))
    {
        name = strrchr(path, '\\');
        snprintf(out, cap, "%s+0x%llx", name ? name + 1 : path, (unsigned long long)(addr - (uintptr_t)m));
        return;
    }
#else
    Dl_info info;
    if (dladdr((const void *)addr, &info) && info.dli_fbase)
    {
        const char *name = info.dli_fname ? strrchr(info.dli_fname, '/') : NULL;
        snprintf(out, cap, "%s+0x%llx", name ? name + 1 : (info.dli_fname ? info.dli_fname : "?"),
                 (unsigned long long)(addr - (uintptr_t)info.dli_fbase));
        return;
    }
#endif
    snprintf(out, cap, "0x%llx", (unsigned long long)addr);
}

/* the kTop callers with the most calls since the last line, written into buf; the counts start again */
static void topCallers(Caller12401 *table, _Atomic(unsigned long long) *other, int host, char *buf, size_t cap)
{
    unsigned long long bestCalls[kTop] = {0}, bestBytes[kTop] = {0};
    uintptr_t bestKey[kTop] = {0};
    unsigned long long rest;
    size_t used = 0;
    int i, j;
    for (i = 0; i < kSlots; ++i)
    {
        const uintptr_t k = atomic_load_explicit(&table[i].key, memory_order_relaxed);
        unsigned long long c, b;
        if (!k)
            continue;
        c = atomic_exchange_explicit(&table[i].calls, 0u, memory_order_relaxed);
        b = atomic_exchange_explicit(&table[i].bytes, 0u, memory_order_relaxed);
        if (!c)
            continue;
        for (j = 0; j < kTop; ++j)
            if (c > bestCalls[j])
            {
                memmove(&bestCalls[j + 1], &bestCalls[j], (kTop - 1 - j) * sizeof bestCalls[0]);
                memmove(&bestBytes[j + 1], &bestBytes[j], (kTop - 1 - j) * sizeof bestBytes[0]);
                memmove(&bestKey[j + 1], &bestKey[j], (kTop - 1 - j) * sizeof bestKey[0]);
                bestCalls[j] = c;
                bestBytes[j] = b;
                bestKey[j] = k;
                break;
            }
    }
    buf[0] = 0;
    for (j = 0; j < kTop && bestKey[j]; ++j)
    {
        char place[160];
        int w;
        if (host)
            hostPlace(bestKey[j], place, sizeof place);
        else
            snprintf(place, sizeof place, "0x%06llX", (unsigned long long)bestKey[j]);
        w = snprintf(buf + used, cap - used, "%s%s x%llu (%llu B avg)", j ? ", " : "", place, bestCalls[j],
                     bestCalls[j] ? bestBytes[j] / bestCalls[j] : 0u);
        if (w < 0 || (size_t)w >= cap - used)
            break;
        used += (size_t)w;
    }
    rest = atomic_exchange_explicit(other, 0u, memory_order_relaxed);
    if (rest && used < cap)
        snprintf(buf + used, cap - used, "%sothers x%llu", used ? ", " : "", rest);
}

/* port 12405: the kChainTop chains with the most calls since the last line; the counts start again */
static void topChains(char *buf, size_t cap)
{
    unsigned long long bestCalls[kChainTop] = {0}, bestBytes[kChainTop] = {0};
    int bestSlot[kChainTop];
    unsigned long long rest;
    size_t used = 0;
    int i, j, d;
    for (j = 0; j < kChainTop; ++j)
        bestSlot[j] = -1;
    for (i = 0; i < kChainSlots; ++i)
    {
        unsigned long long c, b;
        if (!atomic_load_explicit(&g_chain[i].ready, memory_order_acquire))
            continue;
        c = atomic_exchange_explicit(&g_chain[i].calls, 0u, memory_order_relaxed);
        b = atomic_exchange_explicit(&g_chain[i].bytes, 0u, memory_order_relaxed);
        if (!c)
            continue;
        for (j = 0; j < kChainTop; ++j)
            if (c > bestCalls[j])
            {
                memmove(&bestCalls[j + 1], &bestCalls[j], (kChainTop - 1 - j) * sizeof bestCalls[0]);
                memmove(&bestBytes[j + 1], &bestBytes[j], (kChainTop - 1 - j) * sizeof bestBytes[0]);
                memmove(&bestSlot[j + 1], &bestSlot[j], (kChainTop - 1 - j) * sizeof bestSlot[0]);
                bestCalls[j] = c;
                bestBytes[j] = b;
                bestSlot[j] = i;
                break;
            }
    }
    buf[0] = 0;
    for (j = 0; j < kChainTop && bestSlot[j] >= 0; ++j)
    {
        int w = snprintf(buf + used, cap - used, "%sx%llu (%llu B avg):", j ? " | " : "", bestCalls[j], bestBytes[j] / bestCalls[j]);
        if (w < 0 || (size_t)w >= cap - used)
            return;
        used += (size_t)w;
        for (d = 0; d < kChainDepth && g_chain[bestSlot[j]].frame[d]; ++d)
        {
            char place[160];
            hostPlace(g_chain[bestSlot[j]].frame[d], place, sizeof place);
            w = snprintf(buf + used, cap - used, "%s%s", d ? " < " : " ", place);
            if (w < 0 || (size_t)w >= cap - used)
                return;
            used += (size_t)w;
        }
    }
    rest = atomic_exchange_explicit(&g_chainOther, 0u, memory_order_relaxed);
    if (rest && used < cap)
        snprintf(buf + used, cap - used, "%sothers x%llu", used ? " | " : "", rest);
}

static void writeLine(const char *why)
{
    char host[1400], game[700];
    const double f = g_win.frames ? (double)g_win.frames : 1.0;
    topCallers(g_host, &g_hostOther, 1, host, sizeof host);
    topCallers(g_game, &g_gameOther, 0, game, sizeof game);
    fprintf(stderr,
            "[mem] port 12401: %s, %llu frames: per frame PC new %.0f (most %llu) %.1f KB (most %llu KB); game new %.1f (most %llu), game malloc %.1f (most %llu); "
            "game new from small pool %llu / medium pool %llu / malloc %llu / failed %llu in all\n",
            why, g_win.frames, g_win.sum[0] / f, g_win.max[0], g_win.sum[1] / f, g_win.max[1], g_win.sum[2] / f, g_win.max[2],
            g_win.sum[3] / f, g_win.max[3], atomic_load_explicit(&g_gameCalls[0], memory_order_relaxed),
            atomic_load_explicit(&g_gameCalls[1], memory_order_relaxed), atomic_load_explicit(&g_gameCalls[2], memory_order_relaxed),
            atomic_load_explicit(&g_gameCalls[3], memory_order_relaxed));
    fprintf(stderr, "[mem] port 12401: PC new asked most by: %s\n", host[0] ? host : "nobody");
    fprintf(stderr, "[mem] port 12401: game new asked most by (game map: lookup.py): %s\n", game[0] ? game : "nobody");
    if (chainOn()) /* port 12405 */
    {
        static char chains[4096];
        topChains(chains, sizeof chains);
        fprintf(stderr, "[mem] port 12405: PC new call chains (caller < its caller < ...): %s\n", chains[0] ? chains : "none");
    }
    memset(&g_win, 0, sizeof g_win);
}

void ps2xAlloc12401Frame(unsigned long long loads)
{
    unsigned long long now[4];
    int i;
    time_t t;
    if (!ps2xAlloc12401On())
        return;
    now[0] = atomic_load_explicit(&g_hostCalls, memory_order_relaxed);
    now[1] = atomic_load_explicit(&g_hostBytes, memory_order_relaxed) >> 10;
    now[2] = gameNewCalls();
    now[3] = atomic_load_explicit(&g_gameMallocCalls, memory_order_relaxed);
    t = time(NULL);
    if (!g_started)
    {
        g_started = 1;
        memcpy(g_prev, now, sizeof now);
        g_prevLoads = loads;
        g_lastLine = t;
        fprintf(stderr, "[mem] port 12401: counting what is asked for per frame (PC new + game new / malloc; PS2X_12401_OFF=1: not counted)\n");
        return;
    }
    for (i = 0; i < 4; ++i)
    {
        const unsigned long long d = now[i] - g_prev[i];
        g_win.sum[i] += d;
        if (d > g_win.max[i])
            g_win.max[i] = d;
    }
    memcpy(g_prev, now, sizeof now);
    ++g_win.frames;
    if (loads != g_prevLoads)
    {
        char why[64];
        snprintf(why, sizeof why, "up to loading screen %llu", loads);
        g_prevLoads = loads;
        g_lastLine = t;
        writeLine(why);
    }
    else if (t - g_lastLine >= 30)
    {
        g_lastLine = t;
        writeLine("last 30 s");
    }
}
