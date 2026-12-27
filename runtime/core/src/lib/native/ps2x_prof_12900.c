/* port 12900: see ps2x_prof_12900.h */
#if !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE /* REG_RIP, pthread_setname_np, syscall */
#endif
#include "ps2x_prof_12900.h"

#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if !defined(__linux__) || !(defined(__x86_64__) || defined(__aarch64__))
/* ---- not Linux (yet): one line, nothing else ---- */
static atomic_int s_started12900 = 0;
void ps2xProf12900Start(void)
{
    int expect = 0;
    if (atomic_compare_exchange_strong(&s_started12900, &expect, 1))
        fprintf(stderr, "[prof] port 12900: sampling profiler is Linux only for now (nothing done here)\n");
}
void ps2xProf12900GameFrame(void) { ps2xProf12900Start(); }
#else

#include <dirent.h>
#include <elf.h>
#include <errno.h>
#include <execinfo.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <sys/syscall.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

#define MAXD12900 24          /* function + callers kept per sample */
#define RING12900 16384u      /* samples between two reads by the profiler thread (power of two) */
#define PERIOD_NS12900 2000000L /* one sample per 2 ms of a thread's own CPU time */
#ifndef REPORT_S12900
#define REPORT_S12900 30
#endif
#define SLOW_FRAME_MS12900 100
#define MAXTHREADS12900 256
#define MAXGROUPS12900 64
#define MAXMODS12900 128

/* ---- samples (written in the signal handler, read by the profiler thread) ---- */
typedef struct
{
    atomic_uint seq; /* (ticket + 1) once written */
    int tid;
    uint32_t frame;
    int n;
    int weight; /* 1 + the timer's overruns (the kernel's tick can be longer than 2 ms: 4 ms at 250 Hz) */
    uintptr_t pc[MAXD12900];
} Sample12900;

static Sample12900 s_ring[RING12900];
static atomic_ulong s_head = 0;
static atomic_uint s_frame = 0;
static atomic_int s_gameTid = 0;

static void onSignal12900(int sig, siginfo_t *si, void *ucv)
{
    const int savedErrno = errno;
    const unsigned long t = atomic_fetch_add_explicit(&s_head, 1, memory_order_relaxed);
    Sample12900 *s = &s_ring[t & (RING12900 - 1u)];
    const ucontext_t *uc = (const ucontext_t *)ucv;
    void *bt[MAXD12900 + 8];
    uintptr_t leaf;
    int n, i, k = 0, found = -1;
    (void)sig;
    atomic_store_explicit(&s->seq, 0u, memory_order_relaxed);
    s->weight = 1 + (si && si->si_code == SI_TIMER && si->si_overrun > 0 ? (si->si_overrun < 50 ? si->si_overrun : 50) : 0);
#if defined(__x86_64__)
    leaf = (uintptr_t)uc->uc_mcontext.gregs[REG_RIP];
#else
    leaf = (uintptr_t)uc->uc_mcontext.pc;
#endif
    s->tid = (int)syscall(SYS_gettid);
    s->frame = atomic_load_explicit(&s_frame, memory_order_relaxed);
    s->pc[k++] = leaf;
    /* the unwinder walks through the signal frame: the interrupted function's own address comes up once, its callers
       follow (if it can't get past the signal frame, only the function itself is kept) */
    n = backtrace(bt, MAXD12900 + 8);
    for (i = 0; i < n; ++i)
        if ((uintptr_t)bt[i] == leaf)
        {
            found = i;
            break;
        }
    if (found >= 0)
        for (i = found + 1; i < n && k < MAXD12900; ++i)
            s->pc[k++] = (uintptr_t)bt[i] - 1u; /* a return address: the call is the byte before it */
    s->n = k;
    atomic_store_explicit(&s->seq, (unsigned)(t + 1u), memory_order_release);
    errno = savedErrno;
}

/* ---- per-thread CPU-time timers (kernel calls direct: glibc 2.28 keeps timer_create in librt) ---- */
#ifndef SIGEV_THREAD_ID
#define SIGEV_THREAD_ID 4
#endif
typedef struct
{
    union sigval value;
    int signo;
    int notify;
    union
    {
        int pad[12];
        int tid;
    } u;
} KSigEvent12900;

typedef struct
{
    int tid;
    int timer; /* kernel timer id, -1 none */
    int seen;
    char name[16];
} Thread12900;

static Thread12900 s_threads[MAXTHREADS12900];
static int s_nThreads = 0;
static int s_selfTid = 0;

static int timerFor12900(int tid)
{
    const clockid_t clk = (clockid_t)((~(unsigned)tid << 3) | 6u); /* that thread's CPU-time clock */
    KSigEvent12900 ev;
    int id = -1;
    struct itimerspec it;
    memset(&ev, 0, sizeof ev);
    ev.signo = SIGPROF;
    ev.notify = SIGEV_THREAD_ID;
    ev.u.tid = tid;
    if (syscall(SYS_timer_create, clk, &ev, &id) != 0)
        return -1;
    it.it_interval.tv_sec = 0;
    it.it_interval.tv_nsec = PERIOD_NS12900;
    it.it_value = it.it_interval;
    if (syscall(SYS_timer_settime, id, 0, &it, NULL) != 0)
    {
        syscall(SYS_timer_delete, id);
        return -1;
    }
    return id;
}

static void readComm12900(int tid, char *out)
{
    char p[64];
    int fd, r;
    snprintf(p, sizeof p, "/proc/self/task/%d/comm", tid);
    out[0] = 0;
    fd = open(p, O_RDONLY | O_CLOEXEC);
    if (fd < 0)
        return;
    r = (int)read(fd, out, 15);
    close(fd);
    if (r < 0)
        r = 0;
    out[r] = 0;
    while (r > 0 && (out[r - 1] == '\n' || out[r - 1] == ' '))
        out[--r] = 0;
}

static void scanThreads12900(void)
{
    DIR *d = opendir("/proc/self/task");
    struct dirent *e;
    int i;
    if (!d)
        return;
    for (i = 0; i < s_nThreads; ++i)
        s_threads[i].seen = 0;
    while ((e = readdir(d)) != NULL)
    {
        const int tid = atoi(e->d_name);
        if (tid <= 0 || tid == s_selfTid)
            continue;
        for (i = 0; i < s_nThreads; ++i)
            if (s_threads[i].tid == tid)
                break;
        if (i == s_nThreads)
        {
            if (s_nThreads == MAXTHREADS12900)
                continue;
            s_threads[i].tid = tid;
            s_threads[i].timer = timerFor12900(tid);
            ++s_nThreads;
        }
        s_threads[i].seen = 1;
        readComm12900(tid, s_threads[i].name); /* (threads name themselves after they start) */
    }
    closedir(d);
    for (i = 0; i < s_nThreads;)
        if (!s_threads[i].seen)
        {
            if (s_threads[i].timer >= 0)
                syscall(SYS_timer_delete, s_threads[i].timer);
            s_threads[i] = s_threads[--s_nThreads];
        }
        else
            ++i;
}

static const char *threadName12900(int tid)
{
    int i;
    for (i = 0; i < s_nThreads; ++i)
        if (s_threads[i].tid == tid)
            return s_threads[i].name;
    return "";
}

/* ---- modules (the game itself and each library) and their function names ---- */
typedef struct
{
    uintptr_t addr;
    uint32_t size;
    uint32_t nameOff;
} Sym12900;

typedef struct
{
    uintptr_t lo, hi, start0; /* whole mapped range, start of the mapping at file offset 0 */
    char path[300];
    const char *base;  /* file name part */
    int loaded;        /* 0 not yet, 1 symbols read, -1 none */
    Sym12900 *syms;
    int nsyms;
    long strOff;       /* the name table's place in the file (names read when needed) */
    int fd;
} Mod12900;

static Mod12900 s_mods[MAXMODS12900];
static int s_nMods = 0;
static int s_exeMod = -1; /* the game itself */

static void readMaps12900(void)
{
    FILE *f = fopen("/proc/self/maps", "re");
    char line[512];
    if (!f)
        return;
    while (fgets(line, sizeof line, f))
    {
        unsigned long lo, hi, off;
        char perms[8], path[300];
        int i;
        path[0] = 0;
        if (sscanf(line, "%lx-%lx %7s %lx %*s %*s %299[^\n]", &lo, &hi, perms, &off, path) < 4 || path[0] != '/')
            continue;
        for (i = 0; i < s_nMods; ++i)
            if (strcmp(s_mods[i].path, path) == 0)
                break;
        if (i == s_nMods)
        {
            if (s_nMods == MAXMODS12900)
                continue;
            memset(&s_mods[i], 0, sizeof s_mods[i]);
            strncpy(s_mods[i].path, path, sizeof s_mods[i].path - 1);
            s_mods[i].base = strrchr(s_mods[i].path, '/') ? strrchr(s_mods[i].path, '/') + 1 : s_mods[i].path;
            s_mods[i].lo = lo;
            s_mods[i].hi = hi;
            s_mods[i].start0 = (uintptr_t)-1;
            s_mods[i].fd = -1;
            ++s_nMods;
        }
        if (lo < s_mods[i].lo)
            s_mods[i].lo = lo;
        if (hi > s_mods[i].hi)
            s_mods[i].hi = hi;
        if (off == 0 && lo < s_mods[i].start0)
            s_mods[i].start0 = lo;
    }
    fclose(f);
}

static int modFor12900(uintptr_t pc)
{
    int i;
    for (i = 0; i < s_nMods; ++i)
        if (pc >= s_mods[i].lo && pc < s_mods[i].hi)
            return i;
    return -1;
}

static int symCmp12900(const void *a, const void *b)
{
    const uintptr_t x = ((const Sym12900 *)a)->addr, y = ((const Sym12900 *)b)->addr;
    return x < y ? -1 : x > y ? 1 : 0;
}

static int preadAll12900(int fd, void *buf, size_t n, long off)
{
    size_t got = 0;
    while (got < n)
    {
        const ssize_t r = pread(fd, (char *)buf + got, n - got, (off_t)(off + (long)got));
        if (r <= 0)
            return 0;
        got += (size_t)r;
    }
    return 1;
}

static void loadSyms12900(Mod12900 *m)
{
    Elf64_Ehdr eh;
    Elf64_Shdr *sh = NULL;
    Elf64_Phdr *ph = NULL;
    uintptr_t minVaddr = (uintptr_t)-1, bias;
    int i, pick = -1;
    m->loaded = -1;
    if (m->start0 == (uintptr_t)-1)
        return;
    m->fd = open(m->path, O_RDONLY | O_CLOEXEC);
    if (m->fd < 0)
        return;
    if (!preadAll12900(m->fd, &eh, sizeof eh, 0) || memcmp(eh.e_ident, ELFMAG, SELFMAG) != 0 ||
        eh.e_ident[EI_CLASS] != ELFCLASS64 || eh.e_shentsize != sizeof(Elf64_Shdr) || eh.e_shnum == 0)
        goto fail;
    ph = (Elf64_Phdr *)malloc(sizeof(Elf64_Phdr) * eh.e_phnum);
    sh = (Elf64_Shdr *)malloc(sizeof(Elf64_Shdr) * eh.e_shnum);
    if (!ph || !sh || !preadAll12900(m->fd, ph, sizeof(Elf64_Phdr) * eh.e_phnum, (long)eh.e_phoff) ||
        !preadAll12900(m->fd, sh, sizeof(Elf64_Shdr) * eh.e_shnum, (long)eh.e_shoff))
        goto fail;
    for (i = 0; i < eh.e_phnum; ++i)
        if (ph[i].p_type == PT_LOAD && ph[i].p_vaddr < minVaddr)
            minVaddr = ph[i].p_vaddr;
    if (minVaddr == (uintptr_t)-1)
        goto fail;
    bias = m->start0 - (minVaddr & ~(uintptr_t)0xFFF);
    for (i = 0; i < eh.e_shnum; ++i)
        if (sh[i].sh_type == SHT_SYMTAB)
            pick = i;
    if (pick < 0)
        for (i = 0; i < eh.e_shnum; ++i)
            if (sh[i].sh_type == SHT_DYNSYM)
                pick = i;
    if (pick < 0 || sh[pick].sh_link >= eh.e_shnum || sh[pick].sh_entsize != sizeof(Elf64_Sym))
        goto fail;
    {
        const size_t count = (size_t)(sh[pick].sh_size / sizeof(Elf64_Sym));
        const size_t chunk = 4096;
        Elf64_Sym *buf = (Elf64_Sym *)malloc(sizeof(Elf64_Sym) * chunk);
        size_t done = 0, kept = 0;
        m->syms = (Sym12900 *)malloc(sizeof(Sym12900) * (count ? count : 1));
        if (!buf || !m->syms)
        {
            free(buf);
            goto fail;
        }
        while (done < count)
        {
            const size_t take = count - done < chunk ? count - done : chunk;
            size_t j;
            if (!preadAll12900(m->fd, buf, sizeof(Elf64_Sym) * take, (long)(sh[pick].sh_offset + done * sizeof(Elf64_Sym))))
                break;
            for (j = 0; j < take; ++j)
            {
                const int type = ELF64_ST_TYPE(buf[j].st_info);
                if ((type == STT_FUNC || type == STT_GNU_IFUNC) && buf[j].st_value != 0 && buf[j].st_shndx != SHN_UNDEF)
                {
                    m->syms[kept].addr = (uintptr_t)buf[j].st_value + bias;
                    m->syms[kept].size = buf[j].st_size > 0xFFFFFFFFull ? 0xFFFFFFFFu : (uint32_t)buf[j].st_size;
                    m->syms[kept].nameOff = buf[j].st_name;
                    ++kept;
                }
            }
            done += take;
        }
        free(buf);
        qsort(m->syms, kept, sizeof(Sym12900), symCmp12900);
        m->nsyms = (int)kept;
        m->strOff = (long)sh[sh[pick].sh_link].sh_offset;
        m->loaded = kept ? 1 : -1;
    }
    free(ph);
    free(sh);
    return;
fail:
    free(ph);
    free(sh);
    if (m->fd >= 0)
        close(m->fd);
    m->fd = -1;
}

/* function id: module + 1 in the high half, symbol + 1 in the low half (0: somewhere in that module) */
typedef uint64_t Fid12900;
#define FID_NONE12900 ((Fid12900)0)

static Fid12900 fidFor12900(uintptr_t pc)
{
    int mi = modFor12900(pc), lo, hi;
    Mod12900 *m;
    if (mi < 0)
    {
        readMaps12900(); /* a library opened since the last look */
        mi = modFor12900(pc);
        if (mi < 0)
            return FID_NONE12900;
    }
    m = &s_mods[mi];
    if (m->loaded == 0)
        loadSyms12900(m);
    if (m->loaded != 1)
        return (Fid12900)(mi + 1) << 32;
    lo = 0;
    hi = m->nsyms - 1;
    while (lo < hi)
    {
        const int mid = (lo + hi + 1) / 2;
        if (m->syms[mid].addr <= pc)
            lo = mid;
        else
            hi = mid - 1;
    }
    if (m->syms[lo].addr > pc || (m->syms[lo].size != 0 && pc >= m->syms[lo].addr + m->syms[lo].size))
        return (Fid12900)(mi + 1) << 32;
    return ((Fid12900)(mi + 1) << 32) | (Fid12900)(lo + 1);
}

extern char *__cxa_demangle(const char *mangled, char *out, size_t *len, int *status);

/* the raw (mangled) name of a function id; out must hold 512 bytes */
static void rawName12900(Fid12900 f, char *out)
{
    const int mi = (int)(f >> 32) - 1, si = (int)(f & 0xFFFFFFFFu) - 1;
    out[0] = 0;
    if (mi < 0)
    {
        strcpy(out, "(outside any file)");
        return;
    }
    if (si < 0 || s_mods[mi].fd < 0)
    {
        snprintf(out, 512, "(%s)", s_mods[mi].base);
        return;
    }
    {
        const ssize_t r = pread(s_mods[mi].fd, out, 511, (off_t)(s_mods[mi].strOff + s_mods[mi].syms[si].nameOff));
        out[r > 0 ? r : 0] = 0;
        out[511] = 0;
    }
}

/* a short readable name: demangled, argument list dropped, at most ~90 characters */
static void niceName12900(Fid12900 f, char *out, size_t outLen)
{
    char raw[512];
    int status = 0;
    char *dem;
    rawName12900(f, raw);
    dem = (raw[0] == '_' && raw[1] == 'Z') ? __cxa_demangle(raw, NULL, NULL, &status) : NULL;
    {
        const char *src = (dem && status == 0) ? dem : raw;
        const int lambda = strstr(src, "::$_") != NULL || strstr(src, "{lambda") != NULL;
        const char *paren = strchr(src, '(');
        size_t n = (paren && paren != src && strncmp(src, "operator", 8) != 0) ? (size_t)(paren - src) : strlen(src);
        if (n > 90)
            n = 90;
        if (n + 12 >= outLen)
            n = outLen - 12;
        memcpy(out, src, n);
        out[n] = 0;
        if (lambda)
            strcat(out, " [lambda]");
    }
    free(dem);
    {
        /* a library's function gets the library's name after it */
        const int mi = (int)(f >> 32) - 1;
        if (mi >= 0 && mi != s_exeMod && (f & 0xFFFFFFFFu) != 0 && strlen(out) + strlen(s_mods[mi].base) + 4 < outLen)
        {
            strcat(out, " (");
            strcat(out, s_mods[mi].base);
            strcat(out, ")");
        }
    }
}

/* ---- kinds of function: memory allocation, locks (for the mimalloc question) ---- */
enum
{
    KIND_NONE12900 = 0,
    KIND_ALLOC12900 = 1,
    KIND_LOCK12900 = 2
};

static int kindOfName12900(const char *n)
{
    static const char *const kAlloc[] = {"malloc", "free", "realloc", "calloc", "posix_memalign", "aligned_alloc",
                                         "memalign", "cfree", "valloc", "pvalloc", "__libc_malloc", "__libc_free",
                                         "__libc_realloc", "__libc_calloc", "_int_malloc", "_int_free",
                                         "_int_realloc", "malloc_consolidate", "sysmalloc", "tcache_init", NULL};
    static const char *const kLock[] = {"pthread_mutex_lock", "pthread_mutex_unlock", "pthread_mutex_trylock",
                                        "__pthread_mutex_lock", "__pthread_mutex_unlock", "__lll_lock_wait",
                                        "__lll_lock_wake", "pthread_cond_wait", "pthread_cond_timedwait",
                                        "pthread_cond_signal", "pthread_cond_broadcast", "pthread_spin_lock",
                                        "sem_wait", "sem_post", "sem_timedwait", "pthread_rwlock_rdlock",
                                        "pthread_rwlock_wrlock", "pthread_rwlock_unlock", "syscall", NULL};
    int i;
    for (i = 0; kAlloc[i]; ++i)
        if (strcmp(n, kAlloc[i]) == 0)
            return KIND_ALLOC12900;
    /* C++ new / delete (any form) */
    if (strncmp(n, "_Znw", 4) == 0 || strncmp(n, "_Zna", 4) == 0 || strncmp(n, "_Zdl", 4) == 0 ||
        strncmp(n, "_Zda", 4) == 0)
        return KIND_ALLOC12900;
    for (i = 0; kLock[i]; ++i)
        if (strcmp(n, kLock[i]) == 0)
            return KIND_LOCK12900;
    /* std::mutex / std::recursive_mutex / std::condition_variable / std::shared_mutex (libc++: _ZNSt3__1...) */
    if (strncmp(n, "_ZNSt3__1", 9) == 0 &&
        (strstr(n, "mutex4lock") || strstr(n, "mutex6unlock") || strstr(n, "condition_variable")))
        return KIND_LOCK12900;
    if (strstr(n, "futex") != NULL)
        return KIND_LOCK12900;
    return KIND_NONE12900;
}

/* thread start functions (in every stack of a thread, so they say nothing) */
static int generic12900(Fid12900 f)
{
    static const char *const kGen[] = {"start_thread", "clone", "clone3", "__clone", "__clone3", "_start",
                                       "__libc_start_main", "__libc_start_call_main", NULL};
    char raw[512];
    int i;
    if ((f & 0xFFFFFFFFu) == 0)
        return 1; /* (somewhere in a library without a name: no use in a stack list) */
    rawName12900(f, raw);
    for (i = 0; kGen[i]; ++i)
        if (strcmp(raw, kGen[i]) == 0)
            return 1;
    /* std::thread's own entry (libc++ / libstdc++) */
    return strstr(raw, "__thread_proxy") != NULL || strstr(raw, "_State_impl") != NULL ||
           strstr(raw, "execute_native_thread_routine") != NULL;
}

/* ---- counting (profiler thread only) ---- */
typedef struct
{
    uint64_t key; /* group << 56 | fid; 0 empty */
    uint32_t self, incl;
} Count12900;

#define COUNTS12900 (1u << 17)
static Count12900 *s_counts = NULL;
static int s_countsFull = 0;

typedef struct
{
    uint64_t key; /* fid + 1 */
    int kind;
} Kind12900;
#define KINDS12900 (1u << 16)
static Kind12900 *s_kinds = NULL;

static uint64_t mix12900(uint64_t x)
{
    x ^= x >> 33;
    x *= 0xFF51AFD7ED558CCDull;
    x ^= x >> 33;
    x *= 0xC4CEB9FE1A85EC53ull;
    x ^= x >> 33;
    return x;
}

static Count12900 *countFor12900(Count12900 *table, unsigned cap, uint64_t key)
{
    unsigned i = (unsigned)mix12900(key) & (cap - 1u), tries;
    for (tries = 0; tries < 64; ++tries, i = (i + 1u) & (cap - 1u))
    {
        if (table[i].key == key)
            return &table[i];
        if (table[i].key == 0)
        {
            table[i].key = key;
            return &table[i];
        }
    }
    return NULL;
}

static int kindOf12900(Fid12900 f)
{
    unsigned i = (unsigned)mix12900(f + 1u) & (KINDS12900 - 1u), tries;
    char raw[512];
    for (tries = 0; tries < 64; ++tries, i = (i + 1u) & (KINDS12900 - 1u))
    {
        if (s_kinds[i].key == f + 1u)
            return s_kinds[i].kind;
        if (s_kinds[i].key == 0)
        {
            int k = KIND_NONE12900;
            if ((f & 0xFFFFFFFFu) != 0)
            {
                rawName12900(f, raw);
                k = kindOfName12900(raw);
            }
            s_kinds[i].key = f + 1u;
            s_kinds[i].kind = k;
            return k;
        }
    }
    return KIND_NONE12900;
}

typedef struct
{
    char name[16];
    unsigned samples, alloc, lock, threads;
    unsigned perMod[MAXMODS12900 + 1]; /* own time by module (+1: outside any file) */
} Group12900;

static Group12900 s_groups[MAXGROUPS12900];
static int s_nGroups = 0;

static int groupFor12900(int tid)
{
    const char *n = threadName12900(tid);
    char name[16];
    int i;
    /* threads without a name of their own carry the program's name */
    if (!n[0] || strcmp(n, "sho") == 0 || strncmp(n, "sho_", 4) == 0 || strncmp(n, "Silent", 6) == 0 ||
        strstr(n, "AppRun") != NULL)
        strcpy(name, "(no name)");
    else
    {
        strncpy(name, n, 15);
        name[15] = 0;
    }
    for (i = 0; i < s_nGroups; ++i)
        if (strcmp(s_groups[i].name, name) == 0)
            return i;
    if (s_nGroups == MAXGROUPS12900)
        return MAXGROUPS12900 - 1;
    memset(&s_groups[s_nGroups], 0, sizeof s_groups[0]);
    strcpy(s_groups[s_nGroups].name, name);
    return s_nGroups++;
}

/* ---- slow game frames: the game thread's last samples, kept by frame ---- */
#define GAMEKEEP12900 4096u
typedef struct
{
    uint32_t frame;
    int n, weight;
    Fid12900 f[MAXD12900];
} GameSample12900;
static GameSample12900 *s_gameKeep = NULL;
static unsigned s_gameKeepN = 0; /* written so far (index = n % GAMEKEEP) */

typedef struct
{
    uint32_t frame;
    float wallMs;
} Slow12900;
#define SLOWQ12900 64u
static Slow12900 s_slowQ[SLOWQ12900];
static atomic_uint s_slowHead = 0; /* game thread writes */
static atomic_uint s_slowTail = 0; /* profiler thread reads */

static void countSample12900(const Sample12900 *s)
{
    Fid12900 f[MAXD12900];
    const int g = groupFor12900(s->tid);
    const int isGame = s->tid == atomic_load_explicit(&s_gameTid, memory_order_relaxed);
    int i, j, n = s->n, kind = KIND_NONE12900;
    const unsigned w = s->weight > 0 ? (unsigned)s->weight : 1u;
    Group12900 *gr = &s_groups[g];
    if (n <= 0)
        return;
    for (i = 0; i < n; ++i)
        f[i] = fidFor12900(s->pc[i]);
    gr->samples += w;
    {
        const int mi = (int)(f[0] >> 32) - 1;
        gr->perMod[mi >= 0 ? mi : MAXMODS12900] += w;
    }
    for (i = 0; i < n; ++i)
    {
        Count12900 *c;
        int dup = 0;
        const int k = kindOf12900(f[i]);
        if (k != KIND_NONE12900 && kind == KIND_NONE12900)
            kind = k;
        for (j = 0; j < i; ++j)
            if (f[j] == f[i])
            {
                dup = 1;
                break;
            }
        if (dup)
            continue; /* (recursion: once per sample) */
        c = countFor12900(s_counts, COUNTS12900, ((uint64_t)g << 56) | f[i]);
        if (!c)
        {
            s_countsFull = 1;
            continue;
        }
        c->incl += w;
        if (i == 0)
            c->self += w;
    }
    if (kind == KIND_ALLOC12900)
        gr->alloc += w;
    else if (kind == KIND_LOCK12900)
        gr->lock += w;
    if (isGame && s_gameKeep)
    {
        GameSample12900 *k = &s_gameKeep[s_gameKeepN % GAMEKEEP12900];
        k->frame = s->frame;
        k->n = n;
        k->weight = (int)w;
        memcpy(k->f, f, sizeof(Fid12900) * (size_t)n);
        s_gameKeepN++;
    }
}

/* reads every finished sample since the last call */
static unsigned long s_tail = 0;
static unsigned long s_dropped = 0;
static void drain12900(void)
{
    const unsigned long head = atomic_load_explicit(&s_head, memory_order_acquire);
    if (head - s_tail > RING12900)
    {
        s_dropped += head - s_tail - RING12900;
        s_tail = head - RING12900;
    }
    while (s_tail < head)
    {
        Sample12900 *s = &s_ring[s_tail & (RING12900 - 1u)];
        const unsigned want = (unsigned)(s_tail + 1u);
        const unsigned seq = atomic_load_explicit(&s->seq, memory_order_acquire);
        if (seq != want)
        {
            if ((int)(seq - want) > 0)
            {
                ++s_dropped; /* already written over by a newer sample */
                ++s_tail;
                continue;
            }
            break; /* still being written: next time */
        }
        countSample12900(s);
        ++s_tail;
    }
}

/* ---- printing ---- */
typedef struct
{
    uint32_t n;
    Fid12900 f;
} Top12900;

static int topCmp12900(const void *a, const void *b)
{
    const uint32_t x = ((const Top12900 *)a)->n, y = ((const Top12900 *)b)->n;
    return x < y ? 1 : x > y ? -1 : 0;
}

/* the top functions of one group (self or in stack) as "name 12.3%, ..." */
static void topList12900(int g, int self, unsigned total, int maxItems, char *out, size_t outLen)
{
    Top12900 *t = (Top12900 *)malloc(sizeof(Top12900) * 4096);
    int nt = 0, i;
    size_t len = 0;
    out[0] = 0;
    if (!t || total == 0)
    {
        free(t);
        return;
    }
    for (i = 0; i < (int)COUNTS12900; ++i)
    {
        const Count12900 *c = &s_counts[i];
        uint32_t v;
        if (c->key == 0 || (int)(c->key >> 56) != g)
            continue;
        v = self ? c->self : c->incl;
        if (v == 0 || (!self && generic12900(c->key & 0x00FFFFFFFFFFFFFFull)))
            continue; /* (in stack: the thread's own start functions say nothing) */
        if (nt < 4096)
        {
            t[nt].n = v;
            t[nt].f = c->key & 0x00FFFFFFFFFFFFFFull;
            ++nt;
        }
    }
    qsort(t, (size_t)nt, sizeof(Top12900), topCmp12900);
    for (i = 0; i < nt && i < maxItems; ++i)
    {
        char nm[160];
        const double pct = 100.0 * (double)t[i].n / (double)total;
        int w;
        if (pct < 0.5)
            break;
        niceName12900(t[i].f, nm, sizeof nm);
        w = snprintf(out + len, outLen - len, "%s%s %.1f%%", i ? ", " : "", nm, pct);
        if (w < 0 || (size_t)w >= outLen - len)
            break;
        len += (size_t)w;
    }
    free(t);
}

static int groupCmp12900(const void *a, const void *b)
{
    const unsigned x = s_groups[*(const int *)a].samples, y = s_groups[*(const int *)b].samples;
    return x < y ? 1 : x > y ? -1 : 0;
}

static void report12900(double wallS)
{
    int order[MAXGROUPS12900], i, shown = 0;
    static char line[4096];
    unsigned all = 0;
    for (i = 0; i < s_nGroups; ++i)
    {
        order[i] = i;
        all += s_groups[i].samples;
    }
    qsort(order, (size_t)s_nGroups, sizeof(int), groupCmp12900);
    fprintf(stderr,
            "[prof] port 12900: last %.0f s: %u samples (one per 2 ms of a thread's CPU time) = %.2f cores busy; "
            "%lu samples lost%s\n",
            wallS, all, (double)all * 0.002 / (wallS > 0 ? wallS : 1), s_dropped,
            s_countsFull ? "; count table full (some functions not counted)" : "");
    for (i = 0; i < s_nGroups && shown < 6; ++i)
    {
        const Group12900 *gr = &s_groups[order[i]];
        const double coreShare = (double)gr->samples * 0.002 / (wallS > 0 ? wallS : 1) * 100.0;
        size_t len;
        int m;
        if (coreShare < 2.0)
            break;
        ++shown;
        len = (size_t)snprintf(line, sizeof line,
                               "[prof] port 12900: %s: %.0f%% of one core; memory allocation (malloc / free / new / "
                               "delete) %.1f%%, locks %.1f%%; own time by file:",
                               gr->name, coreShare, 100.0 * gr->alloc / gr->samples, 100.0 * gr->lock / gr->samples);
        for (m = 0; m <= s_nMods && m <= MAXMODS12900; ++m)
        {
            const unsigned v = m < s_nMods ? gr->perMod[m] : gr->perMod[MAXMODS12900];
            int w;
            if (v * 100u < gr->samples * 2u) /* under 2% */
                continue;
            w = snprintf(line + len, sizeof line - len, " %s %.0f%%", m < s_nMods ? s_mods[m].base : "(none)",
                         100.0 * v / gr->samples);
            if (w < 0 || (size_t)w >= sizeof line - len)
                break;
            len += (size_t)w;
        }
        fprintf(stderr, "%s\n", line);
        topList12900(order[i], 1, gr->samples, 15, line, sizeof line);
        fprintf(stderr, "[prof] port 12900: %s, own time: %s\n", gr->name, line);
        topList12900(order[i], 0, gr->samples, 20, line, sizeof line);
        fprintf(stderr, "[prof] port 12900: %s, in stack: %s\n", gr->name, line);
    }
    memset(s_counts, 0, sizeof(Count12900) * COUNTS12900);
    s_countsFull = 0;
    s_nGroups = 0;
    s_dropped = 0;
}

/* a slow game frame's own top list, from the game thread's kept samples */
static void reportSlow12900(const Slow12900 *sl)
{
    Count12900 *t = (Count12900 *)calloc(4096, sizeof(Count12900));
    Top12900 *top;
    unsigned i, n = 0, from;
    int nt = 0, which;
    static char line[4096];
    if (!t)
        return;
    from = s_gameKeepN > GAMEKEEP12900 ? s_gameKeepN - GAMEKEEP12900 : 0;
    for (i = from; i < s_gameKeepN; ++i)
    {
        const GameSample12900 *k = &s_gameKeep[i % GAMEKEEP12900];
        int a, b;
        if (k->frame != sl->frame)
            continue;
        n += (unsigned)k->weight;
        for (a = 0; a < k->n; ++a)
        {
            Count12900 *c;
            int dup = 0;
            for (b = 0; b < a; ++b)
                if (k->f[b] == k->f[a])
                    dup = 1;
            if (dup)
                continue;
            c = countFor12900(t, 4096, k->f[a] + 1u);
            if (!c)
                continue;
            c->incl += (uint32_t)k->weight;
            if (a == 0)
                c->self += (uint32_t)k->weight;
        }
    }
    top = (Top12900 *)malloc(sizeof(Top12900) * 4096);
    for (which = 0; which < 2 && top && n > 0; ++which)
    {
        size_t len = 0;
        nt = 0;
        for (i = 0; i < 4096; ++i)
            if (t[i].key)
            {
                const uint32_t v = which == 0 ? t[i].self : t[i].incl;
                if (v == 0 || (which == 1 && generic12900(t[i].key - 1u)))
                    continue;
                top[nt].n = v;
                top[nt].f = t[i].key - 1u;
                ++nt;
            }
        qsort(top, (size_t)nt, sizeof(Top12900), topCmp12900);
        line[0] = 0;
        for (i = 0; i < (unsigned)nt && i < (which ? 16u : 10u); ++i)
        {
            char nm[160];
            int w;
            niceName12900(top[i].f, nm, sizeof nm);
            w = snprintf(line + len, sizeof line - len, "%s%s %.0f ms", i ? ", " : "", nm, top[i].n * 2.0);
            if (w < 0 || (size_t)w >= sizeof line - len)
                break;
            len += (size_t)w;
        }
        if (which == 0)
            fprintf(stderr,
                    "[prof] port 12900: SLOW GAME FRAME %u: %.0f ms (wall), %.0f ms of it on the CPU (sampled); own "
                    "time: %s\n",
                    sl->frame, sl->wallMs, n * 2.0, line);
        else
            fprintf(stderr, "[prof] port 12900: slow game frame %u, in stack: %s\n", sl->frame, line);
    }
    if (n == 0)
        fprintf(stderr,
                "[prof] port 12900: SLOW GAME FRAME %u: %.0f ms (wall), under 2 ms of it on the CPU (the game thread "
                "was waiting)\n",
                sl->frame, sl->wallMs);
    free(top);
    free(t);
}

/* ---- the profiler thread ---- */
static long long nowNs12900(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000000000LL + t.tv_nsec;
}

static void *run12900(void *unused)
{
    long long lastReport = nowNs12900(), lastScan = 0;
    int slowShown = 0;
    (void)unused;
    pthread_setname_np(pthread_self(), "SHO profiler");
    s_selfTid = (int)syscall(SYS_gettid);
    for (;;)
    {
        const long long now = nowNs12900();
        struct timespec sl = {0, 20 * 1000000L};
        if (now - lastScan >= 1000000000LL)
        {
            scanThreads12900();
            lastScan = now;
        }
        drain12900();
        /* slow game frames: once the game thread is a frame past them (its samples are in) */
        while (atomic_load_explicit(&s_slowTail, memory_order_relaxed) !=
               atomic_load_explicit(&s_slowHead, memory_order_acquire))
        {
            const Slow12900 *q = &s_slowQ[atomic_load_explicit(&s_slowTail, memory_order_relaxed) % SLOWQ12900];
            if (atomic_load_explicit(&s_frame, memory_order_relaxed) <= q->frame)
                break;
            if (slowShown < 20)
                reportSlow12900(q);
            ++slowShown;
            atomic_fetch_add_explicit(&s_slowTail, 1u, memory_order_release);
        }
        if (now - lastReport >= (long long)REPORT_S12900 * 1000000000LL)
        {
            if (slowShown > 20)
                fprintf(stderr, "[prof] port 12900: %d more slow game frames not shown\n", slowShown - 20);
            report12900((double)(now - lastReport) / 1e9);
            lastReport = now;
            slowShown = 0;
        }
        nanosleep(&sl, NULL);
    }
    return NULL;
}

static atomic_int s_started12900 = 0;
static int s_on12900 = 0;

void ps2xProf12900Start(void)
{
    int expect = 0;
    const char *e;
    if (atomic_load_explicit(&s_started12900, memory_order_relaxed) != 0 ||
        !atomic_compare_exchange_strong(&s_started12900, &expect, 1))
        return;
    e = getenv("PS2X_12900_OFF");
    if (e && e[0] && e[0] != '0')
    {
        fprintf(stderr, "[prof] port 12900: sampling profiler off (PS2X_12900_OFF=1)\n");
        return;
    }
    s_counts = (Count12900 *)calloc(COUNTS12900, sizeof(Count12900));
    s_kinds = (Kind12900 *)calloc(KINDS12900, sizeof(Kind12900));
    s_gameKeep = (GameSample12900 *)calloc(GAMEKEEP12900, sizeof(GameSample12900));
    if (!s_counts || !s_kinds || !s_gameKeep)
    {
        fprintf(stderr, "[prof] port 12900: sampling profiler not started (no memory)\n");
        return;
    }
    readMaps12900();
    {
        char exe[300];
        const ssize_t r = readlink("/proc/self/exe", exe, sizeof exe - 1);
        int i;
        if (r > 0)
        {
            exe[r] = 0;
            for (i = 0; i < s_nMods; ++i)
                if (strcmp(s_mods[i].path, exe) == 0)
                {
                    s_exeMod = i;
                    loadSyms12900(&s_mods[i]);
                }
        }
    }
    {
        /* the first backtrace() loads the unwinder (a file open + malloc): done here, never in the handler */
        void *warm[4];
        struct sigaction sa;
        pthread_t t;
        (void)backtrace(warm, 4);
        memset(&sa, 0, sizeof sa);
        sa.sa_sigaction = onSignal12900;
        sa.sa_flags = SA_SIGINFO | SA_RESTART;
        sigemptyset(&sa.sa_mask);
        if (sigaction(SIGPROF, &sa, NULL) != 0)
        {
            fprintf(stderr, "[prof] port 12900: sampling profiler not started (no signal handler)\n");
            return;
        }
        if (pthread_create(&t, NULL, run12900, NULL) != 0)
        {
            fprintf(stderr, "[prof] port 12900: sampling profiler not started (no thread)\n");
            return;
        }
        pthread_detach(t);
    }
    s_on12900 = 1;
    fprintf(stderr,
            "[prof] port 12900: sampling profiler on: every thread sampled each 2 ms of its own CPU time, top functions "
            "every %d s and for game frames over %d ms (game symbols: %s; PS2X_12900_OFF=1: off)\n",
            REPORT_S12900, SLOW_FRAME_MS12900,
            s_exeMod >= 0 && s_mods[s_exeMod].loaded == 1 ? "found" : "NOT found, names will be missing");
}

void ps2xProf12900GameFrame(void)
{
    static long long last = 0;
    long long now;
    ps2xProf12900Start();
    if (!s_on12900)
        return;
    now = nowNs12900();
    atomic_store_explicit(&s_gameTid, (int)syscall(SYS_gettid), memory_order_relaxed);
    if (last != 0 && now - last >= (long long)SLOW_FRAME_MS12900 * 1000000LL)
    {
        const unsigned h = atomic_load_explicit(&s_slowHead, memory_order_relaxed);
        if (h - atomic_load_explicit(&s_slowTail, memory_order_acquire) < SLOWQ12900) /* (full: dropped) */
        {
            s_slowQ[h % SLOWQ12900].frame = atomic_load_explicit(&s_frame, memory_order_relaxed);
            s_slowQ[h % SLOWQ12900].wallMs = (float)((now - last) / 1e6);
            atomic_store_explicit(&s_slowHead, h + 1u, memory_order_release);
        }
    }
    last = now;
    atomic_fetch_add_explicit(&s_frame, 1u, memory_order_release);
}
#endif
