/* sho port 8700: ARENAS - memory handed out by moving a pointer forward, all of it freed in one step.
 *
 * Plain C (C99), also compiles as C++. Nothing in the game uses it yet: this is the building block for the
 * frame / room / lasting arenas of the arena plan (doc "Arena memory plan for the C rewrite", 12-11).
 *
 *   ShoArena a;
 *   sho_arena_init(&a, "frame", SHO_ARENA_KIND_RUNTIME, 4u << 20);   one 4 MB block, taken once
 *   Thing *t = SHO_ARENA_NEW(&a, Thing);                              a few instructions, no malloc
 *   char *buf = (char *)sho_arena_alloc(&a, 1000);
 *   ...
 *   sho_arena_reset(&a);                                              everything above is gone at once
 *   sho_arena_free(&a);                                               the block itself goes back (at exit)
 *
 * Marks: ShoArenaMark m = sho_arena_mark(&a); ... sho_arena_reset_to(&a, m); frees only what came after m.
 *
 * Rules:
 * - Every allocation is 16-byte aligned (as the game's own small-block pool, 0x202D80).
 * - A full arena never fails: the request is malloc'd as an overflow piece, freed at the next reset, and
 *   "[mem] port 8700: arena X full" is logged once a run (port 8702: not after every reset) so its size can be raised.
 * - OFF SWITCH: PS2X_8700_OFF=1 (read once by sho_arena_setup) makes every allocation its own malloc,
 *   still freed at reset, so a bug can be checked against plain malloc.
 * - PS2X_8700_FILL=1 (or SHO_ARENA_DEBUG at build time) fills freed memory with 0xDD, so anything still
 *   pointing into a reset arena shows up at once instead of drawing old data.
 * - Bytes in use are reported to the 5900 RAM counter by kind at each reset, or when sho_arena_report is called
 *   (see ps2x_arena_8700.cpp). The fast path doesn't report, to stay a compare and an add.
 * - Not thread safe: one arena per thread, or lock around it.
 *
 * One .c/.cpp file defines SHO_ARENA_IMPLEMENTATION before including this (ps2x_arena_8700.cpp does).
 */
#ifndef SHO_ARENA_H
#define SHO_ARENA_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Same numbers as the 5900 counter's kinds (Ps2xMemKind in ps2x_mem_5900.h). */
enum
{
    SHO_ARENA_KIND_TEXTURES = 0,
    SHO_ARENA_KIND_GEOMETRY = 1,
    SHO_ARENA_KIND_AUDIO = 2,
    SHO_ARENA_KIND_DISC_IOP = 3,
    SHO_ARENA_KIND_CACHES = 4,
    SHO_ARENA_KIND_PS2 = 5,
    SHO_ARENA_KIND_RUNTIME = 6
};

#define SHO_ARENA_ALIGN 16u

typedef struct ShoArenaPiece ShoArenaPiece; /* an overflow / off-switch malloc, chained */

typedef struct ShoArena
{
    unsigned char *base;   /* the one block */
    size_t size;           /* its size in bytes */
    size_t used;           /* bytes handed out from it */
    size_t peak;           /* most bytes ever in use, block + overflow */
    size_t overflowBytes;  /* bytes in overflow pieces now */
    ShoArenaPiece *pieces; /* overflow pieces, newest first */
    const char *name;      /* for the log */
    int kind;              /* SHO_ARENA_KIND_* */
    int ownsBase;          /* 1: base came from malloc and sho_arena_free gives it back */
    int warnedFull;        /* "full" logged already */
    size_t counted;        /* bytes last reported to the counter */
} ShoArena;

typedef struct ShoArenaMark
{
    size_t used;
    ShoArenaPiece *pieces;
} ShoArenaMark;

/* Reads PS2X_8700_OFF / PS2X_8700_FILL once and logs the port line. Called by the init functions. */
void sho_arena_setup(void);
int sho_arena_off(void);

/* Takes one block of `bytes` with malloc. Returns 0 when that failed (the arena then works as overflow only). */
int sho_arena_init(ShoArena *a, const char *name, int kind, size_t bytes);
/* Uses memory the caller owns (for example the 3DS's linear GPU memory); not freed by sho_arena_free. */
void sho_arena_init_in(ShoArena *a, const char *name, int kind, void *memory, size_t bytes);
void sho_arena_free(ShoArena *a);

/* The slow path: off switch, or the block is full. */
void *sho_arena_alloc_slow(ShoArena *a, size_t bytes);
void sho_arena_reset_to(ShoArena *a, ShoArenaMark m);
void sho_arena_report(ShoArena *a); /* sends the bytes in use to the 5900 counter */

/* Hook for the RAM counter: delta bytes for a kind (set by ps2x_arena_8700.cpp; may stay 0). */
extern void (*sho_arena_count_hook)(int kind, long long delta);
/* Hook for the log (stderr when 0). */
extern void (*sho_arena_log_hook)(const char *line);
extern int sho_arena_off_flag; /* -1 not read yet, 0 on, 1 off */

static inline size_t sho_arena_round(size_t n)
{
    return (n + (SHO_ARENA_ALIGN - 1u)) & ~(size_t)(SHO_ARENA_ALIGN - 1u);
}

/* The fast path: a compare and an add. */
static inline void *sho_arena_alloc(ShoArena *a, size_t bytes)
{
    size_t n = sho_arena_round(bytes ? bytes : 1u);
    if (sho_arena_off_flag == 0 && a->base && n <= a->size - a->used)
    {
        void *p = a->base + a->used;
        a->used += n;
        if (a->used + a->overflowBytes > a->peak)
            a->peak = a->used + a->overflowBytes;
        return p;
    }
    return sho_arena_alloc_slow(a, bytes);
}

static inline void *sho_arena_alloc_zero(ShoArena *a, size_t bytes)
{
    void *p = sho_arena_alloc(a, bytes);
    if (p)
        memset(p, 0, bytes);
    return p;
}

static inline ShoArenaMark sho_arena_mark(const ShoArena *a)
{
    ShoArenaMark m;
    m.used = a->used;
    m.pieces = a->pieces;
    return m;
}

static inline void sho_arena_reset(ShoArena *a)
{
    ShoArenaMark m;
    m.used = 0;
    m.pieces = 0;
    sho_arena_reset_to(a, m);
}

static inline size_t sho_arena_in_use(const ShoArena *a) { return a->used + a->overflowBytes; }

#define SHO_ARENA_NEW(a, T) ((T *)sho_arena_alloc_zero((a), sizeof(T)))
#define SHO_ARENA_ARRAY(a, T, count) ((T *)sho_arena_alloc_zero((a), sizeof(T) * (size_t)(count)))

#ifdef __cplusplus
}
#endif

/* ------------------------------------------------------------------------------------------------------- */
#ifdef SHO_ARENA_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

struct ShoArenaPiece
{
    ShoArenaPiece *next;
    size_t bytes; /* rounded size handed out */
    size_t pad;   /* keeps the data after the header 16-byte aligned on 32-bit too */
    size_t pad2;
};

void (*sho_arena_count_hook)(int kind, long long delta) = 0;
void (*sho_arena_log_hook)(const char *line) = 0;
int sho_arena_off_flag = -1;
static int sho_arena_fill_flag = 0;

static void sho_arena_log(const char *line)
{
    if (sho_arena_log_hook)
        sho_arena_log_hook(line);
    else
        fprintf(stderr, "%s\n", line);
}

void sho_arena_setup(void)
{
    if (sho_arena_off_flag >= 0)
        return;
    const char *off = getenv("PS2X_8700_OFF");
    const char *fill = getenv("PS2X_8700_FILL");
    sho_arena_off_flag = (off && off[0] == '1') ? 1 : 0;
#ifdef SHO_ARENA_DEBUG
    sho_arena_fill_flag = 1;
#endif
    if (fill && fill[0] == '1')
        sho_arena_fill_flag = 1;
    char line[200];
    snprintf(line, sizeof line, "[mem] port 8700: arenas %s%s", sho_arena_off_flag ? "OFF (PS2X_8700_OFF=1: each piece its own malloc)" : "on (PS2X_8700_OFF=1: plain malloc)",
             sho_arena_fill_flag ? ", freed memory filled with 0xDD" : "");
    sho_arena_log(line);
}

int sho_arena_off(void)
{
    sho_arena_setup();
    return sho_arena_off_flag;
}

static void sho_arena_clear(ShoArena *a, const char *name, int kind)
{
    memset(a, 0, sizeof *a);
    a->name = name ? name : "arena";
    a->kind = kind;
}

int sho_arena_init(ShoArena *a, const char *name, int kind, size_t bytes)
{
    sho_arena_setup();
    sho_arena_clear(a, name, kind);
    bytes = sho_arena_round(bytes);
    if (sho_arena_off_flag || bytes == 0)
        return 1;
    a->base = (unsigned char *)malloc(bytes);
    if (!a->base)
        return 0;
    a->size = bytes;
    a->ownsBase = 1;
    return 1;
}

void sho_arena_init_in(ShoArena *a, const char *name, int kind, void *memory, size_t bytes)
{
    sho_arena_setup();
    sho_arena_clear(a, name, kind);
    /* the first 16-byte boundary inside the memory given */
    uintptr_t p = (uintptr_t)memory;
    uintptr_t q = (p + (SHO_ARENA_ALIGN - 1u)) & ~(uintptr_t)(SHO_ARENA_ALIGN - 1u);
    if (memory && bytes > (size_t)(q - p))
    {
        a->base = (unsigned char *)q;
        a->size = (bytes - (size_t)(q - p)) & ~(size_t)(SHO_ARENA_ALIGN - 1u);
    }
}

void sho_arena_report(ShoArena *a)
{
    size_t now = sho_arena_in_use(a);
    if (sho_arena_count_hook && now != a->counted)
        sho_arena_count_hook(a->kind, (long long)now - (long long)a->counted);
    a->counted = now;
}

void *sho_arena_alloc_slow(ShoArena *a, size_t bytes)
{
    sho_arena_setup();
    size_t n = sho_arena_round(bytes ? bytes : 1u);
    if (!sho_arena_off_flag && a->base && n <= a->size - a->used) /* first call before setup ran */
        return sho_arena_alloc(a, bytes);
    if (!sho_arena_off_flag && !a->warnedFull)
    {
        a->warnedFull = 1;
        char line[200];
        snprintf(line, sizeof line, "[mem] port 8700: arena %s full (%zu KB): %zu bytes and later ones malloc'd until its reset (logged once)", a->name,
                 a->size >> 10, n);
        sho_arena_log(line);
    }
    ShoArenaPiece *piece = (ShoArenaPiece *)malloc(sizeof(ShoArenaPiece) + n);
    if (!piece)
        return 0;
    piece->next = a->pieces;
    piece->bytes = n;
    a->pieces = piece;
    a->overflowBytes += n;
    if (a->used + a->overflowBytes > a->peak)
        a->peak = a->used + a->overflowBytes;
    return (void *)(piece + 1);
}

void sho_arena_reset_to(ShoArena *a, ShoArenaMark m)
{
    sho_arena_report(a); /* the counter sees the high point before it drops */
    /* overflow pieces made after the mark */
    while (a->pieces && a->pieces != m.pieces)
    {
        ShoArenaPiece *p = a->pieces;
        a->pieces = p->next;
        a->overflowBytes -= p->bytes;
        if (sho_arena_fill_flag)
            memset(p + 1, 0xDD, p->bytes);
        free(p);
    }
    if (m.used < a->used)
    {
        if (sho_arena_fill_flag)
            memset(a->base + m.used, 0xDD, a->used - m.used);
        a->used = m.used;
    }
    sho_arena_report(a);
}

void sho_arena_free(ShoArena *a)
{
    sho_arena_reset(a);
    if (a->ownsBase)
        free(a->base);
    a->base = 0;
    a->size = 0;
    a->ownsBase = 0;
}

#ifdef __cplusplus
}
#endif
#endif /* SHO_ARENA_IMPLEMENTATION */

#endif /* SHO_ARENA_H */
