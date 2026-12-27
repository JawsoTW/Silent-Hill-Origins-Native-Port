/* port 12600: the frame recorder (ps2x_rec_12600.h). Plain C. */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L /* (clock_gettime) */
#endif
#include "ps2x_rec_12600.h"
#include "ps2x_render.h"
#include "ps2x_spot_12603.h" /* port 12603 */

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#endif

enum
{
    REC_FRAMES = 300,     /* about 10 s at 30 fps */
    REC_EVENTS = 4096,
    REC_DRAWS = 4096,     /* listed per frame (more are counted) */
    REC_LISTED = 3,       /* frames whose draws are kept one by one */
    REC_IDS = 65536,      /* programs / textures by id (an id past it shares a slot) */
    REC_FILES = 20,       /* files written in one run at most */
    REC_BIG_READ = 262144 /* a disc read this big is listed */
};

typedef struct
{
    uint64_t index;
    double t, ms;
    char room[40];
    uint32_t draws, clears, blits, texNew, texUploads, progs, reads, tris;
    uint64_t texBytes, readBytes;
    double progMs;
} RecFrame;

typedef struct
{
    uint64_t frame;
    int kind;
    char text[72];
    uint64_t a, b;
} RecEvent;

typedef struct
{
    uint32_t target, prog, mode, count, tex0, tex1;
    uint16_t w0, h0;
    uint8_t blend, depthTest, depthWrite, cull, colorMask, fmt0;
    int32_t src, dst, depthFunc;
    int32_t noDepth; /* port 12609: a draw that changed nothing drawn again without the depth test: its pixels (-1: not tried) */
    int32_t vpW, vpH;
    int32_t changed; /* port 12602: pixels the draw changed (-1: not checked) */
    uint32_t after;  /* port 12602: the target's picture after it (a hash) */
    uint8_t skipped; /* port 12800: left out by the debugger */
} RecDraw;

typedef struct
{
    uint64_t frame;
    uint32_t count, total;
    RecDraw d[REC_DRAWS];
} RecList;

static struct
{
    int on;
    char dir[1024];
    double slowMs;
    const PxrBackend *real;
    PxrBackend wrapped;
    /* window thread */
    RecFrame frames[REC_FRAMES];
    uint64_t frameNo; /* the frame being drawn */
    double t0, frameStart, lastSlowDump; /* t0: when the recorder started (times are from it) */
    RecList lists[REC_LISTED];
    uint32_t progKey[REC_IDS];
    uint32_t texKey[REC_IDS];
    uint16_t texW[REC_IDS], texH[REC_IDS];
    uint8_t texFmt[REC_IDS];
    int files;
    int done;
    int keep;         /* port 12800: turned on by the debugger: no files of its own */
    uint32_t skip[64]; /* port 12800: draw numbers left out (+1; 0 = free) */
    int skipCount;
    /* any thread */
    atomic_flag lock;
    RecEvent events[REC_EVENTS];
    uint64_t eventCount;
    atomic_uint_fast64_t readsNow, readBytesNow, frameNow;
    char want[64];   /* a file asked for: its word ("" none) */
    char check[1024]; /* port 12602: the draw check's file ("" none) */
    /* port 12602 (window thread) */
    int checking;
    char checkPath[1024];
    PxrTarget snapTarget[8];
    unsigned char *snap[8];
    size_t snapBytes[8];
    int snapValid[8];
    unsigned char *readBuf;
    size_t readBufBytes;
    /* port 12609: the checked frame's clears and notes (camera), in order, for its draw check file */
    char notes12609[16384];
    size_t notesLen12609;
} R;

/* port 12609 (the PSP elevator's olive screen, 12-25): in the draw check (12602), a draw that changed nothing with the
 * depth test on is drawn once more without it, so the file tells "hidden by depth" (it lands then) from "off the
 * picture / thrown away by its position" (still nothing); and the frame's clears (colour, depth value, scissor) and the
 * camera the picture used are written too. Test step only (drawcheck); PS2X_12609_OFF=1: as 12602. */
static int on12609(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_12609_OFF");
        v = (e && e[0] == '1') ? 0 : 1;
    }
    return v;
}
static void note12609(const char *text)
{
    if (!text || R.notesLen12609 + 2u >= sizeof R.notes12609)
        return;
    int n = snprintf(R.notes12609 + R.notesLen12609, sizeof R.notes12609 - R.notesLen12609, "%s\n", text);
    if (n > 0)
        R.notesLen12609 += (size_t)n < sizeof R.notes12609 - R.notesLen12609 ? (size_t)n : sizeof R.notes12609 - R.notesLen12609 - 1u;
}

static double nowMs(void)
{
#if defined(_WIN32)
    static LARGE_INTEGER f;
    LARGE_INTEGER c;
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
#endif
}

static void lockR(void)
{
    while (atomic_flag_test_and_set_explicit(&R.lock, memory_order_acquire))
        ;
}
static void unlockR(void) { atomic_flag_clear_explicit(&R.lock, memory_order_release); }

static uint32_t fnv(uint32_t h, const void *p, size_t n)
{
    const unsigned char *b = (const unsigned char *)p;
    for (size_t i = 0; i < n; ++i)
        h = (h ^ b[i]) * 16777619u;
    return h;
}

static void copyText(char *out, size_t max, const char *in)
{
    size_t i = 0;
    if (in)
        for (; in[i] && i + 1 < max; ++i)
            out[i] = (in[i] >= 32 && in[i] < 127) ? in[i] : '?';
    out[i] = 0;
}

/* ---- the wrapped calls ---- */

static RecFrame *curFrame(void) { return &R.frames[R.frameNo % REC_FRAMES]; }
static RecList *curList(void) { return &R.lists[R.frameNo % REC_LISTED]; }

static int snapSlot(PxrTarget f)
{
    for (int i = 0; i < 8; ++i)
        if (R.snap[i] && R.snapTarget[i] == f)
            return i;
    for (int i = 0; i < 8; ++i)
        if (!R.snap[i] || !R.snapValid[i])
        {
            R.snapTarget[i] = f;
            R.snapValid[i] = 0;
            return i;
        }
    return -1;
}

/* port 12602: the target's picture now, into buf (bytes in *n); 0: can't be read */
static int readTarget(PxrTarget f, unsigned char **buf, size_t *have, size_t *n)
{
    int w = 0, h = 0, cf = 0, hd = 0;
    if (!R.real->targetInfo || !R.real->readPixels)
        return 0;
    R.real->targetInfo(f, &w, &h, &cf, &hd);
    if (w <= 0 || h <= 0 || cf == 0)
        return 0;
    const int bpp = f == 0 ? 4 : pxrFormatBytes(cf);
    if (bpp <= 0)
        return 0;
    const size_t bytes = (size_t)w * (size_t)h * (size_t)bpp;
    if (*have < bytes)
    {
        unsigned char *nb = (unsigned char *)realloc(*buf, bytes);
        if (!nb)
            return 0;
        *buf = nb;
        *have = bytes;
    }
    if (!R.real->readPixels(f, 0, 0, w, h, *buf))
        return 0;
    *n = bytes;
    return bpp;
}

static void checkDraw(PxrTarget f, const PxrState *s, const PxrDraw *d, RecDraw *rd)
{
    const int k = snapSlot(f);
    size_t n = 0;
    if (k < 0)
    {
        R.real->draw(f, s, d);
        return;
    }
    if (!R.snapValid[k])
    {
        size_t got = 0;
        if (!readTarget(f, &R.snap[k], &R.snapBytes[k], &got))
        {
            R.real->draw(f, s, d);
            return;
        }
        R.snapValid[k] = 1;
    }
    R.real->draw(f, s, d);
    const int bpp = readTarget(f, &R.readBuf, &R.readBufBytes, &n);
    if (!bpp || n > R.snapBytes[k])
    {
        R.snapValid[k] = 0;
        return;
    }
    int32_t changed = 0;
    for (size_t i = 0; i < n; i += (size_t)bpp)
        if (memcmp(R.readBuf + i, R.snap[k] + i, (size_t)bpp) != 0)
            ++changed;
    rd->changed = changed;
    rd->after = fnv(2166136261u, R.readBuf, n);
    memcpy(R.snap[k], R.readBuf, n);
    /* port 12609: nothing landed with the depth test on: once more without it (this test frame only) */
    if (changed == 0 && s->depthTest && on12609())
    {
        PxrState s2 = *s;
        s2.depthTest = 0;
        s2.depthWrite = 0;
        R.real->draw(f, &s2, d);
        size_t n2 = 0;
        const int bpp2 = readTarget(f, &R.readBuf, &R.readBufBytes, &n2);
        if (bpp2 == bpp && n2 == n)
        {
            int32_t c2 = 0;
            for (size_t i = 0; i < n2; i += (size_t)bpp2)
                if (memcmp(R.readBuf + i, R.snap[k] + i, (size_t)bpp2) != 0)
                    ++c2;
            rd->noDepth = c2;
            memcpy(R.snap[k], R.readBuf, n2);
        }
        else
            R.snapValid[k] = 0;
    }
}

static void wDraw(PxrTarget f, const PxrState *s, const PxrDraw *d)
{
    RecFrame *fr = curFrame();
    RecList *l = curList();
    ++fr->draws;
    if (d && (d->mode == 4u /* TRIANGLES */))
        fr->tris += d->count / 3u;
    else if (d && (d->mode == 5u || d->mode == 6u))
        fr->tris += d->count > 2u ? d->count - 2u : 0u;
    ++l->total;
    RecDraw *rd = l->count < REC_DRAWS ? &l->d[l->count++] : NULL;
    if (rd && d && s)
    {
        memset(rd, 0, sizeof *rd);
        rd->target = f;
        rd->prog = R.progKey[d->prog % REC_IDS];
        rd->mode = d->mode;
        rd->count = d->count;
        const PxrTex t0 = d->units ? d->units[0] : 0u, t1 = d->units ? d->units[1] : 0u;
        const PxrTex a0 = d->arrays ? d->arrays[0] : 0u;
        const PxrTex u0 = t0 ? t0 : a0;
        rd->tex0 = u0 ? R.texKey[u0 % REC_IDS] : 0u;
        rd->tex1 = t1 ? R.texKey[t1 % REC_IDS] : 0u;
        rd->w0 = u0 ? R.texW[u0 % REC_IDS] : 0u;
        rd->h0 = u0 ? R.texH[u0 % REC_IDS] : 0u;
        rd->fmt0 = u0 ? R.texFmt[u0 % REC_IDS] : 0u;
        rd->blend = s->blend;
        rd->depthTest = s->depthTest;
        rd->depthWrite = s->depthWrite;
        rd->cull = s->cull;
        rd->colorMask = s->colorMask;
        rd->src = s->src;
        rd->dst = s->dst;
        rd->depthFunc = s->depthFunc;
        rd->vpW = s->viewport[2];
        rd->noDepth = -1;
        rd->vpH = s->viewport[3];
        rd->changed = -1;
    }
    if (R.skipCount > 0) /* port 12800: a draw the debugger left out */
    {
        const uint32_t n = l->total; /* (this draw's number + 1) */
        for (int i = 0; i < 64; ++i)
            if (R.skip[i] == n)
            {
                if (rd)
                    rd->skipped = 1;
                return;
            }
    }
    if (R.checking && rd && d && s)
        checkDraw(f, s, d, rd);
    else
        R.real->draw(f, s, d);
}

static void dropSnap(PxrTarget f)
{
    for (int i = 0; i < 8; ++i)
        if (R.snap[i] && R.snapTarget[i] == f)
            R.snapValid[i] = 0;
}

static void wClear(PxrTarget f, const PxrState *s, int color, const float rgba[4], int depth, float z)
{
    ++curFrame()->clears;
    R.real->clear(f, s, color, rgba, depth, z);
    if (R.checking)
    {
        dropSnap(f);
        if (on12609()) /* port 12609 */
        {
            char t[256];
            snprintf(t, sizeof t, "  clear before draw #%u: target %u  colour %s %.3f %.3f %.3f %.3f  depth %s %.6f  scissor %s %d %d %dx%d  view %d %d %dx%d",
                     curList()->total, (unsigned)f, color ? "on" : "off", rgba ? rgba[0] : 0.0f, rgba ? rgba[1] : 0.0f, rgba ? rgba[2] : 0.0f,
                     rgba ? rgba[3] : 0.0f, depth ? "on" : "off", z, s && s->scissorTest ? "on" : "off", s ? s->scissor[0] : 0,
                     s ? s->scissor[1] : 0, s ? s->scissor[2] : 0, s ? s->scissor[3] : 0, s ? s->viewport[0] : 0, s ? s->viewport[1] : 0,
                     s ? s->viewport[2] : 0, s ? s->viewport[3] : 0);
            note12609(t);
        }
    }
}

static void wBlit(PxrTarget src, PxrTarget dst, const int s[4], const int d[4], int color, int depth, int linear)
{
    ++curFrame()->blits;
    R.real->blit(src, dst, s, d, color, depth, linear);
    if (R.checking)
        dropSnap(dst);
}

static void wTexImage(PxrTex t, int format, int w, int h, int layers, int levels)
{
    ++curFrame()->texNew;
    const uint32_t i = t % REC_IDS;
    R.texW[i] = (uint16_t)(w > 65535 ? 65535 : w);
    R.texH[i] = (uint16_t)(h > 65535 ? 65535 : h);
    R.texFmt[i] = (uint8_t)format;
    const int32_t dims[4] = {w, h, format, layers};
    R.texKey[i] = fnv(2166136261u, dims, sizeof dims);
    R.real->texImage(t, format, w, h, layers, levels);
}

static void wTexUpload(PxrTex t, int level, int layer, int x, int y, int w, int h, const void *pixels)
{
    RecFrame *fr = curFrame();
    const uint32_t i = t % REC_IDS;
    const int bpp = pxrFormatBytes(R.texFmt[i]);
    const size_t bytes = (size_t)(w > 0 ? w : 0) * (size_t)(h > 0 ? h : 0) * (size_t)(bpp > 0 ? bpp : 4);
    ++fr->texUploads;
    fr->texBytes += bytes;
    /* a texture's key: its size and the start of its first full picture (the same picture on every renderer) */
    if (pixels && level == 0 && layer == 0 && x == 0 && y == 0 && w == R.texW[i] && h == R.texH[i])
    {
        const int32_t dims[3] = {w, h, R.texFmt[i]};
        R.texKey[i] = fnv(fnv(2166136261u, dims, sizeof dims), pixels, bytes < 16384u ? bytes : 16384u);
    }
    R.real->texUpload(t, level, layer, x, y, w, h, pixels);
}

static int wProgLink(PxrProg p, const char *vs, const char *fs, const char *const *names, const int *locs, int n)
{
    const double t0 = nowMs();
    const int ok = R.real->progLink(p, vs, fs, names, locs, n);
    const double ms = nowMs() - t0;
    RecFrame *fr = curFrame();
    ++fr->progs;
    fr->progMs += ms;
    uint32_t key = fnv(2166136261u, vs ? vs : "", vs ? strlen(vs) : 0u);
    key = fnv(key, fs ? fs : "", fs ? strlen(fs) : 0u);
    R.progKey[p % REC_IDS] = key;
    if (ms >= 20.0)
    {
        char b[72];
        snprintf(b, sizeof b, "program %08x linked in %.0f ms%s", key, ms, ok ? "" : " (failed)");
        ps2xRecEvent12600(PS2X_REC_NOTE, b, 0, 0);
    }
    return ok;
}

/* ---- the switch ---- */

void ps2xRecSetup12600(int iniOn, int debugTools, const char *logsDir)
{
    const char *e = getenv("PS2X_12600_ON");
    const int want = iniOn || (e && e[0] == '1');
    if (!want)
        return;
    if (!debugTools)
    {
        fprintf(stderr, "[rec] port 12600: the frame recorder needs the debug tools (debug\\sho_debug.dll): off\n");
        return;
    }
    /* the logs folder as given (UTF-8 kept), ending in a slash */
    snprintf(R.dir, sizeof R.dir - 2, "%s", logsDir ? logsDir : "");
    const size_t dl = strlen(R.dir);
    if (dl && R.dir[dl - 1] != '/' && R.dir[dl - 1] != '\\')
        strcat(R.dir, "/");
    const char *slow = getenv("PS2X_12600_SLOW_MS");
    R.slowMs = slow && atof(slow) > 0.0 ? atof(slow) : 100.0;
    R.lastSlowDump = -1e12;
    R.t0 = R.frameStart = nowMs();
    R.on = 1;
    atexit(ps2xRecShutdown12600);
    fprintf(stderr, "[rec] port 12600: the frame recorder is on (the last %d frames; written to logs\\rec12600_*.txt on a frame over %.0f ms, a test's record step and the game's end)\n",
            REC_FRAMES, R.slowMs);
}

int ps2xRecOn12600(void) { return R.on; }

const struct PxrBackend *ps2xRecWrap12600(const struct PxrBackend *b)
{
    if (!R.on || !b || b == &R.wrapped) /* (the wrapped table given back: kept as it is) */
        return b;
    R.real = b;
    R.wrapped = *b;
    if (b->draw)
        R.wrapped.draw = wDraw;
    if (b->clear)
        R.wrapped.clear = wClear;
    if (b->blit)
        R.wrapped.blit = wBlit;
    if (b->texImage)
        R.wrapped.texImage = wTexImage;
    if (b->texUpload)
        R.wrapped.texUpload = wTexUpload;
    if (b->progLink)
        R.wrapped.progLink = wProgLink;
    fprintf(stderr, "[rec] port 12600: recording the draws of the %s backend\n", b->name ? b->name : "?");
    return &R.wrapped;
}

void ps2xRecEvent12600(int kind, const char *text, uint64_t a, uint64_t b)
{
    if (!R.on)
        return;
    lockR();
    RecEvent *e = &R.events[R.eventCount % REC_EVENTS];
    e->frame = atomic_load_explicit(&R.frameNow, memory_order_relaxed);
    e->kind = kind;
    copyText(e->text, sizeof e->text, text);
    e->a = a;
    e->b = b;
    ++R.eventCount;
    unlockR();
}

void ps2xRecRead12600(uint64_t offset, uint64_t bytes)
{
    if (!R.on)
        return;
    atomic_fetch_add_explicit(&R.readsNow, 1u, memory_order_relaxed);
    atomic_fetch_add_explicit(&R.readBytesNow, bytes, memory_order_relaxed);
    if (bytes >= REC_BIG_READ)
        ps2xRecEvent12600(PS2X_REC_READ, "disc read", offset, bytes);
}

void ps2xRecRequest12600(const char *why)
{
    if (!R.on)
        return;
    lockR();
    copyText(R.want, sizeof R.want, why && *why ? why : "asked");
    for (char *c = R.want; *c; ++c)
        if (!((*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9') || *c == '-'))
            *c = '_';
    unlockR();
}

void ps2xRecDrawCheck12600(const char *path)
{
    if (!R.on || !path)
        return;
    lockR();
    snprintf(R.check, sizeof R.check, "%s", path);
    unlockR();
}

/* ---- writing ---- */

static const char *kindName(int k)
{
    return k == PS2X_REC_OPEN ? "file" : k == PS2X_REC_SOUND ? "sound" : k == PS2X_REC_READ ? "read" : "note";
}

static const char *modeName(uint32_t m)
{
    static const char *n[] = {"POINTS", "LINES", "LINE_LOOP", "LINE_STRIP", "TRIANGLES", "TRIANGLE_STRIP", "TRIANGLE_FAN"};
    return m < 7u ? n[m] : "?";
}

static void writeDraw(FILE *f, uint32_t i, const RecDraw *d)
{
    fprintf(f, "  #%-4u target %-3u program %08x %-14s %6u  tex %08x (%ux%u f%u)", i, d->target, d->prog, modeName(d->mode), d->count,
            d->tex0, d->w0, d->h0, d->fmt0);
    if (d->tex1)
        fprintf(f, " + %08x", d->tex1);
    fprintf(f, "  blend %s", d->blend ? "on" : "off");
    if (d->blend)
        fprintf(f, " %x/%x", (unsigned)d->src, (unsigned)d->dst);
    fprintf(f, "  depth %s%s", d->depthTest ? "test" : "-", d->depthWrite ? "+write" : "");
    if (d->depthTest)
        fprintf(f, " %x", (unsigned)d->depthFunc);
    fprintf(f, "  cull %d  mask %x  view %dx%d", d->cull, d->colorMask, d->vpW, d->vpH);
    if (d->changed >= 0)
        fprintf(f, "  changed %d px  after %08x", d->changed, d->after);
    if (d->noDepth >= 0) /* port 12609 */
        fprintf(f, "  without depth test %d px", d->noDepth);
    fputc('\n', f);
}

static void writeFile(const char *why)
{
    if (R.files >= REC_FILES || !R.dir[0])
        return;
    char path[1200];
    snprintf(path, sizeof path, "%srec12600_%02d_%s.txt", R.dir, ++R.files, why);
    FILE *f = fopen(path, "w");
    if (!f)
        return;
    const RecFrame *last = curFrame();
    fprintf(f, "port 12600: the frame recorder, written for: %s (frame %llu, %.1f s, room %s)\n", why, (unsigned long long)R.frameNo,
            last->t / 1000.0, last->room[0] ? last->room : "not known");
    { /* port 12603: where Travis was (a spot a test can go back to: loadspot <this file>) */
        Ps2xSpot12603 sp;
        char line[512];
        if (ps2xSpotGetLast12603(&sp))
            fprintf(f, "%s\n", ps2xSpotFormat12603(&sp, line, sizeof line));
    }
    fprintf(f, "One line per window frame, oldest first: time, how long it took, the room, draws (triangles), clears, copies,\n"
               "new textures / uploads (KB), programs linked (ms), disc reads (KB), then what happened in it.\n\n");
    const uint64_t first = R.frameNo >= REC_FRAMES - 1u ? R.frameNo - (REC_FRAMES - 1u) : 0u;
    lockR();
    const uint64_t evEnd = R.eventCount, evStart = evEnd > REC_EVENTS ? evEnd - REC_EVENTS : 0u;
    uint64_t ev = evStart;
    for (uint64_t n = first; n <= R.frameNo; ++n)
    {
        const RecFrame *fr = &R.frames[n % REC_FRAMES];
        if (fr->index != n)
            continue;
        fprintf(f, "f %-7llu %8.2f s %8.1f ms  %-26s draws %5u (%7u tri)  clr %3u  blit %3u  tex %3u/%4u (%llu KB)  prog %u (%.0f ms)  reads %u (%llu KB)%s\n",
                (unsigned long long)n, fr->t / 1000.0, fr->ms, fr->room[0] ? fr->room : "-", fr->draws, fr->tris, fr->clears, fr->blits, fr->texNew,
                fr->texUploads, (unsigned long long)(fr->texBytes / 1024u), fr->progs, fr->progMs, fr->reads,
                (unsigned long long)(fr->readBytes / 1024u), fr->ms >= R.slowMs ? "  <== SLOW" : "");
        while (ev < evEnd && R.events[ev % REC_EVENTS].frame < n)
            ++ev;
        for (; ev < evEnd && R.events[ev % REC_EVENTS].frame == n; ++ev)
        {
            const RecEvent *e = &R.events[ev % REC_EVENTS];
            if (e->kind == PS2X_REC_READ)
                fprintf(f, "      read  %llu KB at %llu\n", (unsigned long long)(e->b / 1024u), (unsigned long long)e->a);
            else
                fprintf(f, "      %-5s %s\n", kindName(e->kind), e->text);
        }
    }
    unlockR();
    fprintf(f, "\nThe draws of the last %d frames, in order (program and texture keys are the same on every renderer):\n", REC_LISTED);
    for (int k = REC_LISTED - 1; k >= 0; --k)
    {
        if (R.frameNo < (uint64_t)k)
            continue;
        const RecList *l = &R.lists[(R.frameNo - (uint64_t)k) % REC_LISTED];
        if (l->frame != R.frameNo - (uint64_t)k)
            continue;
        fprintf(f, "\nframe %llu: %u draws%s\n", (unsigned long long)l->frame, l->total, l->total > l->count ? " (the first ones listed)" : "");
        for (uint32_t i = 0; i < l->count; ++i)
            writeDraw(f, i, &l->d[i]);
    }
    fclose(f);
    fprintf(stderr, "[rec] port 12600: written %s (%s)\n", path, why);
}

static void writeCheck(void)
{
    const RecList *l = curList();
    FILE *f = fopen(R.checkPath, "w");
    if (!f)
    {
        fprintf(stderr, "[rec] port 12602: the draw check couldn't write %s\n", R.checkPath);
        return;
    }
    fprintf(f, "port 12602: draw check, frame %llu, renderer %s, room %s, %u draws (%u listed)\n", (unsigned long long)l->frame,
            R.real && R.real->name ? R.real->name : "?", curFrame()->room[0] ? curFrame()->room : "not known", l->total, l->count);
    for (uint32_t i = 0; i < l->count; ++i)
        writeDraw(f, i, &l->d[i]);
    if (R.notesLen12609) /* port 12609: the frame's clears and the camera, in order */
        fprintf(f, "port 12609: this frame's clears and camera, in order\n%s", R.notes12609);
    fclose(f);
    fprintf(stderr, "[rec] port 12602: draw check written to %s (%u draws)\n", R.checkPath, l->count);
}

void ps2xRecFrame12600(const char *room)
{
    if (!R.on || R.done)
        return;
    const double now = nowMs();
    RecFrame *fr = curFrame();
    if (R.frameNo > 0u || fr->index == R.frameNo)
    {
        fr->ms = now - R.frameStart;
        fr->reads = (uint32_t)atomic_exchange_explicit(&R.readsNow, 0u, memory_order_relaxed);
        fr->readBytes = atomic_exchange_explicit(&R.readBytesNow, 0u, memory_order_relaxed);
        copyText(fr->room, sizeof fr->room, room);
    }
    /* port 12602: the checked frame has ended */
    if (R.checking)
    {
        writeCheck();
        R.checking = 0;
    }
    /* what to write now */
    char want[64] = {0};
    lockR();
    if (R.want[0])
    {
        memcpy(want, R.want, sizeof want);
        R.want[0] = 0;
    }
    char check[1024] = {0};
    if (R.check[0])
    {
        memcpy(check, R.check, sizeof check);
        R.check[0] = 0;
    }
    unlockR();
    if (want[0])
        writeFile(want);
    else if (!R.keep && fr->ms >= R.slowMs && R.frameNo > 2u && now - R.lastSlowDump >= 10000.0)
    {
        R.lastSlowDump = now;
        writeFile("slow");
    }
    /* the next frame */
    ++R.frameNo;
    atomic_store_explicit(&R.frameNow, R.frameNo, memory_order_relaxed);
    RecFrame *nf = curFrame();
    memset(nf, 0, sizeof *nf);
    nf->index = R.frameNo;
    nf->t = now - R.t0;
    RecList *nl = curList();
    nl->frame = R.frameNo;
    nl->count = nl->total = 0u;
    R.frameStart = now;
    if (check[0])
    {
        snprintf(R.checkPath, sizeof R.checkPath, "%s", check);
        for (int i = 0; i < 8; ++i)
            R.snapValid[i] = 0;
        R.notesLen12609 = 0u; /* port 12609 */
        R.notes12609[0] = 0;
        R.checking = 1;
    }
}

/* port 12609: the draw check frame is being drawn (window thread) */
int ps2xRecChecking12609(void) { return R.on && R.checking && on12609(); }
/* port 12609: a line for the draw check file (window thread, while ps2xRecChecking12609()) */
void ps2xRecCheckNote12609(const char *text)
{
    if (R.on && R.checking && on12609())
        note12609(text);
}

void ps2xRecShutdown12600(void)
{
    if (!R.on || R.done || R.keep)
        return;
    writeFile("end");
    R.done = 1;
}

/* ---- port 12800: the in-game debugger reads the recorder live ---- */

void ps2xRecKeep12800(const char *logsDir)
{
    if (R.on)
        return;
    snprintf(R.dir, sizeof R.dir - 2, "%s", logsDir ? logsDir : "");
    const size_t dl = strlen(R.dir);
    if (dl && R.dir[dl - 1] != '/' && R.dir[dl - 1] != '\\')
        strcat(R.dir, "/");
    R.slowMs = 100.0;
    R.lastSlowDump = -1e12;
    R.t0 = R.frameStart = nowMs();
    R.keep = 1;
    R.on = 1;
    fprintf(stderr, "[rec] port 12800: the frame recorder is on for the debugger (the last %d frames kept in memory, no files)\n", REC_FRAMES);
}

int ps2xRecFrameGet12800(int back, Ps2xRecFrameInfo12800 *out)
{
    if (!R.on || !out || back < 0 || back >= REC_FRAMES || (uint64_t)back > R.frameNo)
        return 0;
    const RecFrame *f = &R.frames[(R.frameNo - (uint64_t)back) % REC_FRAMES];
    memset(out, 0, sizeof *out);
    out->index = f->index;
    out->t = f->t;
    out->ms = f->ms;
    memcpy(out->room, f->room, sizeof out->room);
    out->room[sizeof out->room - 1] = 0;
    out->draws = f->draws;
    out->clears = f->clears;
    out->blits = f->blits;
    out->texNew = f->texNew;
    out->texUploads = f->texUploads;
    out->progs = f->progs;
    out->reads = f->reads;
    out->tris = f->tris;
    out->texBytes = f->texBytes;
    out->readBytes = f->readBytes;
    out->progMs = f->progMs;
    return 1;
}

int ps2xRecDrawsGet12800(int back, Ps2xRecDrawInfo12800 *out, int max, uint32_t *total)
{
    if (total)
        *total = 0;
    if (!R.on || back < 0 || back >= REC_LISTED || (uint64_t)back > R.frameNo)
        return 0;
    const RecList *l = &R.lists[(R.frameNo - (uint64_t)back) % REC_LISTED];
    if (total)
        *total = l->total;
    int n = 0;
    for (uint32_t i = 0; i < l->count && n < max && out; ++i, ++n)
    {
        const RecDraw *d = &l->d[i];
        Ps2xRecDrawInfo12800 *o = &out[n];
        memset(o, 0, sizeof *o);
        o->target = d->target;
        o->prog = d->prog;
        o->mode = d->mode;
        o->count = d->count;
        o->tex0 = d->tex0;
        o->tex1 = d->tex1;
        o->w0 = d->w0;
        o->h0 = d->h0;
        o->blend = d->blend;
        o->depthTest = d->depthTest;
        o->depthWrite = d->depthWrite;
        o->cull = d->cull;
        o->colorMask = d->colorMask;
        o->skipped = d->skipped;
        o->src = d->src;
        o->dst = d->dst;
        o->depthFunc = d->depthFunc;
        o->vpW = d->vpW;
        o->vpH = d->vpH;
    }
    return n;
}

int ps2xRecEventsGet12800(Ps2xRecEventInfo12800 *out, int max)
{
    if (!R.on || !out || max <= 0)
        return 0;
    int n = 0;
    lockR();
    for (uint64_t k = 1; k <= R.eventCount && k <= (uint64_t)REC_EVENTS && n < max; ++k, ++n)
    {
        const RecEvent *e = &R.events[(R.eventCount - k) % REC_EVENTS];
        out[n].frame = e->frame;
        out[n].kind = e->kind;
        memcpy(out[n].text, e->text, sizeof out[n].text);
        out[n].text[sizeof out[n].text - 1] = 0;
        out[n].a = e->a;
        out[n].b = e->b;
    }
    unlockR();
    return n;
}

void ps2xRecSkipDraw12800(uint32_t index, int on)
{
    const uint32_t key = index + 1u;
    int free = -1;
    for (int i = 0; i < 64; ++i)
    {
        if (R.skip[i] == key)
        {
            if (!on)
            {
                R.skip[i] = 0;
                --R.skipCount;
            }
            return;
        }
        if (R.skip[i] == 0 && free < 0)
            free = i;
    }
    if (on && free >= 0)
    {
        R.skip[free] = key;
        ++R.skipCount;
    }
}

void ps2xRecSkipNone12800(void)
{
    memset(R.skip, 0, sizeof R.skip);
    R.skipCount = 0;
}
