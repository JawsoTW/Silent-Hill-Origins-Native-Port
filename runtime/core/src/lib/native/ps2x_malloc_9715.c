/* port 9715: the game's malloc in plain C. See ps2x_malloc_9715.h.

   Read this next to newlib's mallocr.c (dlmalloc 2.6) and the old decomp files (decomp\src\0031d0d8__malloc_r.cpp and
   its neighbours): each function below follows the game's machine code step by step, including its small oddities
   (one small bin looked at, the binblocks bit as a 64-bit shift, the order headers are written in), so the heap ends
   up byte for byte the same. A chunk is: +0 the previous chunk's size (only while that one is free), +4 this size
   with bit 0 = "the previous chunk is in use", then the user's bytes (a free chunk keeps fd at +8 and bk at +0xC, and
   its size again in the next chunk's +0). */
#include "ps2x_malloc_9715.h"
#include "ps2x_allocs_12401.h" /* port 12401 */
#include "ps2x_mem_9700.h" /* ps2xRamOffC9713 (the window), ps2xMemHeapFreed9708 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the game's malloc state (newlib's malloc_state "av" and its neighbours in the game's data) */
#define AV 0x6870C8u            /* +4 binblocks, +8 top, then the bins: bin i's fd at AV + i*8 + 8, bk at + 0xC */
#define LAST_REMAINDER (AV + 8u) /* bin 1 (read and written at +8 / +0xC like any bin) */
#define TRIM_THRESHOLD 0x6874D0u /* 64-bit */
#define TOP_PAD 0x6874D8u        /* 64-bit */
#define SBRK_BASE 0x6874E0u
#define MAX_SBRKED 0x6874E8u /* 64-bit */
#define MAX_TOTAL 0x6874F0u  /* 64-bit */
#define SBRKED 0x6874F8u

/* ---- game memory by guest address ---- */
static uint32_t ld32(const Heap9715 *h, uint32_t a)
{
    uint32_t v;
    memcpy(&v, h->ram + ps2xRamOffC9713(a), 4);
    return v;
}
static void st32(const Heap9715 *h, uint32_t a, uint32_t v) { memcpy(h->ram + ps2xRamOffC9713(a), &v, 4); }
static uint64_t ld64(const Heap9715 *h, uint32_t a)
{
    uint64_t v;
    memcpy(&v, h->ram + ps2xRamOffC9713(a), 8);
    return v;
}
static void st64(const Heap9715 *h, uint32_t a, uint64_t v) { memcpy(h->ram + ps2xRamOffC9713(a), &v, 8); }
/* a 32-bit value as the EE holds it in a 64-bit register */
static uint64_t sext(uint32_t v) { return (uint64_t)(int64_t)(int32_t)v; }

static uint32_t chunkSize(const Heap9715 *h, uint32_t p) { return ld32(h, p + 4u) & ~3u; }
static uint32_t binAt(uint32_t i) { return AV + i * 8u; }
static uint32_t binIndex(uint32_t sz)
{
    const uint32_t k = sz >> 9;
    if (k == 0)
        return sz >> 3;
    if (k < 5)
        return (sz >> 6) + 0x38u;
    if (k < 0x15)
        return k + 0x5Bu;
    if (k < 0x55)
        return (sz >> 12) + 0x6Eu;
    if (k < 0x155)
        return (sz >> 15) + 0x77u;
    if (k < 0x555)
        return (sz >> 18) + 0x7Cu;
    return 0x7Eu;
}
static void unlinkChunk(const Heap9715 *h, uint32_t p)
{
    const uint32_t bk = ld32(h, p + 0xCu), fd = ld32(h, p + 8u);
    st32(h, fd + 0xCu, bk);
    st32(h, bk + 8u, fd);
}
static void setInuse(const Heap9715 *h, uint32_t p, uint32_t sz) { st32(h, p + sz + 4u, ld32(h, p + sz + 4u) | 1u); }
/* the request rounded the game's way: bytes + 4 for the size word, to 16, at least 16 */
static uint32_t requestSize(uint32_t bytes)
{
    const uint32_t padded = bytes + 0x13u;
    return padded < 0x1Fu ? 0x10u : padded & ~15u;
}

int ps2xMalloc9715On(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *off = getenv("PS2X_9715_OFF");
        s_on = (off && off[0] == '1') ? 0 : 1;
        fprintf(stderr, "[mem] port 9715: the game's malloc runs as %s\n",
                s_on ? "plain C (native/ps2x_malloc_9715.c)" : "the old hand-written code (PS2X_9715_OFF=1)");
    }
    return s_on;
}

/* ---- malloc_extend_top (0x31CE70): more room at the top of the heap from sbrk ---- */
void ps2xMallocExtendTop9715(Heap9715 *h, uint32_t nb)
{
    const uint32_t oldTop = ld32(h, AV + 8u);
    const uint32_t oldTopSize = ld32(h, oldTop + 4u) & ~3u;
    const uint32_t oldEnd = oldTop + oldTopSize;
    uint32_t sbrkSize = (uint32_t)((uint64_t)nb + ld64(h, TOP_PAD) + 0x10u);
    uint32_t brk, mem;
    if (ld32(h, SBRK_BASE) != 0xFFFFFFFFu)
        sbrkSize = (sbrkSize + 0xFFFu) & ~0xFFFu;
    brk = h->sbrk(h->user, sbrkSize);
    if (brk == 0xFFFFFFFFu)
        return;
    if (sext(brk) < sext(oldEnd) && oldTop != AV)
        return; /* someone else's break below our top */
    mem = ld32(h, SBRKED) + sbrkSize;
    st32(h, SBRKED, mem);
    if (brk == oldEnd)
        st32(h, ld32(h, AV + 8u) + 4u, (sbrkSize + oldTopSize) | 1u);
    else
    {
        uint32_t top = brk, correction = 0, end, topSize;
        const uint32_t misalign = (top + 8u) & 0xFu;
        if (ld32(h, SBRK_BASE) == 0xFFFFFFFFu)
            st32(h, SBRK_BASE, brk);
        else
            st32(h, SBRKED, mem + (brk - oldEnd));
        if (misalign != 0)
        {
            correction = 0x10u - misalign;
            top += correction;
        }
        correction += 0x1000u - ((top + sbrkSize) & 0xFFFu);
        end = h->sbrk(h->user, correction);
        if (end == 0xFFFFFFFFu)
            return;
        topSize = end - top + correction;
        st32(h, SBRKED, ld32(h, SBRKED) + correction);
        st32(h, AV + 8u, top);
        st32(h, top + 4u, topSize | 1u);
        if (oldTop != AV)
        {
            uint32_t keep;
            if (oldTopSize < 0x10u)
            {
                st32(h, ld32(h, AV + 8u) + 4u, 1u);
                return;
            }
            keep = (oldTopSize - 0xCu) & ~0xFu;
            st32(h, oldTop + 4u, (ld32(h, oldTop + 4u) & 1u) | keep);
            st32(h, oldTop + keep + 8u, 5u); /* two fence words, so the old top is never joined to what follows */
            st32(h, oldTop + keep + 4u, 5u);
            if (keep >= 0x10u)
                ps2xFree9715(h, oldTop + 8u);
        }
    }
    {
        const uint64_t now = sext(ld32(h, SBRKED));
        if (ld64(h, MAX_SBRKED) < now)
            st64(h, MAX_SBRKED, now);
        if (ld64(h, MAX_TOTAL) < now)
            st64(h, MAX_TOTAL, now);
    }
}

/* files a free chunk p of size sz in its bin (small sizes at the front, larger ones in size order, largest first) */
static void fileInBin(Heap9715 *h, uint32_t p, uint32_t sz, int wideBit)
{
    uint32_t fwd, bck;
    if (sz < 0x200u)
    {
        const uint32_t i = sz >> 3;
        /* (malloc writes the bit as a 64-bit shift, free as a 32-bit one: the same for these bins) */
        const uint32_t bit = wideBit ? (uint32_t)(1ull << ((i >> 2) & 63u)) : (1u << (i >> 2));
        st32(h, AV + 4u, ld32(h, AV + 4u) | bit);
        bck = binAt(i);
        fwd = ld32(h, bck + 8u);
    }
    else
    {
        const uint32_t i = binIndex(sz), b = binAt(i);
        fwd = ld32(h, b + 8u);
        if (fwd == b)
        {
            const uint32_t bit = wideBit ? (uint32_t)(1ull << ((i >> 2) & 63u)) : (1u << (i >> 2));
            st32(h, AV + 4u, ld32(h, AV + 4u) | bit);
            bck = b;
        }
        else
        {
            if (sz < chunkSize(h, fwd))
            {
                fwd = ld32(h, fwd + 8u);
                while (fwd != b && sz < chunkSize(h, fwd))
                    fwd = ld32(h, fwd + 8u);
            }
            bck = ld32(h, fwd + 0xCu);
        }
    }
    st32(h, p + 0xCu, bck);
    st32(h, p + 8u, fwd);
    st32(h, bck + 8u, p);
    st32(h, fwd + 0xCu, p);
}

/* ---- _malloc_r (0x31D0D8) ---- */
uint32_t ps2xMalloc9715(Heap9715 *h, uint32_t bytes)
{
    const uint32_t nb = requestSize(bytes);
    uint32_t idx, lr, top;
    uint64_t blocks, block;
    int64_t rem;
    int useTop;
    ps2xAlloc12401GameMalloc(bytes); /* port 12401 (log) */
    if (nb < 0x1F8u)
    {
        /* a small bin of exactly this size (only this one is looked at) */
        const uint32_t q = AV + nb;
        const uint32_t victim = ld32(h, q + 0xCu);
        idx = nb >> 3;
        if (victim != q)
        {
            unlinkChunk(h, victim);
            setInuse(h, victim, chunkSize(h, victim));
            return victim + 8u;
        }
        idx += 2;
    }
    else
    {
        const uint32_t b = binAt(idx = binIndex(nb));
        uint32_t victim;
        for (victim = ld32(h, b + 0xCu);; victim = ld32(h, victim + 0xCu))
        {
            uint32_t sz;
            if (victim == b)
            {
                ++idx;
                break;
            }
            sz = chunkSize(h, victim);
            rem = (int64_t)sz - (int64_t)nb;
            if (rem >= 0x10)
                break; /* too big here: left for the remainder code below */
            if (rem >= 0)
            {
                unlinkChunk(h, victim);
                setInuse(h, victim, sz);
                return victim + 8u;
            }
        }
    }
    /* the last remainder: split it, or file it in its bin */
    lr = ld32(h, LAST_REMAINDER + 8u);
    if (lr != LAST_REMAINDER)
    {
        const uint32_t sz = chunkSize(h, lr);
        rem = (int64_t)sz - (int64_t)nb;
        if (rem >= 0x10)
        {
            const uint32_t rest = lr + nb, foot = rest + (uint32_t)rem;
            st32(h, lr + 4u, nb | 1u);
            st32(h, LAST_REMAINDER + 0xCu, rest);
            st32(h, LAST_REMAINDER + 8u, rest);
            st32(h, rest + 8u, LAST_REMAINDER);
            st32(h, rest + 4u, (uint32_t)rem | 1u);
            st32(h, rest + 0xCu, LAST_REMAINDER);
            st32(h, foot, (uint32_t)rem);
            return lr + 8u;
        }
        st32(h, LAST_REMAINDER + 0xCu, LAST_REMAINDER);
        st32(h, LAST_REMAINDER + 8u, LAST_REMAINDER);
        if (rem >= 0)
        {
            setInuse(h, lr, sz);
            return lr + 8u;
        }
        fileInBin(h, lr, sz, 1);
    }
    /* the binblocks bitmap: blocks of four bins with something in them */
    blocks = ld32(h, AV + 4u);
    block = 1ull << ((idx >> 2) & 63u);
    useTop = blocks < block;
    if (!useTop)
    {
        if ((block & blocks) == 0)
        {
            block <<= 1;
            idx = (idx & ~3u) + 4u;
            while ((block & blocks) == 0)
            {
                block <<= 1;
                idx += 4u;
            }
        }
        for (;;)
        {
            uint32_t start = idx, q = binAt(idx), b = q;
            uint64_t now;
            for (;;)
            {
                uint32_t victim;
                for (victim = ld32(h, b + 0xCu); victim != b; victim = ld32(h, victim + 0xCu))
                {
                    const uint32_t sz = chunkSize(h, victim);
                    rem = (int64_t)sz - (int64_t)nb;
                    if (rem >= 0x10)
                    {
                        /* split: the rest becomes the last remainder */
                        const uint32_t fd = ld32(h, victim + 8u), bk = ld32(h, victim + 0xCu);
                        const uint32_t rest = victim + nb, foot = rest + (uint32_t)rem;
                        st32(h, victim + 4u, nb | 1u);
                        st32(h, fd + 0xCu, bk);
                        st32(h, bk + 8u, fd);
                        st32(h, LAST_REMAINDER + 0xCu, rest);
                        st32(h, LAST_REMAINDER + 8u, rest);
                        st32(h, rest + 4u, (uint32_t)rem | 1u);
                        st32(h, rest + 8u, LAST_REMAINDER);
                        st32(h, rest + 0xCu, LAST_REMAINDER);
                        st32(h, foot, (uint32_t)rem);
                        return victim + 8u;
                    }
                    if (rem >= 0)
                    {
                        setInuse(h, victim, sz);
                        unlinkChunk(h, victim);
                        return victim + 8u;
                    }
                }
                /* the next bin (two at a time below bin 0x3F) */
                if (idx < 0x3Fu)
                {
                    b += 16u;
                    idx += 2u;
                }
                else
                {
                    b += 8u;
                    idx += 1u;
                }
                if ((idx & 3u) == 0)
                    break;
            }
            /* clear the block's bit when all its bins are empty */
            for (;;)
            {
                if ((start & 3u) == 0)
                {
                    q -= 8u;
                    st32(h, AV + 4u, ld32(h, AV + 4u) & ~(uint32_t)sext((uint32_t)block));
                    break;
                }
                q -= 8u;
                --start;
                if (ld32(h, q + 8u) != q)
                    break;
            }
            block <<= 1;
            now = ld32(h, AV + 4u);
            if (now < block || block == 0)
            {
                useTop = 1;
                break;
            }
            if ((block & now) == 0)
            {
                do
                {
                    block <<= 1;
                    idx += 4u;
                } while ((block & now) == 0);
            }
        }
    }
    /* the top chunk, grown when too small */
    (void)useTop;
    top = ld32(h, AV + 8u);
    rem = (int64_t)chunkSize(h, top) - (int64_t)nb;
    if (chunkSize(h, top) < nb || rem < 0x10)
    {
        ps2xMallocExtendTop9715(h, nb);
        top = ld32(h, AV + 8u);
        rem = (int64_t)chunkSize(h, top) - (int64_t)nb;
        if (chunkSize(h, top) < nb || rem < 0x10)
            return 0;
    }
    st32(h, top + 4u, nb | 1u);
    st32(h, AV + 8u, top + nb);
    st32(h, top + nb + 4u, (uint32_t)rem | 1u);
    return top + 8u;
}

/* ---- _free_r (0x31D808) ---- */
void ps2xFree9715(Heap9715 *h, uint32_t mem)
{
    uint32_t p, head, size, next, nextSize, freedLo, freedHi, sizeWord;
    int inLastRemainder = 0;
    if (mem == 0)
        return;
    p = mem - 8u;
    head = ld32(h, p + 4u);
    size = head & ~1u;
    freedLo = p;
    freedHi = p + size; /* port 9708 */
    next = p + size;
    nextSize = ld32(h, next + 4u) & ~3u;
    if (next == ld32(h, AV + 8u))
    {
        /* next to the top: becomes part of it */
        uint32_t top, topEnd;
        size += nextSize;
        if (!(head & 1u))
        {
            const uint32_t prevSize = ld32(h, mem - 8u);
            p -= prevSize;
            size += prevSize;
            unlinkChunk(h, p);
        }
        st32(h, p + 4u, size | 1u);
        st32(h, AV + 8u, p);
        if (!((uint64_t)size < ld64(h, TRIM_THRESHOLD)))
            ps2xMallocTrim9715(h, ld32(h, TOP_PAD));
        top = ld32(h, AV + 8u); /* port 9708: the top after any trim (the rest past it is unused too) */
        topEnd = top + (ld32(h, top + 4u) & ~3u);
        ps2xMemHeapFreed9708(h->ram, top, topEnd > freedHi ? topEnd : freedHi, freedLo, freedHi);
        return;
    }
    st32(h, next + 4u, nextSize);
    if (!(head & 1u))
    {
        const uint32_t prevSize = ld32(h, mem - 8u);
        uint32_t fd;
        p -= prevSize;
        size += prevSize;
        fd = ld32(h, p + 8u);
        if (fd == LAST_REMAINDER)
            inLastRemainder = 1;
        else
            unlinkChunk(h, p);
    }
    sizeWord = size | 1u;
    if (!(ld32(h, next + nextSize + 4u) & 1u))
    {
        const uint32_t fd = ld32(h, next + 8u);
        size += nextSize;
        if (!inLastRemainder && fd == LAST_REMAINDER)
        {
            st32(h, fd + 0xCu, p);
            inLastRemainder = 1;
            st32(h, fd + 8u, p);
            st32(h, p + 8u, fd);
            st32(h, p + 0xCu, fd);
        }
        else
            unlinkChunk(h, next);
        sizeWord = size | 1u;
    }
    st32(h, p + 4u, sizeWord);
    st32(h, p + size, size);
    if (!inLastRemainder)
        fileInBin(h, p, size, 0);
    ps2xMemHeapFreed9708(h->ram, p, p + size, freedLo, freedHi); /* port 9708 */
}

/* ---- _malloc_trim_r (0x31DB00) ---- */
uint32_t ps2xMallocTrim9715(Heap9715 *h, uint32_t pad)
{
    const uint64_t topSize = ld32(h, ld32(h, AV + 8u) + 4u) & 0xFFFFFFFCu;
    const uint64_t extra = ((topSize - (uint64_t)pad + 0xFEFu) / 0x1000u - 1u) * 0x1000u;
    if ((int64_t)extra < 0x1000)
        return 0;
    if (h->sbrk(h->user, 0) == ld32(h, AV + 8u) + (uint32_t)topSize)
    {
        const uint32_t pages = (uint32_t)extra;
        if (h->sbrk(h->user, 0u - pages) != 0xFFFFFFFFu)
        {
            st32(h, ld32(h, AV + 8u) + 4u, (uint32_t)(topSize - extra) | 1u);
            st32(h, SBRKED, ld32(h, SBRKED) - pages);
            return 1;
        }
        else
        {
            /* the break moved anyway: the top follows it */
            const uint32_t brk = h->sbrk(h->user, 0);
            const uint32_t top = ld32(h, AV + 8u);
            const uint32_t sz = brk - top;
            if (!((int32_t)sz < 0x10))
            {
                st32(h, SBRKED, brk - ld32(h, SBRK_BASE));
                st32(h, top + 4u, sz | 1u);
            }
        }
    }
    return 0;
}

/* ---- _realloc_r (0x31DC70) ---- */
uint32_t ps2xRealloc9715(Heap9715 *h, uint32_t oldmem, uint32_t bytes)
{
    uint32_t oldp, oldsize, nb, newp, newsize, next, nextsize = 0, top, a3, newmem;
    if (oldmem == 0)
        return ps2xMalloc9715(h, bytes);
    oldp = oldmem - 8u;
    oldsize = chunkSize(h, oldp);
    nb = requestSize(bytes);
    newp = oldp;
    newsize = oldsize;
    if (!(oldsize < nb))
        goto split;
    /* grow forward: into the top or a free next chunk */
    next = oldp + oldsize;
    top = ld32(h, AV + 8u);
    if (next == top || (ld32(h, next + (ld32(h, next + 4u) & ~1u) + 4u) & 1u) == 0)
    {
        nextsize = chunkSize(h, next);
        if (next == top)
        {
            if (!(nextsize + oldsize < nb + 0x10u))
            {
                const uint32_t newTop = oldp + nb;
                st32(h, AV + 8u, newTop);
                st32(h, newTop + 4u, (nextsize + oldsize - nb) | 1u);
                st32(h, oldp + 4u, (ld32(h, oldp + 4u) & 1u) | nb);
                return oldp + 8u;
            }
        }
        else if (!(nextsize + oldsize < nb))
        {
            unlinkChunk(h, next);
            newsize = nextsize + oldsize;
            goto split;
        }
    }
    else
        next = 0;
    a3 = nextsize;
    /* grow backward: into a free previous chunk (with the next one too when it fits) */
    if ((ld32(h, oldp + 4u) & 1u) == 0)
    {
        const uint32_t prev = oldp - ld32(h, oldp);
        const uint32_t prevsize = chunkSize(h, prev);
        if (next != 0)
        {
            if (next == top)
            {
                const uint32_t total = nextsize + prevsize + oldsize;
                if (!(total < nb + 0x10u))
                {
                    uint32_t newTop;
                    unlinkChunk(h, prev);
                    memmove(h->ram + ps2xRamOffC9713(prev + 8u), h->ram + ps2xRamOffC9713(oldmem), oldsize - 4u);
                    newTop = prev + nb;
                    st32(h, AV + 8u, newTop);
                    st32(h, newTop + 4u, (total - nb) | 1u);
                    st32(h, prev + 4u, (ld32(h, prev + 4u) & 1u) | nb);
                    return prev + 8u;
                }
            }
            else
            {
                a3 = nextsize + prevsize + oldsize;
                if (!(a3 < nb))
                {
                    unlinkChunk(h, next);
                    unlinkChunk(h, prev);
                    newp = prev;
                    newsize = a3;
                    memmove(h->ram + ps2xRamOffC9713(prev + 8u), h->ram + ps2xRamOffC9713(oldmem), oldsize - 4u);
                    goto split;
                }
            }
        }
        if (prev != 0 && !(prevsize + oldsize < nb))
        {
            unlinkChunk(h, prev);
            newp = prev;
            newsize = prevsize + oldsize;
            memmove(h->ram + ps2xRamOffC9713(prev + 8u), h->ram + ps2xRamOffC9713(oldmem), oldsize - 4u);
            goto split;
        }
    }
    /* a new chunk */
    newmem = ps2xMalloc9715(h, bytes);
    if (newmem == 0)
        return 0;
    if (newmem - 8u == oldp + (ld32(h, oldp + 4u) & ~1u)) /* it is the next chunk: grow in place after all */
    {
        newsize = oldsize + chunkSize(h, newmem - 8u);
        goto split;
    }
    memmove(h->ram + ps2xRamOffC9713(newmem), h->ram + ps2xRamOffC9713(oldmem), oldsize - 4u);
    ps2xFree9715(h, oldmem);
    return newmem;
split:
    {
        const uint32_t remainderSize = newsize - nb;
        if (remainderSize >= 0x10u)
        {
            const uint32_t remainder = newp + nb;
            st32(h, newp + 4u, (ld32(h, newp + 4u) & 1u) | nb);
            st32(h, remainder + 4u, remainderSize | 1u);
            setInuse(h, remainder, remainderSize);
            ps2xFree9715(h, remainder + 8u);
        }
        else
        {
            st32(h, newp + 4u, (ld32(h, newp + 4u) & 1u) | newsize);
            setInuse(h, newp, newsize);
        }
        return newp + 8u;
    }
}

/* ---- _calloc_r (0x31E1F0) ---- */
uint32_t ps2xCalloc9715(Heap9715 *h, uint32_t n, uint32_t size)
{
    const uint32_t p = ps2xMalloc9715(h, n * size);
    if (p != 0)
        memset(h->ram + ps2xRamOffC9713(p), 0, (ld32(h, p - 4u) & ~3u) - 4u); /* the chunk's whole usable size */
    return p;
}

/* ---- _memalign_r (0x31E2B0) ---- */
uint32_t ps2xMemalign9715(Heap9715 *h, uint64_t align, uint64_t bytes)
{
    uint64_t alignment, padded, nb, size;
    int64_t remainder;
    uint32_t m, a32, p;
    if (align < 0x11u)
        return ps2xMalloc9715(h, (uint32_t)bytes);
    alignment = align < 16u ? 16u : align;
    padded = sext((uint32_t)bytes + 0x13u);
    nb = padded < 0x1Fu ? 0x10u : (padded & ~0xFull);
    m = ps2xMalloc9715(h, (uint32_t)sext((uint32_t)nb + (uint32_t)alignment + 0x10u));
    if (m == 0)
        return 0;
    a32 = (uint32_t)alignment;
    p = m - 8u;
    if ((uint64_t)(int64_t)(int32_t)m % (alignment & 0xFFFFFFFFull) != 0) /* 0x3299C8 (__umoddi3) on m's register */
    {
        uint32_t brk = ((m + a32 - 1u) & (0u - a32)) - 8u, lead, newSize;
        if (!(15 < (int32_t)(brk - p)))
            brk += a32;
        lead = brk - p;
        newSize = (ld32(h, p + 4u) & ~3u) - lead;
        st32(h, brk + 4u, newSize | 1u);
        setInuse(h, brk, newSize);
        st32(h, p + 4u, (ld32(h, p + 4u) & 1u) | lead);
        ps2xFree9715(h, m);
        p = brk;
    }
    size = sext(ld32(h, p + 4u) & ~3u);
    remainder = size < nb ? -(int64_t)(uint32_t)(nb - size) : (int64_t)(uint32_t)(size - nb);
    if (!(remainder < 16))
    {
        const uint32_t rest = p + (uint32_t)nb;
        st32(h, rest + 4u, (uint32_t)remainder | 1u);
        st32(h, p + 4u, (ld32(h, p + 4u) & 1u) | (uint32_t)nb);
        ps2xFree9715(h, rest + 8u);
    }
    return p + 8u;
}
