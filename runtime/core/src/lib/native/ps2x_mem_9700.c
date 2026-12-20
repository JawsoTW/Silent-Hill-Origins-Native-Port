/* port 9700 / 9701 / 9702 / 9703 / 9704 / 9705 / 9706 / 9707 / 9708 / 9709 / 9710 / 9711 / 9713: see ps2x_mem_9700.h */
#if !defined(_WIN32) && !defined(_DEFAULT_SOURCE)
#define _DEFAULT_SOURCE 1 /* mincore, nanosleep, MAP_ANONYMOUS */
#endif
#if defined(__APPLE__) && !defined(_DARWIN_C_SOURCE)
#define _DARWIN_C_SOURCE 1
#endif
#include "ps2x_mem_9700.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <psapi.h>
#define MEM9700_WIN 1
#elif defined(__linux__) || defined(__APPLE__)
#include <pthread.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>
#define MEM9700_POSIX 1
#endif

#define MEM9700_BLOCKS 8
#define MEM9700_PAGE 4096u

typedef struct
{
    void *volatile p;
    size_t bytes;
    const char *name;
    size_t mostPages; /* the most pages seen in RAM at once */
    size_t reserved;  /* port 9711: the whole range reserved (main RAM: the 256 MB window), 0 = bytes */
    volatile int idle;  /* port 9706: its owner said nothing uses it now (handed back to the system) */
    int idleLines;      /* port 9706: hand-back lines logged */
    int whoLocked;      /* port 9707: locked once after the hand-back, to name who uses it again */
} Block9700;

static Block9700 s_blocks9700[MEM9700_BLOCKS];
static uintptr_t s_codeBase9705 = 0, s_codeLo9705 = 0, s_codeHi9705 = 0; /* port 9705: the game's MIPS code pages (.text) */
static void *s_watched9704 = NULL; /* port 9704: the block made with a write watch (main RAM) */
static int s_ready9700 = 0, s_off9700 = 0, s_quiet9700 = 0, s_threadStarted9700 = 0;

static void setup9700(void)
{
    const char *off, *quiet;
    if (s_ready9700)
        return;
    off = getenv("PS2X_9700_OFF");
    quiet = getenv("PS2X_9700_QUIET");
    s_off9700 = off && off[0] == '1';
    s_quiet9700 = quiet && quiet[0] == '1';
    s_ready9700 = 1;
}

/* port 9702: where the game's own MIPS code ends (.text of SLUS_217.31: 0x100000-0x329F34). The ELF has one
   loadable segment for everything (code, VU microcode, data, bss), so the code region the loader notes runs to
   0x6B3000; past .text come the VU programs (.vutext, sent to the VUs by DMA) and the game's data, which are meant to
   be read. PS2X_9701_GUARD_END=<hex> for another end. */
static uint32_t codeEnd9702(void)
{
    static uint32_t s_end = 0u;
    if (!s_end)
    {
        const char *e = getenv("PS2X_9701_GUARD_END");
        s_end = e && *e ? (uint32_t)strtoul(e, NULL, 16) : 0x329F34u;
        if (!s_end)
            s_end = 0x329F34u;
    }
    return s_end;
}

/* ---- port 9701 / 9702: the page checks (Windows) ---- */
#if defined(MEM9700_WIN)
#define GUARD9701_REGIONS 512
#define GUARD9701_HITS 16384
#define CALLERS9702 128
typedef struct
{
    uintptr_t lo, hi;  /* the locked pages */
    uintptr_t ramBase; /* the block's host address, for the PS2 address in the log */
    const char *name;
    int code; /* 1: a code region (9701: each touch logged), 0: first-touch finder (9702: summed by place) */
} Guard9701;
typedef struct
{
    uintptr_t addr, rip;
    int kind;  /* 0 read, 1 write, 8 run, 2 opened for a file read (9702) */
    int guard; /* which region */
    unsigned secs;
    volatile LONG ready;
} Hit9701;
typedef struct
{
    uintptr_t rip;
    int guard;
    unsigned long pages, reads, writes, files;
    uintptr_t lo, hi;
    unsigned firstSecs;
} Caller9702;
static Guard9701 s_guards9701[GUARD9701_REGIONS];
static volatile LONG s_nGuards9701 = 0;
static volatile LONG s_armedAny9702 = 0;
static int s_guardOn9701 = 0, s_armed9701 = 0, s_first9702 = 0, s_firstArmed9702 = 0;
static size_t s_lockedPages9701 = 0, s_lockedPages9702 = 0;
static Hit9701 s_hits9701[GUARD9701_HITS];
static volatile LONG s_nHits9701 = 0;
static LONG s_printed9701 = 0;
static volatile LONG s_secs9702 = 0;
static Caller9702 s_callers9702[CALLERS9702];
static int s_nCallers9702 = 0;
static unsigned long s_codeTouched9701 = 0, s_firstTouched9702 = 0, s_lostCallers9702 = 0;

static void record9702(uintptr_t a, uintptr_t rip, int kind, int guard)
{
    const LONG slot = InterlockedIncrement(&s_nHits9701) - 1;
    if (slot < GUARD9701_HITS)
    {
        s_hits9701[slot].addr = a;
        s_hits9701[slot].rip = rip;
        s_hits9701[slot].kind = kind;
        s_hits9701[slot].guard = guard;
        s_hits9701[slot].secs = (unsigned)s_secs9702;
        MemoryBarrier();
        s_hits9701[slot].ready = 1;
    }
}

static LONG CALLBACK onFault9701(PEXCEPTION_POINTERS ep)
{
    const EXCEPTION_RECORD *er = ep->ExceptionRecord;
    LONG i, n;
    uintptr_t a;
    if (er->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || er->NumberParameters < 2)
        return EXCEPTION_CONTINUE_SEARCH;
    a = (uintptr_t)er->ExceptionInformation[1];
    n = s_nGuards9701;
    for (i = 0; i < n; ++i)
        if (a >= s_guards9701[i].lo && a < s_guards9701[i].hi)
        {
            DWORD old = 0;
            if (!VirtualProtect((void *)(a & ~(uintptr_t)(MEM9700_PAGE - 1u)), MEM9700_PAGE, PAGE_READWRITE, &old))
                return EXCEPTION_CONTINUE_SEARCH; /* (can't unlock it: let the crash handler say so) */
            record9702(a, (uintptr_t)er->ExceptionAddress, (int)er->ExceptionInformation[0], (int)i);
            return EXCEPTION_CONTINUE_EXECUTION; /* the page is open again: the same instruction runs again */
        }
    return EXCEPTION_CONTINUE_SEARCH;
}

static int addGuard9702(uintptr_t lo, uintptr_t hi, uintptr_t ramBase, const char *name, int code)
{
    if (hi <= lo || s_nGuards9701 >= GUARD9701_REGIONS)
        return 0;
    s_guards9701[s_nGuards9701].lo = lo;
    s_guards9701[s_nGuards9701].hi = hi;
    s_guards9701[s_nGuards9701].ramBase = ramBase;
    s_guards9701[s_nGuards9701].name = name;
    s_guards9701[s_nGuards9701].code = code;
    MemoryBarrier();
    InterlockedIncrement(&s_nGuards9701);
    return 1;
}

static void handler9702(void)
{
    static int s_added = 0;
    if (!s_added)
    {
        s_added = 1;
        AddVectoredExceptionHandler(1, onFault9701);
    }
}

/* 9701: lock the code regions noted so far (whole pages; 10 s after start, so start-up's own reads are done) */
static void arm9701(void)
{
    LONG i, n = s_nGuards9701;
    size_t pages = 0;
    int any = 0;
    handler9702();
    for (i = 0; i < n; ++i)
    {
        DWORD old = 0;
        const size_t len = s_guards9701[i].hi - s_guards9701[i].lo;
        if (!s_guards9701[i].code)
            continue;
        any = 1;
        if (len && VirtualProtect((void *)s_guards9701[i].lo, len, PAGE_NOACCESS, &old))
        {
            pages += len / MEM9700_PAGE;
            fprintf(stderr, "[mem] port 9701: code pages 0x%06llX-0x%06llX locked (%llu pages, the game's MIPS code only "
                            "(port 9702)): the first touch of each is logged\n",
                    (unsigned long long)(s_guards9701[i].lo - s_guards9701[i].ramBase),
                    (unsigned long long)(s_guards9701[i].hi - s_guards9701[i].ramBase),
                    (unsigned long long)(len / MEM9700_PAGE));
        }
        else
            fprintf(stderr, "[mem] port 9701: code region %ld couldn't be locked (error %lu)\n", (long)i,
                    (unsigned long)GetLastError());
    }
    if (!any)
        fprintf(stderr, "[mem] port 9701: code page check asked for (PS2X_9701_GUARD=1), but no code region was noted\n");
    s_lockedPages9701 = pages;
    s_armed9701 = 1;
    InterlockedExchange(&s_armedAny9702, 1);
}

/* 9702: lock every page of a block that nothing has touched yet (in runs of pages), so the first touch names who */
static size_t lockUntouched9702(void *base, size_t bytes, const char *name)
{
    typedef BOOL(WINAPI * Query)(HANDLE, PVOID, DWORD);
    static PSAPI_WORKING_SET_EX_INFORMATION s_info[1024];
    const Query query = (Query)(void *)GetProcAddress(GetModuleHandleA("kernel32.dll"), "K32QueryWorkingSetEx");
    const size_t pages = bytes / MEM9700_PAGE;
    size_t done = 0, locked = 0, runStart = (size_t)-1;
    if (!query)
        return 0;
    while (done < pages)
    {
        const size_t n = pages - done < 1024u ? pages - done : 1024u;
        size_t i;
        for (i = 0; i < n; ++i)
            s_info[i].VirtualAddress = (char *)base + (done + i) * MEM9700_PAGE;
        if (!query(GetCurrentProcess(), s_info, (DWORD)(n * sizeof s_info[0])))
            return locked;
        for (i = 0; i < n; ++i)
        {
            const size_t pg = done + i;
            const int untouched = !s_info[i].VirtualAttributes.Valid;
            const int last = pg + 1u == pages;
            if (untouched && runStart == (size_t)-1)
                runStart = pg;
            if (runStart != (size_t)-1 && (!untouched || last))
            {
                DWORD old = 0;
                const size_t endPg = untouched ? pg + 1u : pg;
                const uintptr_t lo = (uintptr_t)base + runStart * MEM9700_PAGE;
                const uintptr_t hi = (uintptr_t)base + endPg * MEM9700_PAGE;
                if (addGuard9702(lo, hi, (uintptr_t)base, name, 0) &&
                    VirtualProtect((void *)lo, hi - lo, PAGE_NOACCESS, &old))
                    locked += endPg - runStart;
                runStart = (size_t)-1;
            }
        }
        done += n;
    }
    return locked;
}

static void armFirst9702(void)
{
    int b;
    if (s_firstArmed9702)
        return;
    s_firstArmed9702 = 1;
    handler9702();
    for (b = 0; b < MEM9700_BLOCKS; ++b)
        if (s_blocks9700[b].p)
            s_lockedPages9702 += lockUntouched9702(s_blocks9700[b].p, s_blocks9700[b].bytes, s_blocks9700[b].name);
    InterlockedExchange(&s_armedAny9702, 1);
}

static Caller9702 *caller9702(uintptr_t rip, int guard)
{
    int i;
    for (i = 0; i < s_nCallers9702; ++i)
        if (s_callers9702[i].rip == rip && s_callers9702[i].guard == guard)
            return &s_callers9702[i];
    if (s_nCallers9702 == CALLERS9702)
        return NULL;
    memset(&s_callers9702[s_nCallers9702], 0, sizeof s_callers9702[0]);
    s_callers9702[s_nCallers9702].rip = rip;
    s_callers9702[s_nCallers9702].guard = guard;
    s_callers9702[s_nCallers9702].lo = ~(uintptr_t)0;
    return &s_callers9702[s_nCallers9702++];
}

static const char *where9702(uintptr_t rip, char *path, size_t size, uintptr_t *off)
{
    HMODULE mod = NULL;
    const char *base;
    strcpy(path, "?");
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCSTR)rip, &mod) && mod)
        GetModuleFileNameA(mod, path, (DWORD)size);
    base = strrchr(path, '\\');
    *off = rip - (mod ? (uintptr_t)mod : 0u);
    return base ? base + 1 : path;
}

/* the block name of a guard (the code guards say "code") */
static const char *guardName9702(int g)
{
    return g >= 0 && g < (int)s_nGuards9701 && s_guards9701[g].name ? s_guards9701[g].name : "code";
}

static void printHits9701(void)
{
    LONG n = s_nHits9701, i;
    if (n > GUARD9701_HITS)
        n = GUARD9701_HITS;
    for (i = s_printed9701; i < n; ++i)
    {
        const Hit9701 *h = &s_hits9701[i];
        const Guard9701 *g;
        if (!h->ready)
            break;
        s_printed9701 = i + 1;
        g = &s_guards9701[h->guard];
        if (g->code && h->kind != 2)
        {
            char path[MAX_PATH];
            uintptr_t off = 0;
            const char *mod = where9702(h->rip, path, sizeof path, &off);
            ++s_codeTouched9701;
            if (s_codeTouched9701 <= 512u)
                fprintf(stderr, "[mem] port 9701: code page touched: PS2 address 0x%06llX %s by %s+0x%llX\n",
                        (unsigned long long)(h->addr - g->ramBase),
                        h->kind == 1 ? "written" : (h->kind == 8 ? "run" : "read"), mod, (unsigned long long)off);
        }
        else
        {
            /* summed by place and block (the guard's block name: one entry per place and block) */
            int key = -1, k;
            Caller9702 *c;
            uintptr_t ps2 = h->addr - g->ramBase;
            for (k = 0; k < (int)s_nGuards9701; ++k)
                if (s_guards9701[k].ramBase == g->ramBase && !s_guards9701[k].code)
                {
                    key = k; /* (the block's first finder region stands for the block) */
                    break;
                }
            if (g->code)
                key = -1;
            else
                ++s_firstTouched9702;
            c = caller9702(h->rip, key);
            if (!c)
            {
                ++s_lostCallers9702;
                continue;
            }
            if (!c->pages)
                c->firstSecs = h->secs;
            ++c->pages;
            if (h->kind == 2)
                ++c->files;
            else if (h->kind == 1)
                ++c->writes;
            else
                ++c->reads;
            if (ps2 < c->lo)
                c->lo = ps2;
            if (ps2 > c->hi)
                c->hi = ps2;
        }
    }
}

/* 9702: the first-touch summary: who touched the pages nothing had touched yet, most pages first */
static void printCallers9702(void)
{
    int order[CALLERS9702], i, j, n = s_nCallers9702;
    if (!s_firstArmed9702)
        return;
    fprintf(stderr, "[mem] port 9702: first touch of %lu of %llu untouched PS2 memory pages so far, by %d places%s:\n",
            s_firstTouched9702, (unsigned long long)s_lockedPages9702, n,
            s_lostCallers9702 ? " (more places not listed)" : "");
    for (i = 0; i < n; ++i)
        order[i] = i;
    for (i = 1; i < n; ++i) /* (a few dozen places: a plain insertion sort) */
        for (j = i; j > 0 && s_callers9702[order[j]].pages > s_callers9702[order[j - 1]].pages; --j)
        {
            const int t = order[j];
            order[j] = order[j - 1];
            order[j - 1] = t;
        }
    for (i = 0; i < n && i < 24; ++i)
    {
        const Caller9702 *c = &s_callers9702[order[i]];
        char path[MAX_PATH];
        uintptr_t off = 0;
        const char *mod = where9702(c->rip, path, sizeof path, &off);
        fprintf(stderr, "[mem] port 9702:   %s+0x%llX: %lu pages (%.1f MB) of %s, PS2 0x%06llX-0x%06llX, %lu written, %lu read, "
                        "%lu file reads; first at %u s\n",
                mod, (unsigned long long)off, c->pages, c->pages * (double)MEM9700_PAGE / 1048576.0,
                guardName9702(c->guard), (unsigned long long)c->lo, (unsigned long long)c->hi, c->writes, c->reads,
                c->files, c->firstSecs);
    }
}
#endif

/* port 9705: note the game's MIPS code pages (.text) inside main RAM, to hand back after loading */
static void noteCode9705(void *p, size_t bytes)
{
    int b;
    for (b = 0; p && bytes && b < MEM9700_BLOCKS; ++b)
    {
        const uintptr_t bp = (uintptr_t)s_blocks9700[b].p;
        if (bp && (uintptr_t)p >= bp && (uintptr_t)p + bytes <= bp + s_blocks9700[b].bytes)
        {
            const uintptr_t lo = ((uintptr_t)p + MEM9700_PAGE - 1u) & ~(uintptr_t)(MEM9700_PAGE - 1u);
            uintptr_t hi = ((uintptr_t)p + bytes) & ~(uintptr_t)(MEM9700_PAGE - 1u);
            const uintptr_t end = (bp + codeEnd9702()) & ~(uintptr_t)(MEM9700_PAGE - 1u);
            if (hi > end)
                hi = end;
            if (hi > lo)
            {
                s_codeBase9705 = bp;
                s_codeLo9705 = lo;
                s_codeHi9705 = hi;
            }
            return;
        }
    }
}

void ps2xMemCodeRegion9701(void *p, size_t bytes)
{
#if defined(MEM9700_WIN)
    const char *g = getenv("PS2X_9701_GUARD");
    const char *f = getenv("PS2X_9702_FIRST");
    int b;
    setup9700();
    s_guardOn9701 = g && g[0] == '1';
    s_first9702 = f && f[0] == '1';
    noteCode9705(p, bytes); /* port 9705 */
    if (!p || !bytes)
        return;
    for (b = 0; b < MEM9700_BLOCKS; ++b) /* only inside one of our blocks (whole pages of its own) */
    {
        const uintptr_t bp = (uintptr_t)s_blocks9700[b].p;
        if (bp && (uintptr_t)p >= bp && (uintptr_t)p + bytes <= bp + s_blocks9700[b].bytes)
        {
            if (s_guardOn9701)
            {
                const uintptr_t lo = ((uintptr_t)p + MEM9700_PAGE - 1u) & ~(uintptr_t)(MEM9700_PAGE - 1u);
                uintptr_t hi = ((uintptr_t)p + bytes) & ~(uintptr_t)(MEM9700_PAGE - 1u);
                const uintptr_t end = (bp + codeEnd9702()) & ~(uintptr_t)(MEM9700_PAGE - 1u); /* port 9702 */
                if (hi > end)
                    hi = end;
                addGuard9702(lo, hi, bp, NULL, 1);
            }
            if (s_first9702) /* port 9702: the game is loaded: from here on, the first touch of each page is named */
                armFirst9702();
            return;
        }
    }
#else
    noteCode9705(p, bytes); /* port 9705 */
#endif
}

void ps2xMemOpen9702(void *dst, size_t bytes)
{
#if defined(MEM9700_WIN)
    LONG i, n;
    uintptr_t a, end;
    if (!s_armedAny9702 || !dst || !bytes)
        return; /* (the usual case: one load, nothing else) */
    a = (uintptr_t)dst & ~(uintptr_t)(MEM9700_PAGE - 1u);
    end = (uintptr_t)dst + bytes;
    n = s_nGuards9701;
    for (; a < end; a += MEM9700_PAGE)
        for (i = 0; i < n; ++i)
            if (a >= s_guards9701[i].lo && a < s_guards9701[i].hi)
            {
                MEMORY_BASIC_INFORMATION mbi;
                DWORD old = 0;
                if (VirtualQuery((void *)a, &mbi, sizeof mbi) && mbi.Protect == PAGE_NOACCESS &&
                    VirtualProtect((void *)a, MEM9700_PAGE, PAGE_READWRITE, &old))
                    record9702(a, (uintptr_t)__builtin_return_address(0), 2, (int)i);
                break;
            }
#else
    (void)dst;
    (void)bytes;
#endif
}

/* ---- pages really in RAM ---- */
static size_t pagesInRam9700(void *p, size_t bytes)
{
#if defined(MEM9700_WIN)
    typedef BOOL(WINAPI * Query)(HANDLE, PVOID, DWORD);
    static Query s_query = NULL;
    static int s_asked = 0;
    static PSAPI_WORKING_SET_EX_INFORMATION s_info[1024];
    size_t pages = bytes / MEM9700_PAGE, done = 0, in = 0;
    if (!s_asked)
    {
        s_asked = 1;
        s_query = (Query)(void *)GetProcAddress(GetModuleHandleA("kernel32.dll"), "K32QueryWorkingSetEx");
    }
    if (!s_query)
        return (size_t)-1;
    while (done < pages)
    {
        const size_t n = pages - done < 1024u ? pages - done : 1024u;
        size_t i;
        for (i = 0; i < n; ++i)
            s_info[i].VirtualAddress = (char *)p + (done + i) * MEM9700_PAGE;
        if (!s_query(GetCurrentProcess(), s_info, (DWORD)(n * sizeof s_info[0])))
            return (size_t)-1;
        for (i = 0; i < n; ++i)
            in += s_info[i].VirtualAttributes.Valid ? 1u : 0u;
        done += n;
    }
    return in;
#elif defined(MEM9700_POSIX)
    unsigned char vec[1024];
    const size_t pg = (size_t)sysconf(_SC_PAGESIZE);
    size_t pages = bytes / pg, done = 0, in = 0;
    while (done < pages)
    {
        const size_t n = pages - done < sizeof vec ? pages - done : sizeof vec;
        size_t i;
        if (mincore((char *)p + done * pg, n * pg, (void *)vec) != 0)
            return (size_t)-1;
        for (i = 0; i < n; ++i)
            in += vec[i] & 1u;
        done += n;
    }
    return in * (pg / MEM9700_PAGE);
#else
    (void)p;
    (void)bytes;
    return (size_t)-1;
#endif
}

static void report9700(void)
{
    char line[512];
    int n = 0, b, any = 0;
    for (b = 0; b < MEM9700_BLOCKS && n < (int)sizeof line; ++b)
    {
        Block9700 *k = &s_blocks9700[b];
        size_t in;
        if (!k->p)
            continue;
        in = pagesInRam9700(k->p, k->bytes);
        if (in == (size_t)-1)
            return; /* the system can't say here */
        if (in > k->mostPages)
            k->mostPages = in;
        n += snprintf(line + n, sizeof line - n, "%s%s %.1f of %.0f MB (most %.1f)", any ? ", " : "", k->name,
                      in * (double)MEM9700_PAGE / 1048576.0, k->bytes / 1048576.0,
                      k->mostPages * (double)MEM9700_PAGE / 1048576.0);
        any = 1;
    }
    if (any)
        fprintf(stderr, "[mem] port 9700: PS2 memory really in RAM: %s\n", line);
}

/* ---- port 9705: hand the game's MIPS code pages back ---- */
static void trim9705(void)
{
    static int s_asked = 0, s_off = 0, s_lines = 0;
    void *p;
    size_t bytes, before, after;
    if (!s_asked)
    {
        const char *off = getenv("PS2X_9705_OFF");
        s_asked = 1;
        s_off = off && off[0] == '1';
        if (s_off)
            fprintf(stderr, "[mem] port 9705: off (PS2X_9705_OFF=1): the game's MIPS code stays in RAM\n");
    }
    if (s_off || !s_codeHi9705 || s_codeHi9705 <= s_codeLo9705)
        return;
#if defined(MEM9700_WIN)
    if (s_guardOn9701)
        return; /* the code page check (9701) is measuring these pages: leave them to it */
#endif
    p = (void *)s_codeLo9705;
    bytes = (size_t)(s_codeHi9705 - s_codeLo9705);
    before = pagesInRam9700(p, bytes);
    if (before == 0u)
        return; /* nothing came back since the last time */
#if defined(MEM9700_WIN)
    /* Unlocking pages that were never locked takes them out of the program's RAM (working set); the content stays
       (the system keeps it, in its page file if it needs the RAM), so a read later just brings the page back. */
    VirtualUnlock(p, bytes);
#elif defined(MEM9700_POSIX) && defined(MADV_PAGEOUT)
    madvise(p, bytes, MADV_PAGEOUT); /* Linux 5.4+: same, content kept (swap) */
#else
    return;
#endif
    after = pagesInRam9700(p, bytes);
    if (s_lines < 8 && before != (size_t)-1)
    {
        ++s_lines;
        fprintf(stderr, "[mem] port 9705: the game's MIPS code (0x%06X-0x%06X, %.1f MB) handed back to the system: "
                        "%.1f MB in RAM before, %.1f MB after (the content is kept; nothing reads it now: 9701-9704)%s\n",
                (unsigned)(s_codeLo9705 - s_codeBase9705), (unsigned)(s_codeHi9705 - s_codeBase9705),
                bytes / 1048576.0, before * (double)MEM9700_PAGE / 1048576.0,
                after == (size_t)-1 ? 0.0 : after * (double)MEM9700_PAGE / 1048576.0,
                s_lines > 1 ? " (again: something read it since)" : "");
    }
}

/* ---- port 9706: hand back whole blocks their owner no longer uses (GS memory with the GS front end off) ---- */
static int off9706(void)
{
    static int s_asked = 0, s_off = 0;
    if (!s_asked)
    {
        const char *off = getenv("PS2X_9706_OFF");
        s_asked = 1;
        s_off = off && off[0] == '1';
    }
    return s_off;
}

void ps2xMemBlockIdle9706(const char *name)
{
    int b;
    if (!name || off9706())
        return;
    for (b = 0; b < MEM9700_BLOCKS; ++b)
        if (s_blocks9700[b].p && s_blocks9700[b].name && strcmp(s_blocks9700[b].name, name) == 0)
            s_blocks9700[b].idle = 1;
}

static void trim9706(void)
{
    int b;
    if (off9706())
        return;
#if defined(MEM9700_WIN)
    if (s_guardOn9701 || s_first9702)
        return; /* the 9701 / 9702 checks are measuring the pages: leave them to it */
#endif
    for (b = 0; b < MEM9700_BLOCKS; ++b)
    {
        Block9700 *k = &s_blocks9700[b];
        size_t before, after;
        if (!k->p || !k->idle)
            continue;
        before = pagesInRam9700(k->p, k->bytes);
        if (before == 0u)
            continue;
#if defined(MEM9700_WIN)
        VirtualUnlock(k->p, k->bytes); /* out of the program's RAM; the system keeps the content (as 9705) */
#elif defined(MEM9700_POSIX) && defined(MADV_PAGEOUT)
        madvise(k->p, k->bytes, MADV_PAGEOUT);
#else
        return;
#endif
        after = pagesInRam9700(k->p, k->bytes);
        if (k->idleLines < 8 && before != (size_t)-1)
        {
            ++k->idleLines;
            fprintf(stderr, "[mem] port 9706: %s (%.0f MB) not used now (its owner said so), handed back to the system: "
                            "%.1f MB in RAM before, %.1f MB after (the content is kept: a rare read still works)%s\n",
                    k->name, k->bytes / 1048576.0, before * (double)MEM9700_PAGE / 1048576.0,
                    after == (size_t)-1 ? 0.0 : after * (double)MEM9700_PAGE / 1048576.0,
                    k->idleLines > 1 ? " (again: something used it since)" : "");
        }
#if defined(MEM9700_WIN)
        if (!k->whoLocked) /* port 9707 (test only, PS2X_9707_WHO=1): who uses the handed-back block again? */
        {
            const char *who = getenv("PS2X_9707_WHO");
            DWORD old = 0;
            k->whoLocked = 1;
            if (who && who[0] == '1' && (after == 0u || after == (size_t)-1))
            {
                handler9702();
                if (addGuard9702((uintptr_t)k->p, (uintptr_t)k->p + k->bytes, (uintptr_t)k->p, k->name, 0) &&
                    VirtualProtect(k->p, k->bytes, PAGE_NOACCESS, &old))
                {
                    s_lockedPages9702 += k->bytes / MEM9700_PAGE;
                    s_firstArmed9702 = 1; /* the 9702 list (every 30 s) names each place that touches it first */
                    InterlockedExchange(&s_armedAny9702, 1);
                    fprintf(stderr, "[mem] port 9707: %s locked after the hand-back: the 9702 lines below name what "
                                    "touches it again (PS2X_9707_WHO=1, test only)\n", k->name);
                }
            }
        }
#endif
    }
}

/* ---- port 9708: freed game heap pages given back ---- */
static volatile unsigned long s_frees9708 = 0, s_pages9708 = 0;
static int s_state9708 = 0; /* 0 not asked, 1 on, -1 off */

void ps2xMemHeapFreed9708(const uint8_t *rdram, uint32_t chunk, uint32_t chunkEnd, uint32_t freedLo, uint32_t freedHi)
{
    int b;
    uint32_t lo, hi;
    const uint8_t *base = NULL;
    size_t bytes = 0;
    if (s_state9708 == 0)
    {
        const char *off = getenv("PS2X_9708_OFF");
        s_state9708 = off && off[0] == '1' ? -1 : 1;
        fprintf(stderr, "[mem] port 9708: %s\n",
                s_state9708 == 1 ? "freed game heap pages (malloc's free chunks, 16 KB and up) are given back to the system "
                                   "(PS2X_9708_OFF=1: kept)"
                                 : "off (PS2X_9708_OFF=1): freed game heap pages stay in RAM");
    }
    if (s_state9708 != 1 || !rdram)
        return;
#if defined(MEM9700_WIN)
    if (s_armedAny9702)
        return; /* the 9701 / 9702 checks have pages locked: leave them alone */
#endif
    for (b = 0; b < MEM9700_BLOCKS; ++b) /* only inside main RAM made by 9700 */
        if (s_blocks9700[b].p == (const void *)rdram)
        {
            base = rdram;
            bytes = s_blocks9700[b].bytes;
            break;
        }
    if (!base)
        return;
    /* the pages that overlap the chunk just freed and lie whole inside the free chunk it ends in, after that chunk's
       16 header bytes (prev_size, size, fd, bk); the footer is the next chunk's first word, past chunkEnd */
    lo = freedLo & ~(MEM9700_PAGE - 1u);
    if (lo < chunk + 16u)
        lo = chunk + 16u;
    lo = (lo + MEM9700_PAGE - 1u) & ~(MEM9700_PAGE - 1u);
    hi = (freedHi + MEM9700_PAGE - 1u) & ~(MEM9700_PAGE - 1u);
    if (hi > chunkEnd)
        hi = chunkEnd;
    hi &= ~(MEM9700_PAGE - 1u);
    if (chunkEnd <= chunk || hi > bytes || hi < lo || hi - lo < 4u * MEM9700_PAGE)
        return;
    {
        void *p = (void *)(base + lo);
        const size_t n = (size_t)(hi - lo);
#if defined(MEM9700_WIN)
        /* MEM_RESET: the content is no longer needed (no page file write); unlocking takes the pages out of the
           program's RAM now. The pages stay usable: the next write just gets a fresh page. */
        if (!VirtualAlloc(p, n, MEM_RESET, PAGE_READWRITE))
            return;
        VirtualUnlock(p, n);
#elif defined(MEM9700_POSIX)
#if defined(MADV_FREE)
        if (madvise(p, n, MADV_FREE) != 0) /* freed lazily: the content stays until the system needs the RAM */
            return;
#else
        if (madvise(p, n, MADV_DONTNEED) != 0) /* private memory: reads as zero from here */
            return;
#endif
#else
        return;
#endif
        ++s_frees9708;
        s_pages9708 += (unsigned long)(n / MEM9700_PAGE);
    }
}

/* ---- port 9709: who asks for a GS memory read-back (log only) ---- */
void ps2xMemStackLine9709(const char *what)
{
    static volatile long s_calls = 0;
    static int s_asked = 0, s_off = 0;
    long n;
    if (!s_asked)
    {
        const char *off = getenv("PS2X_9709_OFF");
        s_asked = 1;
        s_off = off && off[0] == '1';
    }
    if (s_off || !what)
        return;
#if defined(MEM9700_WIN)
    n = InterlockedIncrement(&s_calls);
#else
    n = ++s_calls;
#endif
#if defined(MEM9700_WIN)
    {
        /* port 9710: one line for each different set of callers (up to 32 sets), then every 100th call of a set;
           9709's "first 12" were all the GPU self-test at start, and the later fills went unnamed */
        static uintptr_t s_keys[32];
        static long s_seen[32];
        static int s_nKeys = 0;
        void *frames[14];
        char line[1600], path[MAX_PATH];
        const USHORT got = RtlCaptureStackBackTrace(1, 14, frames, NULL);
        uintptr_t key = 0;
        int k;
        USHORT j;
        for (j = 0; j < got && j < 6; ++j)
            key = key * 31u + (uintptr_t)frames[j];
        for (k = 0; k < s_nKeys && s_keys[k] != key; ++k)
            ;
        if (k == s_nKeys)
        {
            if (s_nKeys == 32)
                return;
            s_keys[s_nKeys++] = key;
        }
        if (++s_seen[k] != 1 && s_seen[k] % 100 != 0)
            return;
        int len = snprintf(line, sizeof line, "[mem] port 9709: %s (call %ld, at %ld s; caller set %d seen %ld times); "
                                              "callers:", what, n, (long)s_secs9702, k + 1, s_seen[k]);
        USHORT i;
        for (i = 0; i < got && len < (int)sizeof line - 64; ++i)
        {
            uintptr_t off = 0;
            const char *mod = where9702((uintptr_t)frames[i], path, sizeof path, &off);
            len += snprintf(line + len, sizeof line - len, " %s+0x%llX", mod, (unsigned long long)off);
        }
        fprintf(stderr, "%s\n", line);
        fflush(stderr);
    }
#else
    if (n > 12 && n % 100 != 0)
        return;
    fprintf(stderr, "[mem] port 9709: %s (call %ld)\n", what, n);
#endif
}

static void tick9700(unsigned secs)
{
    const int every30 = secs >= 10u && secs % 30u == 10u;
#if defined(MEM9700_WIN)
    InterlockedExchange(&s_secs9702, (LONG)secs);
#endif
    if (secs == 10u)
    {
        int b, n = 0;
        for (b = 0; b < MEM9700_BLOCKS; ++b)
            n += s_blocks9700[b].p != NULL;
        fprintf(stderr, "[mem] port 9700: %d PS2 memory blocks come zeroed from the system (no memset): they use RAM only "
                        "where the game writes%s\n", n, s_quiet9700 ? "" : "; how much, here every 30 s");
#if defined(MEM9700_WIN)
        if (s_guardOn9701)
            arm9701();
#endif
    }
#if defined(MEM9700_WIN)
    if (s_armedAny9702)
        printHits9701();
    if (s_armed9701 && every30)
        fprintf(stderr, "[mem] port 9701: %lu of %llu locked code pages touched so far\n", s_codeTouched9701,
                (unsigned long long)s_lockedPages9701);
    if (s_firstArmed9702 && (secs == 3u || every30))
        printCallers9702();
#endif
    if (secs >= 20u && secs % 30u == 20u) /* port 9705: at 20 s, then every 30 s if pages came back */
    {
        trim9705();
        trim9706(); /* port 9706 */
    }
    if (every30 && s_frees9708)
        fprintf(stderr, "[mem] port 9708: %lu game heap frees gave back %.1f MB so far (a page comes back when the game "
                        "uses it again)\n", s_frees9708, s_pages9708 * (double)MEM9700_PAGE / 1048576.0);
    if (!s_quiet9700 && every30)
        report9700();
    if (every30 || secs == 3u)
        fflush(stderr);
}

#if defined(MEM9700_WIN)
static DWORD WINAPI thread9700(LPVOID arg)
{
    unsigned secs = 0;
    (void)arg;
    for (;;)
    {
        Sleep(1000);
        tick9700(++secs);
    }
    return 0;
}
#elif defined(MEM9700_POSIX)
static void *thread9700(void *arg)
{
    unsigned secs = 0;
    (void)arg;
    for (;;)
    {
        struct timespec ts = {1, 0};
        nanosleep(&ts, NULL);
        tick9700(++secs);
    }
    return NULL;
}
#endif

static void startThread9700(void)
{
    if (s_threadStarted9700)
        return;
    s_threadStarted9700 = 1;
#if defined(MEM9700_WIN)
    {
        HANDLE h = CreateThread(NULL, 64 * 1024, thread9700, NULL, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
        if (h)
        {
            SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL);
            CloseHandle(h);
        }
    }
#elif defined(MEM9700_POSIX)
    {
        pthread_t t;
        pthread_attr_t at;
        pthread_attr_init(&at);
        pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
        pthread_attr_setstacksize(&at, 64 * 1024);
        pthread_create(&t, &at, thread9700, NULL);
        pthread_attr_destroy(&at);
    }
#endif
}

/* ---- the blocks ---- */
void *ps2xMemBlockAlloc9700(size_t bytes, const char *name)
{
    void *p = NULL;
    int b;
    size_t reservedBytes = 0;
    /* port 9711: main RAM is the bottom of the 256 MB window (PS2X_9711_OFF=1: a plain 32 MB block as before) */
    const char *off9711 = getenv("PS2X_9711_OFF");
    const int window = name && strcmp(name, "main RAM") == 0 && !(off9711 && off9711[0] == '1');
    const size_t reserve = (size_t)256u * 1024u * 1024u;
    setup9700();
    if (s_off9700 || bytes == 0)
        return NULL;
    for (b = 0; b < MEM9700_BLOCKS && s_blocks9700[b].p; ++b)
    {
    }
    if (b == MEM9700_BLOCKS)
        return NULL;
#if defined(MEM9700_WIN)
    /* zeroed pages, in RAM when written. port 9704: main RAM also with a write watch, so a search of all of it can
       pass over the pages the game never wrote (all zeros) without reading them into RAM */
    {
        const char *ww = getenv("PS2X_9704_OFF");
        const int watch = name && strcmp(name, "main RAM") == 0 && !(ww && ww[0] == '1');
        if (window && reserve > bytes) /* port 9711: the window: reserved whole, main RAM committed at its bottom */
        {
            p = VirtualAlloc(NULL, reserve, MEM_RESERVE | (watch ? MEM_WRITE_WATCH : 0), PAGE_READWRITE);
            if (!p && watch)
                p = VirtualAlloc(NULL, reserve, MEM_RESERVE, PAGE_READWRITE);
            else if (p && watch)
                s_watched9704 = p;
            if (p && !VirtualAlloc(p, bytes, MEM_COMMIT, PAGE_READWRITE))
            {
                VirtualFree(p, 0, MEM_RELEASE);
                if (s_watched9704 == p)
                    s_watched9704 = NULL;
                p = NULL;
            }
            if (p)
                reservedBytes = reserve;
        }
        if (!p)
        {
            p = VirtualAlloc(NULL, bytes, MEM_RESERVE | MEM_COMMIT | (watch ? MEM_WRITE_WATCH : 0), PAGE_READWRITE);
            if (!p && watch)
                p = VirtualAlloc(NULL, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
            else if (p && watch)
                s_watched9704 = p;
        }
    }
#elif defined(MEM9700_POSIX)
    if (window && reserve > bytes) /* port 9711: reserved whole (no access), main RAM opened at its bottom */
    {
        p = mmap(NULL, reserve, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
        if (p == MAP_FAILED)
            p = NULL;
        else if (mprotect(p, bytes, PROT_READ | PROT_WRITE) != 0)
        {
            munmap(p, reserve);
            p = NULL;
        }
        else
            reservedBytes = reserve;
    }
    if (!p)
    {
        p = mmap(NULL, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == MAP_FAILED)
            p = NULL;
    }
#else
    p = calloc(1, bytes);
#endif
    if (!p)
        return NULL;
    s_blocks9700[b].bytes = bytes;
    s_blocks9700[b].reserved = reservedBytes;
    if (reservedBytes)
        fprintf(stderr, "[mem] port 9711: %s is the bottom %.0f MB of a %.0f MB window (guest 0x%08X-0x%08X kept for "
                        "native arenas; PS2X_9711_OFF=1: a plain block)\n",
                name, bytes / 1048576.0, reservedBytes / 1048576.0, (unsigned)bytes, (unsigned)(reservedBytes - 1u));
    s_blocks9700[b].name = name ? name : "block";
    s_blocks9700[b].mostPages = 0;
    s_blocks9700[b].p = p;
    startThread9700();
    return p;
}

/* port 9713 (full rewrite path, step 2): more of main RAM's window opened for use. newBytes counts from the block's
   start (the 32 MB of PS2 RAM first, then the game heap the window now holds); never past the reserved range. The new
   pages are zero and only take RAM once written. Returns 1 when the block is at least newBytes long. */
/* port 9711 / 9713: the part of main RAM's window guest addresses reach (runtime/ps2_memory_constants.h) */
uint32_t g_ps2xRamBytes9711 = 32u * 1024u * 1024u;

int ps2xMemWindowGrow9713(const void *p, size_t newBytes)
{
    int b;
    if (!p)
        return 0;
    for (b = 0; b < MEM9700_BLOCKS; ++b)
    {
        size_t old;
        if (s_blocks9700[b].p != p)
            continue;
        old = s_blocks9700[b].bytes;
        newBytes = (newBytes + MEM9700_PAGE - 1u) & ~(size_t)(MEM9700_PAGE - 1u);
        if (newBytes <= old)
            return 1;
        if (!s_blocks9700[b].reserved || newBytes > s_blocks9700[b].reserved)
            return 0;
#if defined(MEM9700_WIN)
        if (!VirtualAlloc((char *)p + old, newBytes - old, MEM_COMMIT, PAGE_READWRITE))
            return 0;
#elif defined(MEM9700_POSIX)
        if (mprotect((char *)p + old, newBytes - old, PROT_READ | PROT_WRITE) != 0)
            return 0;
#else
        return 0;
#endif
        s_blocks9700[b].bytes = newBytes;
        fprintf(stderr, "[mem] port 9713: %s window now %.1f MB in use (guest 0x%08X-0x%08X added)\n",
                s_blocks9700[b].name, newBytes / 1048576.0, (unsigned)old, (unsigned)(newBytes - 1u));
        return 1;
    }
    return 0;
}

int ps2xMemBlockFree9700(void *p)
{
    int b;
    if (!p)
        return 0;
    for (b = 0; b < MEM9700_BLOCKS; ++b)
        if (s_blocks9700[b].p == p)
        {
            const size_t bytes = s_blocks9700[b].reserved ? s_blocks9700[b].reserved : s_blocks9700[b].bytes; /* 9711 */
            s_blocks9700[b].p = NULL;
            s_blocks9700[b].reserved = 0;
            if (s_watched9704 == p)
                s_watched9704 = NULL;
#if defined(MEM9700_WIN)
            {
                LONG i;
                for (i = 0; i < s_nGuards9701; ++i) /* (a block going away: its pages are no longer checked) */
                    if (s_guards9701[i].ramBase == (uintptr_t)p)
                        s_guards9701[i].lo = s_guards9701[i].hi = 0;
            }
            (void)bytes;
            VirtualFree(p, 0, MEM_RELEASE);
#elif defined(MEM9700_POSIX)
            munmap(p, bytes);
#else
            (void)bytes;
            free(p);
#endif
            return 1;
        }
    return 0;
}

/* ---- port 9703: the game's calls found in a table, not by reading the old MIPS code ---- */
typedef struct
{
    uint32_t word; /* the jal instruction */
    uint32_t site; /* its PS2 address */
} Jal9703;
static Jal9703 *s_jals9703 = NULL;
static size_t s_nJals9703 = 0;
static uint32_t s_lo9703 = 0, s_hi9703 = 0;
static int s_state9703 = 0; /* 0 not built, 1 built, -1 off or failed */

static int cmpJal9703(const void *a, const void *b)
{
    const Jal9703 *x = (const Jal9703 *)a, *y = (const Jal9703 *)b;
    if (x->word != y->word)
        return x->word < y->word ? -1 : 1;
    return x->site < y->site ? -1 : (x->site > y->site ? 1 : 0);
}

static int build9703(const uint8_t *rdram)
{
    const char *off = getenv("PS2X_9703_OFF");
    uint32_t a, n = 0, k = 0;
    if (off && off[0] == '1')
    {
        fprintf(stderr, "[decomp] port 9703: off (PS2X_9703_OFF=1): call sites found by reading the game's MIPS code\n");
        return -1;
    }
    /* the code, the VU programs after it and 64 KB more: every place the old search could reach from a function in the
       code (it reads up to the next function, at most 64 KB) */
    s_lo9703 = 0x100000u;
    s_hi9703 = codeEnd9702() + 0x10000u;
    for (a = s_lo9703; a < s_hi9703; a += 4u)
    {
        uint32_t w;
        memcpy(&w, rdram + a, 4);
        n += (w >> 26) == 3u;
    }
    s_jals9703 = (Jal9703 *)malloc((n ? n : 1u) * sizeof *s_jals9703);
    if (!s_jals9703)
        return -1;
    for (a = s_lo9703; a < s_hi9703 && k < n; a += 4u)
    {
        uint32_t w;
        memcpy(&w, rdram + a, 4);
        if ((w >> 26) == 3u)
        {
            s_jals9703[k].word = w;
            s_jals9703[k].site = a;
            ++k;
        }
    }
    s_nJals9703 = k;
    qsort(s_jals9703, s_nJals9703, sizeof *s_jals9703, cmpJal9703);
    fprintf(stderr, "[decomp] port 9703: %llu game calls (jal) in a table of %.0f KB: call sites are found there, not by "
                    "reading the old MIPS code (0x%06X-0x%06X)\n",
            (unsigned long long)s_nJals9703, s_nJals9703 * sizeof *s_jals9703 / 1024.0, (unsigned)s_lo9703,
            (unsigned)s_hi9703);
    return 1;
}

int ps2xJalSites9703(const uint8_t *rdram, uint32_t from, uint32_t end, uint32_t jal, uint32_t *site, uint32_t *found)
{
    size_t lo = 0, hi;
    if (s_state9703 == 0)
        s_state9703 = rdram ? build9703(rdram) : -1;
    if (s_state9703 != 1 || from < s_lo9703 || end > s_hi9703 || (jal >> 26) != 3u)
        return 0; /* not covered: the caller reads the code as before */
    hi = s_nJals9703;
    while (lo < hi) /* the first entry for this jal at or after `from` */
    {
        const size_t mid = lo + (hi - lo) / 2u;
        if (s_jals9703[mid].word < jal || (s_jals9703[mid].word == jal && s_jals9703[mid].site < from))
            lo = mid + 1u;
        else
            hi = mid;
    }
    *found = 0u;
    for (; lo < s_nJals9703 && s_jals9703[lo].word == jal && s_jals9703[lo].site < end; ++lo)
    {
        *site = s_jals9703[lo].site;
        ++*found;
    }
    return 1;
}

/* ---- port 9704: which pages of main RAM were ever written ---- */
int ps2xMemWrittenMap9704(const void *p, size_t bytes, unsigned char *map, size_t mapPages)
{
#if defined(MEM9700_WIN)
    static void **s_addrs = NULL;
    static size_t s_cap = 0;
    ULONG_PTR count;
    ULONG gran = 0;
    size_t i, pages = bytes / MEM9700_PAGE;
    if (!s_watched9704 || p != s_watched9704 || !map || mapPages < pages)
        return 0;
    if (s_cap < pages)
    {
        void **n = (void **)realloc(s_addrs, pages * sizeof *s_addrs);
        if (!n)
            return 0;
        s_addrs = n;
        s_cap = pages;
    }
    count = (ULONG_PTR)pages;
    if (GetWriteWatch(0, (PVOID)p, bytes, s_addrs, &count, &gran) != 0 || gran != MEM9700_PAGE)
        return 0;
    memset(map, 0, pages);
    for (i = 0; i < (size_t)count; ++i)
    {
        const size_t pg = (size_t)(((uintptr_t)s_addrs[i] - (uintptr_t)p) / MEM9700_PAGE);
        if (pg < pages)
            map[pg] = 1u;
    }
    return 1;
#else
    (void)p;
    (void)bytes;
    (void)map;
    (void)mapPages;
    return 0;
#endif
}
