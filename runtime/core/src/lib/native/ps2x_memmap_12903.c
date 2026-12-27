/* port 12903: see ps2x_memmap_12903.h */
#if !defined(_WIN32) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE
#endif
#include "ps2x_memmap_12903.h"

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if !defined(__linux__)
void ps2xMemMap12903GameFrame(void) {}
#else

#include <malloc.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NAMES12903 160

typedef struct
{
    char name[64];
    double rssKb, privKb;
    int maps;
} Owner12903;

typedef struct
{
    double sizeKb, rssKb;
    unsigned long start;
} Block12903;

static Owner12903 s_own[NAMES12903];
static int s_nOwn = 0;

static Owner12903 *owner12903(const char *name)
{
    int i;
    for (i = 0; i < s_nOwn; ++i)
        if (strcmp(s_own[i].name, name) == 0)
            return &s_own[i];
    if (s_nOwn == NAMES12903)
        return &s_own[NAMES12903 - 1];
    memset(&s_own[s_nOwn], 0, sizeof s_own[0]);
    strncpy(s_own[s_nOwn].name, name, sizeof s_own[0].name - 1);
    return &s_own[s_nOwn++];
}

static int ownerCmp12903(const void *a, const void *b)
{
    const double x = ((const Owner12903 *)a)->rssKb, y = ((const Owner12903 *)b)->rssKb;
    return x < y ? 1 : x > y ? -1 : 0;
}

/* the owner's name of one mapping (path as the map gives it; "" = private memory with no file) */
static void kindOf12903(const char *path, const char *exe, char *out, size_t outLen)
{
    const char *base = strrchr(path, '/');
    base = base ? base + 1 : path;
    if (exe[0] && strcmp(path, exe) == 0)
        snprintf(out, outLen, "the game's own file");
    else if (strcmp(path, "[heap]") == 0)
        snprintf(out, outLen, "C heap (main)");
    else if (strcmp(path, "[stack]") == 0)
        snprintf(out, outLen, "main stack");
    else if (path[0] == '[')
        snprintf(out, outLen, "system (%s)", path);
    else if (strncmp(path, "/dev/dri", 8) == 0 || strncmp(path, "/dev/nvidia", 11) == 0 || strstr(path, "kgsl") != NULL ||
             strncmp(path, "/dev/mali", 9) == 0)
        snprintf(out, outLen, "GPU memory mapped in (%s)", base);
    else if (strncmp(path, "/memfd:", 7) == 0 || strncmp(path, "/SYSV", 5) == 0 || strncmp(path, "/dev/shm", 8) == 0 ||
             strstr(path, "(deleted)") != NULL)
        snprintf(out, outLen, "shared memory (%.40s)", base);
    else if (strstr(base, ".so") != NULL)
    {
        /* a library: its name up to ".so" (libnvidia-glcore.so.550.78 -> libnvidia-glcore) */
        size_t n = (size_t)(strstr(base, ".so") - base);
        if (n >= outLen)
            n = outLen - 1;
        memcpy(out, base, n);
        out[n] = 0;
    }
    else
        snprintf(out, outLen, "other files");
}

static void line12903(void)
{
    FILE *f = fopen("/proc/self/smaps", "re");
    char line[512], exe[300], kind[64];
    char path[300];
    unsigned long start = 0, end = 0;
    int haveMap = 0;
    double rss = 0, priv = 0;
    Block12903 top[5];
    double bucketN[3] = {0, 0, 0}, bucketRss[3] = {0, 0, 0}, bucketSize[3] = {0, 0, 0}, totalRss = 0, totalPriv = 0;
    int i;
    ssize_t r = readlink("/proc/self/exe", exe, sizeof exe - 1);
    exe[r > 0 ? r : 0] = 0;
    memset(top, 0, sizeof top);
    s_nOwn = 0;
    if (!f)
        return;
#define FLUSH12903()                                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        if (haveMap)                                                                                                   \
        {                                                                                                              \
            totalRss += rss;                                                                                           \
            totalPriv += priv;                                                                                         \
            if (path[0] == 0)                                                                                          \
            {                                                                                                          \
                const double sz = (double)(end - start) / 1024.0;                                                     \
                const int b = sz < 1024.0 ? 0 : sz < 16384.0 ? 1 : 2;                                                  \
                bucketN[b] += 1;                                                                                       \
                bucketRss[b] += rss;                                                                                   \
                bucketSize[b] += sz;                                                                                   \
                for (i = 0; i < 5; ++i)                                                                                \
                    if (sz > top[i].sizeKb)                                                                            \
                    {                                                                                                  \
                        memmove(&top[i + 1], &top[i], sizeof(Block12903) * (size_t)(4 - i));                           \
                        top[i].sizeKb = sz;                                                                            \
                        top[i].rssKb = rss;                                                                            \
                        top[i].start = start;                                                                          \
                        break;                                                                                         \
                    }                                                                                                  \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                Owner12903 *o;                                                                                         \
                kindOf12903(path, exe, kind, sizeof kind);                                                             \
                o = owner12903(kind);                                                                                  \
                o->rssKb += rss;                                                                                       \
                o->privKb += priv;                                                                                     \
                o->maps++;                                                                                             \
            }                                                                                                          \
        }                                                                                                              \
    } while (0)
    while (fgets(line, sizeof line, f))
    {
        unsigned long a, b;
        char perms[8];
        unsigned long long kb;
        int consumed = 0;
        if (sscanf(line, "%lx-%lx %7s %*s %*s %*s %n", &a, &b, perms, &consumed) == 3 && consumed > 0 &&
            strchr(line, ':') != NULL && line[0] != ' ' && !(line[0] >= 'A' && line[0] <= 'Z'))
        {
            size_t n;
            FLUSH12903();
            start = a;
            end = b;
            haveMap = 1;
            rss = priv = 0;
            strncpy(path, line + consumed, sizeof path - 1);
            path[sizeof path - 1] = 0;
            n = strlen(path);
            while (n > 0 && (path[n - 1] == '\n' || path[n - 1] == ' '))
                path[--n] = 0;
            continue;
        }
        if (sscanf(line, "Rss: %llu kB", &kb) == 1)
            rss = (double)kb;
        else if (sscanf(line, "Private_Dirty: %llu kB", &kb) == 1)
            priv += (double)kb;
        else if (sscanf(line, "Private_Clean: %llu kB", &kb) == 1)
            priv += (double)kb;
    }
    FLUSH12903();
#undef FLUSH12903
    fclose(f);
    qsort(s_own, (size_t)s_nOwn, sizeof(Owner12903), ownerCmp12903);
    {
        char buf[4096];
        size_t len = 0;
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
        struct mallinfo mi = mallinfo(); /* (int fields: fine under 2 GB; mallinfo2 needs glibc 2.33, the build targets 2.28) */
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
        len += (size_t)snprintf(buf + len, sizeof buf - len,
                                "[mem] port 12903: in RAM %.0f MB (private %.0f MB). By owner, MB in RAM / private:", totalRss / 1024.0,
                                totalPriv / 1024.0);
        for (i = 0; i < s_nOwn && i < 14 && len < sizeof buf - 200; ++i)
        {
            if (s_own[i].rssKb < 512.0)
                break;
            len += (size_t)snprintf(buf + len, sizeof buf - len, "%s %s %.1f / %.1f", i ? "," : "", s_own[i].name,
                                    s_own[i].rssKb / 1024.0, s_own[i].privKb / 1024.0);
        }
        len += (size_t)snprintf(buf + len, sizeof buf - len,
                                ". Private blocks with no file (C heaps of other threads, the GPU driver's, ours): under 1 MB "
                                "%.0f (%.0f MB in RAM), 1-16 MB %.0f (%.0f of %.0f MB), 16 MB+ %.0f (%.0f of %.0f MB); biggest "
                                "(reserved / in RAM MB):",
                                bucketN[0], bucketRss[0] / 1024.0, bucketN[1], bucketRss[1] / 1024.0, bucketSize[1] / 1024.0,
                                bucketN[2], bucketRss[2] / 1024.0, bucketSize[2] / 1024.0);
        for (i = 0; i < 5 && top[i].sizeKb > 0 && len < sizeof buf - 80; ++i)
            len += (size_t)snprintf(buf + len, sizeof buf - len, "%s %lx %.0f / %.1f", i ? "," : "", top[i].start,
                                    top[i].sizeKb / 1024.0, top[i].rssKb / 1024.0);
        if (len < sizeof buf - 200)
            snprintf(buf + len, sizeof buf - len,
                     ". C heap's own count: main heap %.0f MB from the system, %.0f MB in use, %.0f MB in big blocks (%d), "
                     "%.0f MB free inside",
                     (double)(unsigned)mi.arena / 1048576.0, (double)(unsigned)mi.uordblks / 1048576.0,
                     (double)(unsigned)mi.hblkhd / 1048576.0, mi.hblks, (double)(unsigned)mi.fordblks / 1048576.0);
        fprintf(stderr, "%s\n", buf);
    }
}

static void *run12903(void *unused)
{
    struct timespec first = {20, 0}, every = {60, 0};
    (void)unused;
    pthread_setname_np(pthread_self(), "SHO mem map");
    nanosleep(&first, NULL);
    for (;;)
    {
        line12903();
        nanosleep(&every, NULL);
    }
    return NULL;
}

static atomic_int s_started12903 = 0;
void ps2xMemMap12903GameFrame(void)
{
    int expect = 0;
    const char *e;
    pthread_t t;
    if (atomic_load_explicit(&s_started12903, memory_order_relaxed) != 0 ||
        !atomic_compare_exchange_strong(&s_started12903, &expect, 1))
        return;
    e = getenv("PS2X_12903_OFF");
    if (e && e[0] && e[0] != '0')
    {
        fprintf(stderr, "[mem] port 12903: RAM by owner off (PS2X_12903_OFF=1)\n");
        return;
    }
    fprintf(stderr, "[mem] port 12903: RAM by owner (/proc/self/smaps) every 60 s (PS2X_12903_OFF=1: off)\n");
    if (pthread_create(&t, NULL, run12903, NULL) == 0)
        pthread_detach(t);
}
#endif
