/* port 13200 (12-19 5:43 AM CT: "test physical-disc reads later"; on-hold list started 12-24): THE GAME FROM A
   REAL DISC. The game always read its disc from an .iso image (ps2_iso.cpp, sho patch 0072). A PS2 DVD in the PC's
   DVD drive is the same ISO 9660 volume with the same 2048-byte sectors, so the image reader only needs a way to read
   the drive's sectors: this file. Everything above it (the file index, SH_psp_v2.pak's put-together SH.ARC, the
   movie and music streams) is unchanged and reads through ps2IsoRead as before.

   How a drive is read:
     - Windows: the volume "\\.\D:" opened with CreateFileW (read only, shared). A volume handle only takes reads that
       start and end on a sector, so every read goes through a 256 KB cache of whole sectors (128 of them), and a
       read the drive fails is tried twice more (100 ms apart) before it counts as an error. Its size: the drive's
       own answer (IOCTL_DISK_GET_LENGTH_INFO), else the ISO 9660 volume's.
     - Linux: the device "/dev/sr0" opened read only; the same cache and retries (pread). The user needs read access
       to the device (on most desktops the logged-in user has it; else the "optical" / "cdrom" group).
     - Other systems: no drives (an image only).
   Names: "D:", "D:\", "\\.\D:", "/dev/sr0", "/dev/cdrom", or "drive" = the first drive with Silent Hill Origins US
   in it. PS2X_13200_OFF=1: drives are never read (an image only, as before).

   port 13201: THE DISC READ TEST (ps2xDiscTest13201): every file read start to end, timed, optionally checked byte
   for byte against an image; then 200 random 64 KB reads in SH.ARC (a room load's pattern). Run by
   sho.exe --disc-read-test (disc\disc_read_test.bat / .sh). Plain C. */
#include "ps2x_drive_13200.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <winioctl.h>
#elif defined(__linux__) && !defined(__ANDROID__)
#define PS2X_DRIVE_13200_LINUX 1
#include <errno.h>
#include <fcntl.h>
#include <linux/fs.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#else
#include <time.h>
#endif
#if !defined(_WIN32) && !defined(PS2X_DRIVE_13200_LINUX)
#include <errno.h>
#endif

#define SECTOR_13200 2048u
#define CACHE_13200 (256u * 1024u)
#define RETRIES_13200 3

int ps2xDrive13200Off(void)
{
    static int s_off = -1;
    if (s_off < 0)
    {
        const char *e = getenv("PS2X_13200_OFF");
        s_off = (e && e[0] == '1') ? 1 : 0;
    }
    return s_off;
}

static void put13200(char *out, size_t cap, const char *text)
{
    if (!out || cap == 0u)
        return;
    snprintf(out, cap, "%s", text ? text : "");
}

static double now13200(void)
{
#if defined(_WIN32)
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
#else
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
#endif
}

static void sleepMs13200(int ms)
{
#if defined(_WIN32)
    Sleep((DWORD)ms);
#else
    struct timespec t;
    t.tv_sec = ms / 1000;
    t.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
#endif
}

/* ---------------------------------------------------------------- names */

#if defined(_WIN32)
static int isLetterColon13200(const char *p, size_t n)
{
    /* "D:", "D:\", "D:/" */
    if (n < 2u || n > 3u || !isalpha((unsigned char)p[0]) || p[1] != ':')
        return 0;
    return n == 2u || p[2] == '\\' || p[2] == '/';
}
#endif

int ps2xDrive13200IsDrivePath(const char *path)
{
    if (!path || !*path || ps2xDrive13200Off())
        return 0;
    const size_t n = strlen(path);
    if (n == 5u && (strcmp(path, "drive") == 0 || strcmp(path, "DRIVE") == 0))
        return 1;
#if defined(_WIN32)
    if (isLetterColon13200(path, n))
        return 1;
    if (n == 6u && (path[0] == '\\' || path[0] == '/') && (path[1] == '\\' || path[1] == '/') && path[2] == '.' &&
        (path[3] == '\\' || path[3] == '/') && isLetterColon13200(path + 4, 2u))
        return 1;
    return 0;
#elif defined(PS2X_DRIVE_13200_LINUX)
    return strncmp(path, "/dev/", 5) == 0 && n > 5u;
#else
    return 0;
#endif
}

int ps2xDrive13200Normalize(const char *path, char *out, size_t cap)
{
    if (!ps2xDrive13200IsDrivePath(path))
        return 0;
    if (strcmp(path, "drive") == 0 || strcmp(path, "DRIVE") == 0)
        return ps2xDrive13200Find(out, cap, NULL, 0u);
#if defined(_WIN32)
    const char letter = (char)toupper((unsigned char)(path[1] == ':' ? path[0] : path[4]));
    snprintf(out, cap, "\\\\.\\%c:", letter);
    return 1;
#else
    snprintf(out, cap, "%s", path);
    return 1;
#endif
}

void ps2xDrive13200Tag(const char *normalized, char *out, size_t cap)
{
    if (!normalized)
        normalized = "";
#if defined(_WIN32)
    const char *c = strchr(normalized, ':');
    if (c && c > normalized)
    {
        snprintf(out, cap, "%c", toupper((unsigned char)c[-1]));
        return;
    }
#endif
    const char *slash = strrchr(normalized, '/');
    snprintf(out, cap, "%s", slash ? slash + 1 : normalized);
}

int ps2xDrive13200List(char names[][64], int max)
{
    int count = 0;
#if defined(_WIN32)
    const DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26 && count < max; ++i)
    {
        if (!(mask & (1u << i)))
            continue;
        wchar_t root[4] = {(wchar_t)(L'A' + i), L':', L'\\', 0};
        if (GetDriveTypeW(root) == DRIVE_CDROM)
            snprintf(names[count++], 64, "\\\\.\\%c:", 'A' + i);
    }
#elif defined(PS2X_DRIVE_13200_LINUX)
    static const char *const kTry[] = {"/dev/sr0", "/dev/sr1", "/dev/sr2", "/dev/sr3", "/dev/cdrom", "/dev/dvd"};
    char seen[8][512];
    int nSeen = 0;
    for (size_t i = 0; i < sizeof kTry / sizeof kTry[0] && count < max; ++i)
    {
        struct stat st;
        if (stat(kTry[i], &st) != 0 || !S_ISBLK(st.st_mode))
            continue;
        char real[512];
        if (!realpath(kTry[i], real))
            snprintf(real, sizeof real, "%s", kTry[i]);
        int dup = 0;
        for (int k = 0; k < nSeen; ++k)
            if (strcmp(seen[k], real) == 0)
                dup = 1;
        if (dup)
            continue;
        if (nSeen < 8)
            snprintf(seen[nSeen++], sizeof seen[0], "%s", real);
        snprintf(names[count++], 64, "%s", kTry[i]);
    }
#else
    (void)names;
    (void)max;
#endif
    return count;
}

int ps2xDrive13200Find(char *out, size_t cap, char *why, size_t whyCap)
{
    char names[16][64];
    const int n = ps2xDrive13200List(names, 16);
    char seen[512] = "";
    if (n == 0)
    {
        put13200(why, whyCap, "no DVD drive found");
        return 0;
    }
    for (int i = 0; i < n; ++i)
    {
        char r[160] = "";
        Ps2xDisc13200 *d = ps2xDisc13200Open(names[i], r, sizeof r);
        if (d)
        {
            const int ok = ps2xDisc13200IsShoUs(d, r, sizeof r);
            ps2xDisc13200Close(d);
            if (ok)
            {
                put13200(out, cap, names[i]);
                return 1;
            }
        }
        const size_t used = strlen(seen);
        snprintf(seen + used, sizeof seen - used, "%s%s %s", used ? "; " : "", names[i], r);
    }
    put13200(why, whyCap, seen);
    return 0;
}

/* ---------------------------------------------------------------- a disc source */

struct Ps2xDisc13200
{
    int drive;
#if defined(_WIN32)
    HANDLE h;
#elif defined(PS2X_DRIVE_13200_LINUX)
    int fd;
#endif
    FILE *file; /* an image file (the read test's other side, or a non-drive build) */
    uint64_t size;
    uint8_t *cache; /* CACHE_13200 bytes, sector-aligned memory */
    uint64_t cacheAt;
    size_t cacheValid;
    Ps2xDiscStats13200 stats;
};

static void *alignedAlloc13200(size_t n)
{
#if defined(_WIN32)
    return _aligned_malloc(n, 4096u);
#else
    void *p = NULL;
    return posix_memalign(&p, 4096u, n) == 0 ? p : NULL;
#endif
}

static void alignedFree13200(void *p)
{
#if defined(_WIN32)
    _aligned_free(p);
#else
    free(p);
#endif
}

/* one device read of whole sectors at a sector offset: bytes read (0 at the end), -1 on error */
static long long deviceRead13200(Ps2xDisc13200 *d, uint64_t at, uint8_t *dst, size_t n)
{
    d->stats.deviceReads++;
    if (d->file)
    {
#if defined(_WIN32)
        if (_fseeki64(d->file, (long long)at, SEEK_SET) != 0)
            return -1;
#else
        if (fseeko(d->file, (off_t)at, SEEK_SET) != 0)
            return -1;
#endif
        const size_t r = fread(dst, 1u, n, d->file);
        if (r < n && ferror(d->file))
        {
            clearerr(d->file);
            return -1;
        }
        return (long long)r;
    }
#if defined(_WIN32)
    OVERLAPPED ov;
    memset(&ov, 0, sizeof ov);
    ov.Offset = (DWORD)(at & 0xFFFFFFFFu);
    ov.OffsetHigh = (DWORD)(at >> 32);
    DWORD got = 0;
    if (!ReadFile(d->h, dst, (DWORD)n, &got, &ov))
    {
        const DWORD e = GetLastError();
        if (e == ERROR_HANDLE_EOF)
            return 0;
        return -1;
    }
    return (long long)got;
#elif defined(PS2X_DRIVE_13200_LINUX)
    size_t done = 0;
    while (done < n)
    {
        const ssize_t r = pread(d->fd, dst + done, n - done, (off_t)(at + done));
        if (r < 0)
        {
            if (errno == EINTR)
                continue;
            return done ? (long long)done : -1;
        }
        if (r == 0)
            break;
        done += (size_t)r;
    }
    return (long long)done;
#else
    (void)at;
    (void)dst;
    (void)n;
    return -1;
#endif
}

/* fill the cache with the 256 KB block holding byte o (tried RETRIES_13200 times) */
static int fill13200(Ps2xDisc13200 *d, uint64_t o)
{
    const uint64_t at = o - (o % CACHE_13200);
    size_t want = CACHE_13200;
    if (d->size && at + want > d->size)
        want = (size_t)(d->size - at);
    /* round up to whole sectors (a volume handle takes nothing else) */
    want = (want + SECTOR_13200 - 1u) / SECTOR_13200 * SECTOR_13200;
    if (want == 0u)
    {
        d->cacheAt = at;
        d->cacheValid = 0u;
        return 1;
    }
    const double t0 = now13200();
    long long r = -1;
    for (int attempt = 0; attempt < RETRIES_13200; ++attempt)
    {
        if (attempt)
        {
            d->stats.retries++;
            sleepMs13200(100);
        }
        r = deviceRead13200(d, at, d->cache, want);
        if (r >= 0)
            break;
    }
    d->stats.seconds += now13200() - t0;
    if (r < 0)
    {
        d->stats.errors++;
        d->cacheValid = 0u;
        d->cacheAt = ~0ull;
        return 0;
    }
    d->cacheAt = at;
    d->cacheValid = (size_t)r;
    if (d->size && d->cacheAt + d->cacheValid > d->size)
        d->cacheValid = (size_t)(d->size - d->cacheAt);
    return 1;
}

static uint32_t le32_13200(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

#if defined(_WIN32)
static wchar_t *wide13200(const char *utf8)
{
    const int n = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, NULL, 0);
    if (n <= 0)
        return NULL;
    wchar_t *w = (wchar_t *)malloc(sizeof(wchar_t) * (size_t)n);
    if (w)
        MultiByteToWideChar(CP_UTF8, 0, utf8, -1, w, n);
    return w;
}
#endif

static FILE *openUtf8_13200(const char *path, const char *mode)
{
#if defined(_WIN32)
    wchar_t *w = wide13200(path), *m = wide13200(mode);
    FILE *f = (w && m) ? _wfopen(w, m) : NULL;
    free(w);
    free(m);
    return f;
#else
    return fopen(path, mode);
#endif
}

Ps2xDisc13200 *ps2xDisc13200Open(const char *path, char *why, size_t whyCap)
{
    if (!path || !*path)
    {
        put13200(why, whyCap, "no disc named");
        return NULL;
    }
    Ps2xDisc13200 *d = (Ps2xDisc13200 *)calloc(1u, sizeof *d);
    if (!d)
        return NULL;
    d->cacheAt = ~0ull;
#if defined(_WIN32)
    d->h = INVALID_HANDLE_VALUE;
#elif defined(PS2X_DRIVE_13200_LINUX)
    d->fd = -1;
#endif
    d->cache = (uint8_t *)alignedAlloc13200(CACHE_13200);
    if (!d->cache)
    {
        free(d);
        put13200(why, whyCap, "out of memory");
        return NULL;
    }
    char name[512];
    if (ps2xDrive13200IsDrivePath(path))
    {
        if (!ps2xDrive13200Normalize(path, name, sizeof name))
        {
            ps2xDisc13200Close(d);
            ps2xDrive13200Find(NULL, 0u, why, whyCap); /* (why: what each drive holds) */
            return NULL;
        }
        d->drive = 1;
#if defined(_WIN32)
        wchar_t *w = wide13200(name);
        d->h = w ? CreateFileW(w, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL)
                 : INVALID_HANDLE_VALUE;
        free(w);
        if (d->h == INVALID_HANDLE_VALUE)
        {
            const DWORD e = GetLastError();
            char r[160];
            snprintf(r, sizeof r, "%s can't be opened (%s, error %lu)", name,
                     e == ERROR_NOT_READY ? "no disc in the drive" : e == ERROR_ACCESS_DENIED ? "access denied" : "Windows said no",
                     (unsigned long)e);
            put13200(why, whyCap, r);
            ps2xDisc13200Close(d);
            return NULL;
        }
        DWORD ret = 0;
        /* reads up to the drive's real end, even past what its file system reports (best effort) */
        DeviceIoControl(d->h, FSCTL_ALLOW_EXTENDED_DASD_IO, NULL, 0, NULL, 0, &ret, NULL);
        GET_LENGTH_INFORMATION len;
        if (DeviceIoControl(d->h, IOCTL_DISK_GET_LENGTH_INFO, NULL, 0, &len, sizeof len, &ret, NULL))
            d->size = (uint64_t)len.Length.QuadPart;
#elif defined(PS2X_DRIVE_13200_LINUX)
        d->fd = open(name, O_RDONLY | O_CLOEXEC | O_NONBLOCK);
        if (d->fd < 0)
        {
            const int e = errno;
            char r[700];
            snprintf(r, sizeof r, "%s can't be opened (%s%s)", name, strerror(e),
                     e == EACCES ? ": your user needs read access to it: the optical or cdrom group" :
                     e == ENOMEDIUM ? ": no disc in the drive" : "");
            put13200(why, whyCap, r);
            ps2xDisc13200Close(d);
            return NULL;
        }
        /* back to blocking reads (O_NONBLOCK only lets an empty tray open without waiting) */
        const int fl = fcntl(d->fd, F_GETFL);
        if (fl >= 0)
            fcntl(d->fd, F_SETFL, fl & ~O_NONBLOCK);
        unsigned long long bytes = 0;
        if (ioctl(d->fd, BLKGETSIZE64, &bytes) == 0)
            d->size = (uint64_t)bytes;
#else
        put13200(why, whyCap, "disc drives can't be read on this system");
        ps2xDisc13200Close(d);
        return NULL;
#endif
    }
    else
    {
        snprintf(name, sizeof name, "%s", path);
        d->file = openUtf8_13200(name, "rb");
        if (!d->file)
        {
            char r[600];
            snprintf(r, sizeof r, "%s can't be opened", name);
            put13200(why, whyCap, r);
            ps2xDisc13200Close(d);
            return NULL;
        }
#if defined(_WIN32)
        if (_fseeki64(d->file, 0, SEEK_END) == 0)
            d->size = (uint64_t)_ftelli64(d->file);
#else
        if (fseeko(d->file, 0, SEEK_END) == 0)
            d->size = (uint64_t)ftello(d->file);
#endif
    }
    /* the ISO 9660 volume: "CD001" at sector 16; its volume size when the drive didn't say */
    uint8_t pvd[SECTOR_13200];
    size_t got = 0;
    const uint64_t keep = d->size;
    if (!ps2xDisc13200Read(d, 16u * SECTOR_13200, pvd, sizeof pvd, &got) || got != sizeof pvd || pvd[0] != 1u ||
        memcmp(pvd + 1, "CD001", 5) != 0)
    {
        put13200(why, whyCap, d->drive ? "the disc in the drive isn't a PS2 / ISO 9660 disc (or couldn't be read)"
                                       : "isn't an ISO 9660 disc image");
        ps2xDisc13200Close(d);
        return NULL;
    }
    const uint64_t volume = (uint64_t)le32_13200(pvd + 80) * SECTOR_13200;
    if (keep == 0u || (d->drive && volume > keep))
        d->size = volume;
    d->cacheAt = ~0ull; /* (filled before the size was known) */
    d->cacheValid = 0u;
    put13200(why, whyCap, "");
    return d;
}

void ps2xDisc13200Close(Ps2xDisc13200 *d)
{
    if (!d)
        return;
#if defined(_WIN32)
    if (d->h != INVALID_HANDLE_VALUE && d->h != NULL)
        CloseHandle(d->h);
#elif defined(PS2X_DRIVE_13200_LINUX)
    if (d->fd >= 0)
        close(d->fd);
#endif
    if (d->file)
        fclose(d->file);
    alignedFree13200(d->cache);
    free(d);
}

int ps2xDisc13200Read(Ps2xDisc13200 *d, uint64_t offset, void *dst, size_t n, size_t *got)
{
    if (got)
        *got = 0u;
    if (!d || (!dst && n))
        return 0;
    uint8_t *out = (uint8_t *)dst;
    size_t done = 0u;
    while (done < n)
    {
        const uint64_t o = offset + done;
        if (d->size && o >= d->size)
            break;
        if (!(d->cacheAt != ~0ull && o >= d->cacheAt && o < d->cacheAt + d->cacheValid))
        {
            if (!fill13200(d, o))
            {
                if (got)
                    *got = done;
                return 0;
            }
            if (o >= d->cacheAt + d->cacheValid)
                break; /* (the end) */
        }
        size_t k = (size_t)(d->cacheAt + d->cacheValid - o);
        if (k > n - done)
            k = n - done;
        memcpy(out + done, d->cache + (o - d->cacheAt), k);
        done += k;
    }
    d->stats.bytes += done;
    if (got)
        *got = done;
    return 1;
}

uint64_t ps2xDisc13200Size(const Ps2xDisc13200 *d) { return d ? d->size : 0u; }
int ps2xDisc13200IsDrive(const Ps2xDisc13200 *d) { return d ? d->drive : 0; }

void ps2xDisc13200Stats(const Ps2xDisc13200 *d, Ps2xDiscStats13200 *out)
{
    if (!out)
        return;
    if (d)
        *out = d->stats;
    else
        memset(out, 0, sizeof *out);
}

/* ---------------------------------------------------------------- the ISO 9660 file list */

typedef struct
{
    char path[200]; /* "MOVIES/L/LOGOW.PSS" (no ";1") */
    uint32_t lba;
    uint64_t size;
} File13201;

typedef struct
{
    File13201 *v;
    int n, cap;
} Files13201;

static void add13201(Files13201 *fs, const char *path, uint32_t lba, uint64_t size)
{
    if (fs->n == fs->cap)
    {
        const int cap = fs->cap ? fs->cap * 2 : 256;
        File13201 *v = (File13201 *)realloc(fs->v, sizeof *v * (size_t)cap);
        if (!v)
            return;
        fs->v = v;
        fs->cap = cap;
    }
    File13201 *f = &fs->v[fs->n++];
    snprintf(f->path, sizeof f->path, "%s", path);
    f->lba = lba;
    f->size = size;
}

static void walk13201(Ps2xDisc13200 *d, uint32_t lba, uint32_t size, const char *prefix, int depth, Files13201 *fs)
{
    if (depth > 8 || size == 0u || size > (4u << 20))
        return;
    uint8_t *dir = (uint8_t *)malloc(size);
    size_t got = 0;
    if (!dir || !ps2xDisc13200Read(d, (uint64_t)lba * SECTOR_13200, dir, size, &got) || got != size)
    {
        free(dir);
        return;
    }
    for (uint32_t o = 0; o < size;)
    {
        const uint8_t len = dir[o];
        if (len == 0u) /* records don't cross sectors */
        {
            o = (o / SECTOR_13200 + 1u) * SECTOR_13200;
            continue;
        }
        if (o + len > size || len < 34u)
            break;
        const uint8_t nameLen = dir[o + 32];
        const uint8_t flags = dir[o + 25];
        if (!(nameLen == 1u && (dir[o + 33] == 0u || dir[o + 33] == 1u)) && 33u + nameLen <= len)
        {
            char name[128];
            size_t k = nameLen < sizeof name - 1u ? nameLen : sizeof name - 1u;
            memcpy(name, dir + o + 33, k);
            name[k] = '\0';
            char *semi = strchr(name, ';');
            if (semi)
                *semi = '\0';
            char path[200];
            snprintf(path, sizeof path, "%s%s%s", prefix, *prefix ? "/" : "", name);
            const uint32_t elba = le32_13200(dir + o + 2), esize = le32_13200(dir + o + 10);
            if (flags & 2u)
                walk13201(d, elba, esize, path, depth + 1, fs);
            else
                add13201(fs, path, elba, esize);
        }
        o += len;
    }
    free(dir);
}

static int list13201(Ps2xDisc13200 *d, Files13201 *fs)
{
    uint8_t pvd[SECTOR_13200];
    size_t got = 0;
    if (!ps2xDisc13200Read(d, 16u * SECTOR_13200, pvd, sizeof pvd, &got) || got != sizeof pvd)
        return 0;
    walk13201(d, le32_13200(pvd + 156 + 2), le32_13200(pvd + 156 + 10), "", 0, fs);
    return fs->n;
}

static const File13201 *find13201(const Files13201 *fs, const char *path)
{
    for (int i = 0; i < fs->n; ++i)
    {
        const char *a = fs->v[i].path, *b = path;
        while (*a && *b && toupper((unsigned char)*a) == toupper((unsigned char)*b))
            ++a, ++b;
        if (!*a && !*b)
            return &fs->v[i];
    }
    return NULL;
}

int ps2xDisc13200IsShoUs(Ps2xDisc13200 *d, char *why, size_t whyCap)
{
    Files13201 fs = {0};
    list13201(d, &fs);
    const File13201 *cnf = find13201(&fs, "SYSTEM.CNF");
    int ok = 0;
    if (!cnf || cnf->size == 0u || cnf->size > 4096u)
        put13200(why, whyCap, fs.n ? "holds a disc that isn't a PS2 game (no SYSTEM.CNF)" : "holds no readable disc");
    else
    {
        char text[4097];
        size_t got = 0;
        if (!ps2xDisc13200Read(d, (uint64_t)cnf->lba * SECTOR_13200, text, (size_t)cnf->size, &got))
            got = 0;
        text[got] = '\0';
        for (char *p = text; *p; ++p)
            *p = (char)toupper((unsigned char)*p);
        const char *boot = strstr(text, "BOOT2");
        const char *slus = boot ? strstr(boot, "SLUS_217.31") : NULL;
        const char *eol = boot ? strpbrk(boot, "\r\n") : NULL;
        if (slus && (!eol || slus < eol))
            ok = 1;
        else
            put13200(why, whyCap, boot ? "holds another PS2 game (Silent Hill Origins US boots SLUS_217.31)"
                                       : "holds a disc that isn't a PS2 game (no BOOT2)");
    }
    free(fs.v);
    if (ok)
        put13200(why, whyCap, "");
    return ok;
}

/* ---------------------------------------------------------------- port 13201: the read test */

static uint32_t crcTable13201[256];
static void crcInit13201(void)
{
    for (uint32_t i = 0; i < 256u; ++i)
    {
        uint32_t c = i;
        for (int k = 0; k < 8; ++k)
            c = (c & 1u) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        crcTable13201[i] = c;
    }
}
static uint32_t crc13201(uint32_t crc, const uint8_t *p, size_t n)
{
    crc = ~crc;
    while (n--)
        crc = crcTable13201[(crc ^ *p++) & 0xFFu] ^ (crc >> 8);
    return ~crc;
}

typedef struct
{
    FILE *report;
    void (*say)(const char *);
} Out13201;

#if defined(__GNUC__) || defined(__clang__)
static void line13201(Out13201 *o, int toConsole, const char *fmt, ...) __attribute__((format(printf, 3, 4)));
#endif
static void line13201(Out13201 *o, int toConsole, const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (o->report)
    {
        fputs(buf, o->report);
        fputc('\n', o->report);
        fflush(o->report);
    }
    if (toConsole && o->say)
        o->say(buf);
}

int ps2xDiscTest13201(const char *source, const char *compareWith, const char *report, int quick,
                      void (*say)(const char *line))
{
    crcInit13201();
    Out13201 out = {report && *report ? openUtf8_13200(report, "w") : NULL, say};
    char why[600] = "";
    line13201(&out, 1, "Disc read test (port 13201): %s%s", source ? source : "(none)", quick ? " (quick)" : "");
    Ps2xDisc13200 *d = ps2xDisc13200Open(source, why, sizeof why);
    if (!d)
    {
        line13201(&out, 1, "RESULT: can't read the disc: %s", why);
        if (out.report)
            fclose(out.report);
        return 2;
    }
    const int isSho = ps2xDisc13200IsShoUs(d, why, sizeof why);
    line13201(&out, 1, "%s, %.1f MB; %s", ps2xDisc13200IsDrive(d) ? "a disc drive" : "a disc image",
              (double)ps2xDisc13200Size(d) / 1048576.0, isSho ? "Silent Hill Origins US (boots SLUS_217.31)" : why);
    Ps2xDisc13200 *img = NULL;
    Files13201 imgFiles = {0};
    if (compareWith && *compareWith)
    {
        char why2[600] = "";
        img = ps2xDisc13200Open(compareWith, why2, sizeof why2);
        if (img)
        {
            list13201(img, &imgFiles);
            line13201(&out, 1, "Each file is checked byte for byte against %s (%d files)", compareWith, imgFiles.n);
        }
        else
            line13201(&out, 1, "No check against an image: %s", why2);
    }
    Files13201 files = {0};
    list13201(d, &files);
    line13201(&out, 1, "%d files on the disc", files.n);
    line13201(&out, 0, "%s", "");
    line13201(&out, 0, "file | MB | MB/s | crc32 | check");

    const size_t chunk = 1u << 20;
    uint8_t *a = (uint8_t *)malloc(chunk), *b = (uint8_t *)malloc(chunk);
    int failed = 0, different = 0, missing = 0, unreadable = 0;
    uint64_t total = 0;
    const double tAll = now13200();
    for (int i = 0; i < files.n && a && b; ++i)
    {
        const File13201 *f = &files.v[i];
        uint64_t want = f->size;
        int part = 0;
        if (quick)
        {
            if (strcmp(f->path, "SYSTEM.CNF") != 0 && strcmp(f->path, "SLUS_217.31") != 0 && strcmp(f->path, "SH.ARC") != 0)
                continue;
            if (want > (64u << 20))
                want = 64u << 20, part = 1;
        }
        const File13201 *g = img ? find13201(&imgFiles, f->path) : NULL;
        uint32_t crc = 0;
        int bad = 0, diff = 0;
        uint64_t firstDiff = 0;
        const double t0 = now13200();
        for (uint64_t at = 0; at < want;)
        {
            const size_t n = (size_t)(want - at < chunk ? want - at : chunk);
            size_t got = 0;
            if (!ps2xDisc13200Read(d, (uint64_t)f->lba * SECTOR_13200 + at, a, n, &got) || got != n)
            {
                bad = 1;
                break;
            }
            crc = crc13201(crc, a, n);
            if (g && !diff)
            {
                size_t got2 = 0;
                if (g->size != f->size || !ps2xDisc13200Read(img, (uint64_t)g->lba * SECTOR_13200 + at, b, n, &got2) || got2 != n ||
                    memcmp(a, b, n) != 0)
                {
                    diff = 1;
                    firstDiff = at;
                }
            }
            at += n;
            total += n;
        }
        const double secs = now13200() - t0;
        const double mb = (double)want / 1048576.0;
        const char *check = bad ? "READ ERROR" : !img ? "-" : !g ? "NOT IN THE IMAGE" : diff ? "DIFFERENT" : "same";
        if (bad)
            ++unreadable;
        else if (img && !g)
            ++missing;
        else if (diff)
            ++different;
        line13201(&out, 0, "%s%s | %.2f | %.1f | %08X | %s", f->path, part ? " (first 64 MB)" : "", mb,
                  secs > 0.0 ? mb / secs : 0.0, crc, check);
        if (diff)
            line13201(&out, 0, "  first difference in the 1 MB piece at byte %llu", (unsigned long long)firstDiff);
        if (bad || diff || mb >= 32.0 || quick)
            line13201(&out, 1, "  %s: %.1f MB, %.1f MB/s, %s (%d of %d)", f->path, mb, secs > 0.0 ? mb / secs : 0.0, check, i + 1, files.n);
    }
    const double allSecs = now13200() - tAll;
    failed = unreadable + different + missing;

    /* 200 reads of 64 KB at random places in SH.ARC (a room load jumps around the archive like this) */
    const File13201 *arc = find13201(&files, "SH.ARC");
    double seekSum = 0.0, seekMax = 0.0;
    int seeks = 0, seekErrors = 0;
    if (arc && arc->size > (1u << 20) && a)
    {
        uint32_t r = 13201u;
        for (int i = 0; i < 200; ++i)
        {
            r = r * 1664525u + 1013904223u;
            const uint64_t at = ((uint64_t)arc->lba * SECTOR_13200 + (uint64_t)(r % (uint32_t)(arc->size - 65536u))) & ~(uint64_t)(SECTOR_13200 - 1u);
            d->cacheAt = ~0ull; /* (a real trip to the disc every time) */
            d->cacheValid = 0u;
            size_t got = 0;
            const double t0 = now13200();
            if (!ps2xDisc13200Read(d, at, a, 65536u, &got) || got != 65536u)
                ++seekErrors;
            const double ms = (now13200() - t0) * 1000.0;
            seekSum += ms;
            if (ms > seekMax)
                seekMax = ms;
            ++seeks;
        }
    }
    Ps2xDiscStats13200 st;
    ps2xDisc13200Stats(d, &st);
    line13201(&out, 0, "%s", "");
    line13201(&out, 1, "Read %.1f MB in %.1f s: %.1f MB/s on average (a PS2's own drive reads up to about 5 MB/s)",
              (double)total / 1048576.0, allSecs, allSecs > 0.0 ? (double)total / 1048576.0 / allSecs : 0.0);
    if (seeks)
        line13201(&out, 1, "Random 64 KB reads in SH.ARC: %d, %.1f ms each on average, slowest %.1f ms, %d failed", seeks,
                  seekSum / seeks, seekMax, seekErrors);
    line13201(&out, 1, "Drive reads %llu, tried again %llu, failed after every try %llu",
              (unsigned long long)st.deviceReads, (unsigned long long)st.retries, (unsigned long long)st.errors);
    if (img)
        line13201(&out, 1, "Against the image: %d different, %d not in the image, %d unreadable", different, missing, unreadable);
    const int result = (failed || seekErrors) ? 1 : 0;
    line13201(&out, 1, "RESULT: %s", result == 0 ? (img ? "every file read, and every file is the same as the image"
                                                        : "every file read without an error")
                                                : "some reads failed or files differ (see the list above)");
    free(a);
    free(b);
    free(files.v);
    free(imgFiles.v);
    ps2xDisc13200Close(img);
    ps2xDisc13200Close(d);
    if (out.report)
        fclose(out.report);
    return result;
}
