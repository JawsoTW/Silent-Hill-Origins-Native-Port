/* port 9980: see ps2x_cpu_9980.h */
#if !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE /* pthread_setname_np, clock_gettime */
#endif
#include "ps2x_cpu_9980.h"
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <tlhelp32.h>
#else
#include <dirent.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#endif

#if defined(PS2X_TRACY) && defined(TRACY_ENABLE)
#include <tracy/TracyC.h>
#define TRACY9980 1
#else
#define TRACY9980 0
#endif

/* ---- clock ---- */
long long ps2xCpu9980NowNs(void)
{
#ifdef _WIN32
    static LARGE_INTEGER freq;
    LARGE_INTEGER c;
    if (freq.QuadPart == 0)
        QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&c);
    /* (split so the multiply can't overflow at 10 MHz counters after days) */
    return (long long)(c.QuadPart / freq.QuadPart) * 1000000000LL +
           (long long)(c.QuadPart % freq.QuadPart) * 1000000000LL / freq.QuadPart;
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000000000LL + t.tv_nsec;
#endif
}

/* ---- switch ---- */
static atomic_int s_on9980 = 0; /* 0 unknown, 1 on, -1 off */
int ps2xCpu9980On(void)
{
    int s = atomic_load_explicit(&s_on9980, memory_order_relaxed);
    if (s == 0)
    {
        const char *e = getenv("PS2X_9980_OFF");
        s = (e && e[0] && e[0] != '0') ? -1 : 1;
        atomic_store_explicit(&s_on9980, s, memory_order_relaxed);
        fprintf(stderr, "[cpu] port 9980: CPU time by thread and by part, a line every 10 s %s\n",
                s > 0 ? "(on; PS2X_9980_OFF=1: off)" : "(off: PS2X_9980_OFF=1)");
    }
    return s > 0;
}

/* ---- parts ---- */
static const char *const kPartName9980[PS2X_9980_PARTS] = {
    "game: waiting for vblank (pacing)", "game: file reads", "game: draw list recording",
    "game: waiting for a model conversion", "window: taking the game frame", "window: waiting for the draw-list lock",
    "jobs: list shared out", "jobs: caller waiting for workers"};
static atomic_llong s_ns9980[PS2X_9980_PARTS];
static atomic_llong s_n9980[PS2X_9980_PARTS];

#if TRACY9980
static const struct ___tracy_source_location_data s_loc9980[PS2X_9980_PARTS] = {
    {"game: pacing wait", "ps2xCpu9980", "ps2x_cpu_9980.c", 1, 0x404040},
    {"game: file read", "ps2xCpu9980", "ps2x_cpu_9980.c", 2, 0x2080C0},
    {"game: draw list recording", "ps2xCpu9980", "ps2x_cpu_9980.c", 3, 0xC08020},
    {"game: waiting for conversion", "ps2xCpu9980", "ps2x_cpu_9980.c", 4, 0xC02020},
    {"window: take game frame", "ps2xCpu9980", "ps2x_cpu_9980.c", 5, 0x20A040},
    {"window: draw-list lock wait", "ps2xCpu9980", "ps2x_cpu_9980.c", 6, 0xC02020},
    {"jobs: list", "ps2xCpu9980", "ps2x_cpu_9980.c", 7, 0x8040C0},
    {"jobs: caller wait", "ps2xCpu9980", "ps2x_cpu_9980.c", 8, 0xC02020}};
#endif

void ps2xCpu9980Begin(Ps2xSpan9980 *s, int part)
{
    s->t0 = 0;
    s->part = part;
    s->zid = 0;
    s->zon = 0;
    if (part < 0 || part >= PS2X_9980_PARTS || !ps2xCpu9980On())
        return;
#if TRACY9980
    {
        TracyCZoneCtx z = ___tracy_emit_zone_begin(&s_loc9980[part], 1);
        s->zid = z.id;
        s->zon = z.active;
    }
#endif
    s->t0 = ps2xCpu9980NowNs();
}

void ps2xCpu9980End(Ps2xSpan9980 *s)
{
    if (s->t0 == 0)
        return;
    {
        const long long ns = ps2xCpu9980NowNs() - s->t0;
        atomic_fetch_add_explicit(&s_ns9980[s->part], ns > 0 ? ns : 0, memory_order_relaxed);
        atomic_fetch_add_explicit(&s_n9980[s->part], 1, memory_order_relaxed);
    }
#if TRACY9980
    {
        TracyCZoneCtx z;
        z.id = s->zid;
        z.active = s->zon;
        ___tracy_emit_zone_end(z);
    }
#endif
    s->t0 = 0;
}

void ps2xCpu9980Add(int part, long long ns)
{
    if (part < 0 || part >= PS2X_9980_PARTS || ns <= 0 || !ps2xCpu9980On())
        return;
    atomic_fetch_add_explicit(&s_ns9980[part], ns, memory_order_relaxed);
    atomic_fetch_add_explicit(&s_n9980[part], 1, memory_order_relaxed);
}

/* ---- thread names ---- */
void ps2xCpu9980Name(const char *name)
{
    if (!name || !*name)
        return;
#if TRACY9980
    ___tracy_set_thread_name(name);
#endif
#ifdef _WIN32
    {
        typedef HRESULT(WINAPI * SetDesc9980)(HANDLE, PCWSTR);
        SetDesc9980 set = NULL;
        const FARPROC p = GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetThreadDescription");
        wchar_t w[64];
        if (p)
            memcpy(&set, &p, sizeof set);
        if (set && MultiByteToWideChar(CP_UTF8, 0, name, -1, w, 64) > 0)
            set(GetCurrentThread(), w);
    }
#elif defined(__linux__)
    {
        char n[16];
        strncpy(n, name, 15);
        n[15] = 0;
        pthread_setname_np(pthread_self(), n);
    }
#endif
}

/* ---- per-frame counts and plots ---- */
static atomic_llong s_frames9980 = 0, s_pictures9980 = 0;
static long long s_frameNs9980 = 0, s_frameWait9980 = 0; /* game thread only */
static atomic_int s_logStarted9980 = 0;
static void startLog9980(void);

void ps2xCpu9980WindowPicture(void)
{
    if (ps2xCpu9980On())
        atomic_fetch_add_explicit(&s_pictures9980, 1, memory_order_relaxed);
}

void ps2xCpu9980GameFrame(void)
{
    if (!ps2xCpu9980On())
        return;
    atomic_fetch_add_explicit(&s_frames9980, 1, memory_order_relaxed);
    {
        const long long now = ps2xCpu9980NowNs();
        const long long wait = atomic_load_explicit(&s_ns9980[PS2X_9980_G_PACING], memory_order_relaxed);
        if (s_frameNs9980 != 0)
        {
            const double wallMs = (double)(now - s_frameNs9980) / 1e6, waitMs = (double)(wait - s_frameWait9980) / 1e6;
            (void)wallMs;
            (void)waitMs;
#if TRACY9980
            ___tracy_emit_plot("game busy ms", wallMs - waitMs > 0.0 ? wallMs - waitMs : 0.0);
            ___tracy_emit_plot("game wait ms", waitMs);
#endif
        }
        s_frameNs9980 = now;
        s_frameWait9980 = wait;
    }
    if (atomic_load_explicit(&s_logStarted9980, memory_order_relaxed) == 0)
    {
        int expect = 0;
        if (atomic_compare_exchange_strong(&s_logStarted9980, &expect, 1))
            startLog9980();
    }
}

/* ---- CPU time of every thread ---- */
enum
{
    kThreads9980 = 256,
    kGroups9980 = 48
};
typedef struct
{
    unsigned long id;
    unsigned long long cpuNs;
    int seen; /* in the newest walk */
    char name[48];
} Th9980;
static Th9980 s_th9980[kThreads9980];
static int s_nth9980 = 0;

/* the walk's view of one thread: its id, name and CPU time so far */
typedef void (*ThFn9980)(unsigned long id, const char *name, unsigned long long cpuNs, void *ctx);

#ifdef _WIN32
static unsigned long long ft9980(FILETIME f) { return (((unsigned long long)f.dwHighDateTime << 32) | f.dwLowDateTime) * 100ull; }
static void walk9980(ThFn9980 fn, void *ctx)
{
    typedef HRESULT(WINAPI * GetDesc9980)(HANDLE, PWSTR *);
    static GetDesc9980 get = NULL;
    static int looked = 0;
    const DWORD pid = GetCurrentProcessId();
    THREADENTRY32 te;
    HANDLE snap;
    if (!looked)
    {
        looked = 1;
        const FARPROC p = GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription");
        if (p)
            memcpy(&get, &p, sizeof get);
    }
    snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return;
    te.dwSize = sizeof te;
    if (Thread32First(snap, &te))
    {
        do
        {
            HANDLE h;
            FILETIME a, b, k, u;
            char name[48];
            if (te.th32OwnerProcessID != pid)
                continue;
            h = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, te.th32ThreadID);
            if (!h)
                continue;
            name[0] = 0;
            if (get)
            {
                PWSTR w = NULL;
                if (SUCCEEDED(get(h, &w)) && w)
                {
                    if (WideCharToMultiByte(CP_UTF8, 0, w, -1, name, (int)sizeof name, NULL, NULL) <= 0)
                        name[0] = 0;
                    LocalFree(w);
                }
            }
            if (GetThreadTimes(h, &a, &b, &k, &u))
                fn((unsigned long)te.th32ThreadID, name, ft9980(k) + ft9980(u), ctx);
            CloseHandle(h);
        } while (Thread32Next(snap, &te));
    }
    CloseHandle(snap);
}
static double processCpuNs9980(void)
{
    FILETIME a, b, k, u;
    return GetProcessTimes(GetCurrentProcess(), &a, &b, &k, &u) ? (double)(ft9980(k) + ft9980(u)) : 0.0;
}
static int cores9980(void)
{
    DWORD n = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    return n > 0 ? (int)n : 1;
}
static void sleepMs9980(int ms) { Sleep((DWORD)ms); }
#else
static void walk9980(ThFn9980 fn, void *ctx)
{
    const long tick = sysconf(_SC_CLK_TCK);
    DIR *d = opendir("/proc/self/task");
    struct dirent *e;
    if (!d)
        return;
    while ((e = readdir(d)) != NULL)
    {
        char path[300], buf[512], name[48];
        FILE *f;
        size_t got;
        const char *open, *close;
        unsigned long long ut = 0, st = 0;
        int field = 0;
        const char *p;
        if (e->d_name[0] < '0' || e->d_name[0] > '9')
            continue;
        snprintf(path, sizeof path, "/proc/self/task/%s/stat", e->d_name);
        f = fopen(path, "rb");
        if (!f)
            continue;
        got = fread(buf, 1, sizeof buf - 1, f);
        fclose(f);
        buf[got] = 0;
        open = strchr(buf, '(');
        close = strrchr(buf, ')');
        if (!open || !close || close < open)
            continue;
        snprintf(name, sizeof name, "%.*s", (int)(close - open - 1), open + 1);
        /* after ") ": field 3 (state) ... 14 utime, 15 stime */
        for (p = close + 2, field = 3; *p && field <= 15; ++field)
        {
            if (field == 14)
                ut = strtoull(p, NULL, 10);
            else if (field == 15)
                st = strtoull(p, NULL, 10);
            while (*p && *p != ' ')
                ++p;
            while (*p == ' ')
                ++p;
        }
        fn(strtoul(e->d_name, NULL, 10), name, (ut + st) * (1000000000ull / (unsigned long long)(tick > 0 ? tick : 100)), ctx);
    }
    closedir(d);
}
static double processCpuNs9980(void)
{
    struct timespec t;
    return clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &t) == 0 ? (double)t.tv_sec * 1e9 + (double)t.tv_nsec : 0.0;
}
static int cores9980(void)
{
    long n = sysconf(_SC_NPROCESSORS_ONLN);
    return n > 0 ? (int)n : 1;
}
static void sleepMs9980(int ms)
{
    struct timespec t;
    t.tv_sec = ms / 1000;
    t.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
}
#endif

/* CPU used since the last walk, summed by name (unnamed threads together) */
typedef struct
{
    char name[48];
    double ns;
    int threads;
} Group9980;
typedef struct
{
    Group9980 g[kGroups9980];
    int n;
    double gameNs; /* the game thread's ("GameThread") */
    int first;
} Walk9980;

static void addGroup9980(Walk9980 *w, const char *name, double ns)
{
    int i;
    for (i = 0; i < w->n; ++i)
        if (strcmp(w->g[i].name, name) == 0)
            break;
    if (i == w->n)
    {
        if (w->n == kGroups9980)
            i = kGroups9980 - 1; /* (full: into the last) */
        else
        {
            snprintf(w->g[i].name, sizeof w->g[i].name, "%s", name);
            w->g[i].ns = 0.0;
            w->g[i].threads = 0;
            ++w->n;
        }
    }
    w->g[i].ns += ns;
    ++w->g[i].threads;
}

static void seen9980(unsigned long id, const char *name, unsigned long long cpuNs, void *ctx)
{
    Walk9980 *w = (Walk9980 *)ctx;
    const char *shown = (name && *name) ? name : "(no name)";
    double used;
    int i;
    for (i = 0; i < s_nth9980; ++i)
        if (s_th9980[i].id == id)
            break;
    if (i == s_nth9980)
    {
        if (s_nth9980 == kThreads9980)
            return;
        ++s_nth9980;
        s_th9980[i].id = id;
        s_th9980[i].cpuNs = w->first ? cpuNs : 0u; /* (a thread new since the last walk: all of its time is new) */
    }
    used = cpuNs >= s_th9980[i].cpuNs ? (double)(cpuNs - s_th9980[i].cpuNs) : 0.0;
    s_th9980[i].cpuNs = cpuNs;
    s_th9980[i].seen = 1;
    snprintf(s_th9980[i].name, sizeof s_th9980[i].name, "%s", shown);
    if (strcmp(shown, "GameThread") == 0)
        w->gameNs += used;
    addGroup9980(w, shown, used);
}

static int byNs9980(const void *a, const void *b)
{
    const double x = ((const Group9980 *)a)->ns, y = ((const Group9980 *)b)->ns;
    return x < y ? 1 : (x > y ? -1 : 0);
}

static void logOnce9980(long long wallNs, int first)
{
    static double s_proc = 0.0;
    static long long s_frames = 0, s_pics = 0;
    static long long s_ns[PS2X_9980_PARTS], s_n[PS2X_9980_PARTS];
    Walk9980 w;
    long long ns[PS2X_9980_PARTS], n[PS2X_9980_PARTS];
    long long frames, pics;
    double proc, fr, wall, perFrame, waitMs, busyMs, cpuMs, keep;
    char threads[1400];
    size_t at = 0;
    int i, j;
    memset(&w, 0, sizeof w);
    w.first = first;
    for (i = 0; i < s_nth9980; ++i)
        s_th9980[i].seen = 0;
    walk9980(seen9980, &w);
    for (i = 0, j = 0; i < s_nth9980; ++i) /* threads that ended are forgotten */
        if (s_th9980[i].seen)
            s_th9980[j++] = s_th9980[i];
    s_nth9980 = j;
    proc = processCpuNs9980();
    frames = atomic_load_explicit(&s_frames9980, memory_order_relaxed);
    pics = atomic_load_explicit(&s_pictures9980, memory_order_relaxed);
    for (i = 0; i < PS2X_9980_PARTS; ++i)
    {
        const long long a = atomic_load_explicit(&s_ns9980[i], memory_order_relaxed);
        const long long b = atomic_load_explicit(&s_n9980[i], memory_order_relaxed);
        ns[i] = a - s_ns[i];
        n[i] = b - s_n[i];
        s_ns[i] = a;
        s_n[i] = b;
    }
    fr = (double)(frames - s_frames);
    s_frames = frames;
    {
        const long long p = pics - s_pics;
        s_pics = pics;
        pics = p;
    }
    if (first)
    {
        s_proc = proc;
        return;
    }
    wall = (double)wallNs;
    qsort(w.g, (size_t)w.n, sizeof w.g[0], byNs9980);
    /* threads using at least 0.5% of one core, by name; the rest together */
    keep = 0.0;
    threads[0] = 0;
    for (i = 0; i < w.n; ++i)
    {
        const double pct = w.g[i].ns / wall * 100.0;
        if (pct < 0.5 || at > sizeof threads - 120)
        {
            keep += w.g[i].ns;
            continue;
        }
        if (w.g[i].threads > 1)
            at += (size_t)snprintf(threads + at, sizeof threads - at, "%s%s x%d %.1f", at ? ", " : "", w.g[i].name, w.g[i].threads, pct);
        else
            at += (size_t)snprintf(threads + at, sizeof threads - at, "%s%s %.1f", at ? ", " : "", w.g[i].name, pct);
    }
    if (keep > 0.0 && at < sizeof threads - 40)
        snprintf(threads + at, sizeof threads - at, "%sothers %.1f", at ? ", " : "", keep / wall * 100.0);
    perFrame = fr > 0.0 ? 1.0 / fr / 1e6 : 0.0; /* ns summed over the 10 s -> ms per game frame */
    waitMs = (double)ns[PS2X_9980_G_PACING] * perFrame;
    busyMs = fr > 0.0 ? wall / fr / 1e6 - waitMs : 0.0;
    cpuMs = w.gameNs * perFrame;
    fprintf(stderr,
            "[cpu] port 9980: last %.1f s, %.0f game frames/s, %.0f window pictures/s. GAME THREAD per game frame (ms): "
            "%.2f = waiting for vblank %.2f + busy %.2f (on the CPU %.2f; the rest blocked or swapped out); of busy: draw list "
            "recording %.3f (%lld calls; of it waiting for a model conversion %.3f), file reads %.3f (%lld). WINDOW per "
            "picture (ms): taking the game frame %.3f (of it waiting for the lock %.3f, %lld waits). JOBS: %lld lists, %.3f ms "
            "each, caller waiting for workers %.3f ms each. CPU BY THREAD (%% of one core): %s; whole program %.2f cores of %d\n",
            wall / 1e9, fr / (wall / 1e9), (double)pics / (wall / 1e9), fr > 0.0 ? wall / fr / 1e6 : 0.0, waitMs, busyMs, cpuMs,
            (double)ns[PS2X_9980_G_RECORD] * perFrame, n[PS2X_9980_G_RECORD], (double)ns[PS2X_9980_G_CONVERT] * perFrame,
            (double)ns[PS2X_9980_G_FILES] * perFrame, n[PS2X_9980_G_FILES],
            pics > 0 ? (double)ns[PS2X_9980_W_TAKE] / (double)pics / 1e6 : 0.0,
            pics > 0 ? (double)ns[PS2X_9980_W_LOCK] / (double)pics / 1e6 : 0.0, n[PS2X_9980_W_LOCK], n[PS2X_9980_J_LIST],
            n[PS2X_9980_J_LIST] > 0 ? (double)ns[PS2X_9980_J_LIST] / (double)n[PS2X_9980_J_LIST] / 1e6 : 0.0,
            n[PS2X_9980_J_LIST] > 0 ? (double)ns[PS2X_9980_J_WAIT] / (double)n[PS2X_9980_J_LIST] / 1e6 : 0.0,
            threads[0] ? threads : "(not read)", (proc - s_proc) / wall, cores9980());
    s_proc = proc;
    (void)kPartName9980;
}

#ifdef _WIN32
static DWORD WINAPI log9980(LPVOID unused)
#else
static void *log9980(void *unused)
#endif
{
    long long last = ps2xCpu9980NowNs();
    (void)unused;
    ps2xCpu9980Name("SHO cpu log");
    logOnce9980(0, 1);
    for (;;)
    {
        long long now;
        sleepMs9980(10000);
        now = ps2xCpu9980NowNs();
        logOnce9980(now - last, 0);
        last = now;
    }
#ifdef _WIN32
    return 0;
#else
    return NULL;
#endif
}

static void startLog9980(void)
{
#ifdef _WIN32
    HANDLE h = CreateThread(NULL, 64 * 1024, log9980, NULL, STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
    if (h)
    {
        SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL);
        CloseHandle(h);
    }
#else
    pthread_t t;
    if (pthread_create(&t, NULL, log9980, NULL) == 0)
        pthread_detach(t);
#endif
}
