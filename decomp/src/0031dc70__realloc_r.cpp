// 0x31DC70 _realloc_r (reent, oldmem, bytes) (newlib mallocr.c rEALLOc): no oldmem is _malloc_r 0x31D0D8; else under the
// malloc lock (0x3155B0 / 0x315610) the chunk grows in place into the top (av 0x6870C8 +8) or a free next chunk, or
// moves down into a free previous chunk (copying with MALLOC_COPY: three to nine words inline, memcpy 0x1D7F70 past
// 0x24 bytes), or a new chunk is taken (_malloc_r; the next chunk itself counts as growing in place), copied and the old
// one freed (_free_r 0x31D808); a remainder of at least 0x10 bytes is split off and freed
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715

PS2X_DECOMP(0x31DC70, _realloc_r, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0), oldmem = arg(ctx, 1), bytes = arg(ctx, 2);
    if (oldmem == 0)
    {
        (static_cast<void>(jal(rdram, ctx, runtime, 0x31D0D8u, {reent, bytes})), retVoid(ctx));
        return;
    }
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, reent,
                                             [&](Heap9715 *h) { return ps2xRealloc9715(h, oldmem, bytes); }));
        return;
    }
    const uint32_t av = 0x6870C8u; // av +8 is the top chunk
    auto size = [&](uint32_t p) { return g.ld32(p + 4) & ~3u; };
    auto unlink = [&](uint32_t p) {
        const uint32_t bk = g.ld32(p + 0xC), fd = g.ld32(p + 8);
        g.st32(fd + 0xC, bk);
        g.st32(bk + 8, fd);
    };
    jal(rdram, ctx, runtime, 0x3155B0u, {reent});
    const uint32_t oldp = oldmem - 8;
    const uint32_t oldsize = size(oldp);
    const uint32_t nb = bytes + 0x13 < 0x1F ? 0x10u : (bytes + 0x13) & ~15u;
    // MALLOC_COPY: up to 0x24 bytes word by word (the registers it leaves matter to the next call), else memcpy
    auto mallocCopy = [&](uint32_t dst, uint32_t src) {
        const uint32_t n = oldsize - 4;
        if (n >= 0x25)
        {
            jal(rdram, ctx, runtime, 0x1D7F70u, {dst, src, n});
            return;
        }
        uint32_t d = dst, s = src;
        if (n >= 0x14)
        {
            for (int k = 0; k < 2; ++k, d += 4, s += 4)
                g.st32(d, g.ld32(s));
            if (n >= 0x1C)
            {
                for (int k = 0; k < 2; ++k, d += 4, s += 4)
                    g.st32(d, g.ld32(s));
                if (n >= 0x24)
                    for (int k = 0; k < 2; ++k, d += 4, s += 4)
                        g.st32(d, g.ld32(s));
            }
        }
        for (int k = 0; k < 3; ++k)
            g.st32(d + k * 4, g.ld32(s + k * 4));
        setReg(ctx, 5, d + 4);
        setReg(ctx, 6, n);
        setReg(ctx, 7, s + 4);
    };
    uint32_t newp = oldp, newsize = oldsize;
    auto split = [&]() {
        const uint32_t remainderSize = newsize - nb;
        if (remainderSize >= 0x10)
        {
            const uint32_t remainder = newp + nb;
            g.st32(newp + 4, (g.ld32(newp + 4) & 1) | nb);
            g.st32(remainder + 4, remainderSize | 1);
            g.st32(remainder + remainderSize + 4, g.ld32(remainder + remainderSize + 4) | 1);
            setReg(ctx, 6, remainder + remainderSize);
            setReg(ctx, 7, remainderSize | 1);
            jal(rdram, ctx, runtime, 0x31D808u, {reent, remainder + 8});
        }
        else
        {
            g.st32(newp + 4, (g.ld32(newp + 4) & 1) | newsize);
            g.st32(newp + newsize + 4, g.ld32(newp + newsize + 4) | 1);
        }
        jal(rdram, ctx, runtime, 0x315610u, {reent});
        ret(ctx, newp + 8);
    };
    if (!(oldsize < nb))
    {
        split();
        return;
    }
    // grow forward: into the top or a free next chunk
    uint32_t next = oldp + oldsize, nextsize = 0;
    const uint32_t top = g.ld32(av + 8);
    if (next == top || (g.ld32(next + (g.ld32(next + 4) & ~1u) + 4) & 1) == 0)
    {
        nextsize = size(next);
        if (next == top)
        {
            if (!(nextsize + oldsize < nb + 0x10))
            {
                const uint32_t newTop = oldp + nb;
                g.st32(av + 8, newTop);
                g.st32(newTop + 4, (nextsize + oldsize - nb) | 1);
                g.st32(oldp + 4, (g.ld32(oldp + 4) & 1) | nb);
                setReg(ctx, 5, av);
                setReg(ctx, 6, next);
                setReg(ctx, 7, nextsize);
                jal(rdram, ctx, runtime, 0x315610u, {reent});
                ret(ctx, oldp + 8);
                return;
            }
        }
        else if (!(nextsize + oldsize < nb))
        {
            const uint32_t fd = g.ld32(next + 8);
            unlink(next);
            newsize = nextsize + oldsize;
            setReg(ctx, 5, fd);
            setReg(ctx, 6, next);
            setReg(ctx, 7, nextsize);
            split();
            return;
        }
    }
    else
        next = 0;
    uint32_t a3 = nextsize; // what a3 holds when the code below gives up and calls _malloc_r
    // grow backward: into a free previous chunk (with the next one too when it fits)
    if ((g.ld32(oldp + 4) & 1) == 0)
    {
        const uint32_t prev = oldp - g.ld32(oldp);
        const uint32_t prevsize = size(prev);
        if (next != 0)
        {
            if (next == top)
            {
                const uint32_t total = nextsize + prevsize + oldsize;
                if (!(total < nb + 0x10))
                {
                    unlink(prev);
                    setReg(ctx, 7, nextsize);
                    mallocCopy(prev + 8, oldmem);
                    const uint32_t newTop = prev + nb;
                    g.st32(av + 8, newTop);
                    g.st32(newTop + 4, (total - nb) | 1);
                    g.st32(prev + 4, (g.ld32(prev + 4) & 1) | nb);
                    setReg(ctx, 5, newTop);
                    jal(rdram, ctx, runtime, 0x315610u, {reent});
                    ret(ctx, prev + 8);
                    return;
                }
            }
            else
            {
                a3 = nextsize + prevsize + oldsize;
                if (!(a3 < nb))
                {
                    unlink(next);
                    unlink(prev);
                    newp = prev;
                    newsize = a3;
                    setReg(ctx, 7, a3);
                    mallocCopy(prev + 8, oldmem);
                    split();
                    return;
                }
            }
        }
        if (prev != 0 && !(prevsize + oldsize < nb))
        {
            unlink(prev);
            newp = prev;
            newsize = prevsize + oldsize;
            setReg(ctx, 7, a3);
            mallocCopy(prev + 8, oldmem);
            split();
            return;
        }
    }
    // a new chunk
    setReg(ctx, 6, next);
    setReg(ctx, 7, a3);
    const uint32_t newmem = jal(rdram, ctx, runtime, 0x31D0D8u, {reent, bytes});
    if (newmem == 0)
    {
        jal(rdram, ctx, runtime, 0x315610u, {reent});
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 6, oldsize - 4);
    if (newmem - 8 == oldp + (g.ld32(oldp + 4) & ~1u)) // it is the next chunk: grow in place after all
    {
        newsize = oldsize + size(newmem - 8);
        split();
        return;
    }
    setReg(ctx, 7, oldmem);
    mallocCopy(newmem, oldmem);
    jal(rdram, ctx, runtime, 0x31D808u, {reent, oldmem});
    jal(rdram, ctx, runtime, 0x315610u, {reent});
    ret(ctx, newmem);
}
