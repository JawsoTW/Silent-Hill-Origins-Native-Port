/* port 9970: see ps2x_jobs_9970.h */
#include "ps2x_jobs_9970.h"
#include "ps2x_cpu_9980.h" /* port 9980: lists and the caller's wait timed, workers named */
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
typedef SRWLOCK Lock9970;
typedef CONDITION_VARIABLE Cond9970;
#define LOCK_INIT9970(l) InitializeSRWLock(l)
#define LOCK9970(l) AcquireSRWLockExclusive(l)
#define UNLOCK9970(l) ReleaseSRWLockExclusive(l)
#define TRYLOCK9970(l) (TryAcquireSRWLockExclusive(l) != 0)
#define COND_INIT9970(c) InitializeConditionVariable(c)
#define WAIT9970(c, l) SleepConditionVariableSRW((c), (l), INFINITE, 0)
#define WAKE_ALL9970(c) WakeAllConditionVariable(c)
#if defined(_MSC_VER) && !defined(__clang__)
#define TLS9970 __declspec(thread)
#else
#define TLS9970 _Thread_local
#endif
#else
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
typedef pthread_mutex_t Lock9970;
typedef pthread_cond_t Cond9970;
#define LOCK_INIT9970(l) pthread_mutex_init((l), NULL)
#define LOCK9970(l) pthread_mutex_lock(l)
#define UNLOCK9970(l) pthread_mutex_unlock(l)
#define TRYLOCK9970(l) (pthread_mutex_trylock(l) == 0)
#define COND_INIT9970(c) pthread_cond_init((c), NULL)
#define WAIT9970(c, l) pthread_cond_wait((c), (l))
#define WAKE_ALL9970(c) pthread_cond_broadcast(c)
#define TLS9970 _Thread_local
#endif

enum
{
    kMaxWorkers9970 = 7,
    kArenaBytes9970 = 256 * 1024
};

/* set up once (first ask): 1 on, -1 off */
static atomic_int s_state9970 = 0;
static int s_workers9970 = 0;

/* one list at a time: s_run9970 is held by the thread sharing a list out */
static Lock9970 s_run9970;
/* s_lock9970 guards the list's description, the generation and the count of workers inside a list */
static Lock9970 s_lock9970;
static Cond9970 s_work9970; /* workers wait here for a new list */
static Cond9970 s_done9970; /* the caller waits here for the last job and the last worker */
static Ps2xJobFn9970 s_fn9970 = NULL;
static void *s_arg9970 = NULL;
static int s_count9970 = 0;
static int s_open9970 = 0;          /* 1 while a list may be joined */
static unsigned s_gen9970 = 0;      /* +1 for every list shared out */
static int s_inside9970 = 0;        /* workers working on the current list */
static atomic_int s_next9970 = 0;   /* the next job number to take */
static atomic_int s_finished9970 = 0;

/* log counts */
static atomic_ullong s_shared9970 = 0, s_alone9970 = 0, s_busy9970 = 0, s_jobs9970 = 0, s_byWorkers9970 = 0;
static long long s_logNs9970 = 0;

static TLS9970 ShoArena *t_arena9970 = NULL;
static TLS9970 int t_worker9970 = 0; /* 1 on a worker thread */

ShoArena *ps2xJobsArena9970(void)
{
    if (!t_arena9970)
    {
        ShoArena *a = (ShoArena *)malloc(sizeof(ShoArena));
        if (!a)
            abort();
        sho_arena_init(a, t_worker9970 ? "jobs worker" : "jobs caller", SHO_ARENA_KIND_RUNTIME, kArenaBytes9970);
        t_arena9970 = a;
    }
    return t_arena9970;
}

/* takes and runs jobs of the current list until none are left; how many it ran */
static int work9970(Ps2xJobFn9970 fn, void *arg, int count)
{
    int ran = 0;
    for (;;)
    {
        const int i = atomic_fetch_add_explicit(&s_next9970, 1, memory_order_relaxed);
        if (i >= count)
            break;
        fn(arg, i);
        ++ran;
        atomic_fetch_add_explicit(&s_finished9970, 1, memory_order_acq_rel);
    }
    return ran;
}

#ifdef _WIN32
static DWORD WINAPI worker9970(LPVOID unused)
#else
static void *worker9970(void *unused)
#endif
{
    unsigned seen = 0;
    (void)unused;
    t_worker9970 = 1;
    ps2xCpu9980Name("SHO job worker"); /* port 9980 */
    (void)ps2xJobsArena9970(); /* its arena made now, not inside the first job */
    LOCK9970(&s_lock9970);
    for (;;)
    {
        Ps2xJobFn9970 fn;
        void *arg;
        int count, ran;
        while (!(s_open9970 && s_gen9970 != seen))
            WAIT9970(&s_work9970, &s_lock9970);
        seen = s_gen9970;
        fn = s_fn9970;
        arg = s_arg9970;
        count = s_count9970;
        ++s_inside9970;
        UNLOCK9970(&s_lock9970);
        ran = work9970(fn, arg, count);
        if (ran)
            atomic_fetch_add_explicit(&s_byWorkers9970, (unsigned long long)ran, memory_order_relaxed);
        LOCK9970(&s_lock9970);
        --s_inside9970;
        WAKE_ALL9970(&s_done9970);
    }
#ifdef _WIN32
    return 0;
#else
    return NULL;
#endif
}

static int cores9970(void)
{
#ifdef _WIN32
    DWORD n = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    return n > 0 ? (int)n : 1;
#else
    long n = sysconf(_SC_NPROCESSORS_ONLN);
    return n > 0 ? (int)n : 1;
#endif
}

static int setup9970(void)
{
    const char *off = getenv("PS2X_9970_OFF");
    const char *want = getenv("PS2X_9970_WORKERS");
    const int cores = cores9970();
    int n = cores - 2, i, started = 0;
    if (want && *want)
        n = atoi(want);
    if (n > kMaxWorkers9970)
        n = kMaxWorkers9970;
    if (off && off[0] == '1')
    {
        fprintf(stderr, "[jobs] port 9970: off (PS2X_9970_OFF=1): every job list runs on its own thread, as before\n");
        return -1;
    }
    if (n < 1)
    {
        fprintf(stderr, "[jobs] port 9970: %d logical cores: no worker threads, job lists run on their own thread\n", cores);
        return -1;
    }
    LOCK_INIT9970(&s_run9970);
    LOCK_INIT9970(&s_lock9970);
    COND_INIT9970(&s_work9970);
    COND_INIT9970(&s_done9970);
    for (i = 0; i < n; ++i)
    {
#ifdef _WIN32
        HANDLE h = CreateThread(NULL, 0, worker9970, NULL, 0, NULL);
        if (!h)
            break;
        CloseHandle(h);
#else
        pthread_t t;
        if (pthread_create(&t, NULL, worker9970, NULL) != 0)
            break;
        pthread_detach(t);
#endif
        ++started;
    }
    if (started == 0)
    {
        fprintf(stderr, "[jobs] port 9970: no worker thread could be started: job lists run on their own thread\n");
        return -1;
    }
    s_workers9970 = started;
    fprintf(stderr, "[jobs] port 9970: %d worker threads (of %d logical cores), each with its own %d KB arena, share the "
                    "drawing's job lists (PS2X_9970_WORKERS=N to change, PS2X_9970_OFF=1: off)\n",
            started, cores, kArenaBytes9970 / 1024);
    return 1;
}

int ps2xJobsOn9970(void)
{
    int s = atomic_load_explicit(&s_state9970, memory_order_acquire);
    if (s == 0)
    {
        /* first ask: one thread sets up (2 = being set up); others wait for it */
        int expect = 0;
        if (atomic_compare_exchange_strong(&s_state9970, &expect, 2))
        {
            s = setup9970();
            atomic_store_explicit(&s_state9970, s, memory_order_release);
        }
        else
        {
            while ((s = atomic_load_explicit(&s_state9970, memory_order_acquire)) == 2)
            {
#ifdef _WIN32
                Sleep(0);
#else
                sched_yield();
#endif
            }
        }
    }
    else if (s == 2)
    {
        while ((s = atomic_load_explicit(&s_state9970, memory_order_acquire)) == 2)
        {
#ifdef _WIN32
            Sleep(0);
#else
            sched_yield();
#endif
        }
    }
    return s == 1;
}

int ps2xJobsThreads9970(void) { return ps2xJobsOn9970() ? s_workers9970 + 1 : 1; }

void ps2xJobsRun9970(Ps2xJobFn9970 fn, void *arg, int count)
{
    int i;
    Ps2xSpan9980 list9980, wait9980; /* port 9980 */
    if (!fn || count <= 0)
        return;
    atomic_fetch_add_explicit(&s_jobs9970, (unsigned long long)count, memory_order_relaxed);
    if (count < 2 || !ps2xJobsOn9970() || t_worker9970)
    {
        for (i = 0; i < count; ++i)
            fn(arg, i);
        atomic_fetch_add_explicit(&s_alone9970, 1u, memory_order_relaxed);
        return;
    }
    if (!TRYLOCK9970(&s_run9970)) /* another thread is sharing a list out: this one on its own thread */
    {
        for (i = 0; i < count; ++i)
            fn(arg, i);
        atomic_fetch_add_explicit(&s_busy9970, 1u, memory_order_relaxed);
        return;
    }
    ps2xCpu9980Begin(&list9980, PS2X_9980_J_LIST); /* port 9980 */
    LOCK9970(&s_lock9970);
    s_fn9970 = fn;
    s_arg9970 = arg;
    s_count9970 = count;
    atomic_store_explicit(&s_next9970, 0, memory_order_relaxed);
    atomic_store_explicit(&s_finished9970, 0, memory_order_relaxed);
    s_open9970 = 1;
    ++s_gen9970;
    WAKE_ALL9970(&s_work9970);
    UNLOCK9970(&s_lock9970);
    (void)work9970(fn, arg, count);
    ps2xCpu9980Begin(&wait9980, PS2X_9980_J_WAIT); /* port 9980 */
    LOCK9970(&s_lock9970);
    /* every job finished and every worker out of this list before the next list may reuse the counters */
    while (atomic_load_explicit(&s_finished9970, memory_order_acquire) < count || s_inside9970 > 0)
        WAIT9970(&s_done9970, &s_lock9970);
    s_open9970 = 0;
    UNLOCK9970(&s_lock9970);
    ps2xCpu9980End(&wait9980);
    UNLOCK9970(&s_run9970);
    ps2xCpu9980End(&list9980);
    atomic_fetch_add_explicit(&s_shared9970, 1u, memory_order_relaxed);
}

void ps2xJobsLog9970(long long nowNs)
{
    unsigned long long shared, alone, busy, jobs, byWorkers;
    if (s_logNs9970 == 0)
    {
        s_logNs9970 = nowNs;
        return;
    }
    if (nowNs - s_logNs9970 < 30000000000LL)
        return;
    s_logNs9970 = nowNs;
    shared = atomic_exchange(&s_shared9970, 0u);
    alone = atomic_exchange(&s_alone9970, 0u);
    busy = atomic_exchange(&s_busy9970, 0u);
    jobs = atomic_exchange(&s_jobs9970, 0u);
    byWorkers = atomic_exchange(&s_byWorkers9970, 0u);
    fprintf(stderr, "[jobs] port 9970: last 30 s: %llu job lists shared over %d threads, %llu run alone (small or off), "
                    "%llu alone because another list was running; %llu jobs, %.0f%% done by the workers\n",
            shared, ps2xJobsThreads9970(), alone, busy, jobs, jobs ? 100.0 * (double)byWorkers / (double)jobs : 0.0);
}
