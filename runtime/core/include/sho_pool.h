/* sho port 8700: POOLS - fixed-size slots handed out and given back one at a time, through a free list.
 *
 * Plain C (C99), also compiles as C++. The same idea as the game's own free lists (RwFreeList 0x24C338,
 * AllocTracked/FreeTracked 0x1FF6A0/0x1FF700) and slot tables (AllocSlot2C 0x165478), done natively.
 *
 *   ShoPool p;
 *   sho_pool_init(&p, "sound slots", SHO_ARENA_KIND_AUDIO, sizeof(Voice), 64);  slots made 64 at a time
 *   Voice *v = (Voice *)sho_pool_take(&p);   zeroed slot, no malloc unless all are in use
 *   sho_pool_give(&p, v);                    back on the free list
 *   sho_pool_free(&p);                       every chunk freed (at exit, or when its owner goes)
 *
 * Slots are 16-byte aligned. Chunks are never freed before sho_pool_free, so a slot's address stays valid
 * while the pool lives. OFF SWITCH: PS2X_8700_OFF=1 makes take/give plain calloc/free. Not thread safe.
 * The 5900 counter sees the bytes of all chunks (or of live slots when off).
 */
#ifndef SHO_POOL_H
#define SHO_POOL_H

#include "sho_arena.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ShoPoolChunk ShoPoolChunk;

typedef struct ShoPool
{
    void *freeList;        /* next free slot; each free slot holds the pointer to the one after it */
    ShoPoolChunk *chunks;  /* newest first */
    size_t slotSize;       /* rounded to 16 */
    size_t perChunk;       /* slots made at a time */
    size_t live;           /* slots handed out now */
    size_t peakLive;
    size_t chunkBytes;     /* bytes of all chunks */
    const char *name;
    int kind;
} ShoPool;

void sho_pool_init(ShoPool *p, const char *name, int kind, size_t slotSize, size_t perChunk);
void *sho_pool_take_slow(ShoPool *p);
void sho_pool_give_slow(ShoPool *p, void *slot);
void sho_pool_free(ShoPool *p);

static inline void *sho_pool_take(ShoPool *p)
{
    void *s = p->freeList;
    if (s && sho_arena_off_flag == 0)
    {
        p->freeList = *(void **)s;
        memset(s, 0, p->slotSize);
        if (++p->live > p->peakLive)
            p->peakLive = p->live;
        return s;
    }
    return sho_pool_take_slow(p);
}

static inline void sho_pool_give(ShoPool *p, void *slot)
{
    if (!slot)
        return;
    if (sho_arena_off_flag == 0)
    {
        *(void **)slot = p->freeList;
        p->freeList = slot;
        p->live--;
        return;
    }
    sho_pool_give_slow(p, slot);
}

#ifdef __cplusplus
}
#endif

/* ------------------------------------------------------------------------------------------------------- */
#ifdef SHO_POOL_IMPLEMENTATION
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

struct ShoPoolChunk
{
    ShoPoolChunk *next;
    size_t bytes;
    size_t pad;
    size_t pad2; /* header is 16 bytes on 32-bit, 32 on 64-bit: slots after it stay 16-aligned */
};

void sho_pool_init(ShoPool *p, const char *name, int kind, size_t slotSize, size_t perChunk)
{
    sho_arena_setup();
    memset(p, 0, sizeof *p);
    p->name = name ? name : "pool";
    p->kind = kind;
    if (slotSize < sizeof(void *))
        slotSize = sizeof(void *);
    p->slotSize = sho_arena_round(slotSize);
    p->perChunk = perChunk ? perChunk : 32u;
}

static void sho_pool_count(ShoPool *p, long long delta)
{
    if (sho_arena_count_hook && delta)
        sho_arena_count_hook(p->kind, delta);
}

void *sho_pool_take_slow(ShoPool *p)
{
    sho_arena_setup();
    if (sho_arena_off_flag)
    {
        void *s = calloc(1, p->slotSize);
        if (s)
        {
            if (++p->live > p->peakLive)
                p->peakLive = p->live;
            sho_pool_count(p, (long long)p->slotSize);
        }
        return s;
    }
    if (!p->freeList)
    {
        size_t bytes = sizeof(ShoPoolChunk) + p->slotSize * p->perChunk;
        ShoPoolChunk *c = (ShoPoolChunk *)malloc(bytes);
        if (!c)
            return 0;
        c->next = p->chunks;
        c->bytes = bytes;
        p->chunks = c;
        p->chunkBytes += bytes;
        sho_pool_count(p, (long long)bytes);
        /* link the new slots, first slot first */
        unsigned char *first = (unsigned char *)(c + 1);
        for (size_t i = p->perChunk; i-- > 0;)
        {
            void *s = first + i * p->slotSize;
            *(void **)s = p->freeList;
            p->freeList = s;
        }
    }
    return sho_pool_take(p);
}

void sho_pool_give_slow(ShoPool *p, void *slot)
{
    free(slot);
    p->live--;
    sho_pool_count(p, -(long long)p->slotSize);
}

void sho_pool_free(ShoPool *p)
{
    while (p->chunks)
    {
        ShoPoolChunk *c = p->chunks;
        p->chunks = c->next;
        p->chunkBytes -= c->bytes;
        sho_pool_count(p, -(long long)c->bytes);
        free(c);
    }
    p->freeList = 0;
    p->live = 0;
}

#ifdef __cplusplus
}
#endif
#endif /* SHO_POOL_IMPLEMENTATION */

#endif /* SHO_POOL_H */
