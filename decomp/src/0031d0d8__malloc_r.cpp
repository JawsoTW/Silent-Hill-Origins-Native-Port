// 0x31D0D8 _malloc_r (reent, bytes) (newlib mallocr.c mALLOc, dlmalloc 2.6): under the malloc lock (0x3155B0 / 0x315610),
// nb = bytes + 4 rounded to 16 (at least 16); small requests (below 0x1F8) take an exact smallbin (av 0x6870C8, one bin
// looked at); larger ones scan their bin for an exact fit; then the last remainder (bin 1) is split or filed into its bin;
// then the binblocks bitmap (av +4) leads to the smallest bin with a big enough chunk (split, the rest becoming the last
// remainder); else the top (av +8) is split, grown first by malloc_extend_top 0x31CE70 when too small; 0 when it cannot
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715

PS2X_DECOMP(0x31D0D8, _malloc_r, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0), bytes = arg(ctx, 1);
    const uint32_t av = 0x6870C8u, lastRemainder = av + 8; // bin 1
    // The registers the code leaves in a1-a3 / t0-t3 reach the callees, so they are kept here and handed over.
    uint64_t left[8] = {};
    uint32_t leftSet = 0;
    auto leave = [&](int r, uint64_t v) { left[r - 5] = v; leftSet |= 1u << (r - 5); };
    auto handOver = [&]() {
        for (int r = 5; r <= 11; ++r)
            if (leftSet >> (r - 5) & 1)
                setReg64(ctx, r, left[r - 5]);
        leftSet = 0;
    };
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, reent, [&](Heap9715 *h) { return ps2xMalloc9715(h, bytes); }));
        return;
    }
    const uint32_t padded = bytes + 0x13;
    const uint32_t nb = padded < 0x1F ? 0x10u : padded & ~15u;
    setReg(ctx, 5, padded);
    jal(rdram, ctx, runtime, 0x3155B0u, {reent});
    auto size = [&](uint32_t p) { return g.ld32(p + 4) & ~3u; };
    auto bin = [&](uint32_t i) { return av + i * 8; };
    auto remainderOf = [&](uint32_t sz) { return static_cast<int64_t>(sz) - static_cast<int64_t>(nb); };
    auto sext32 = [&](uint64_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(v)))); };
    auto binIndex = [&](uint32_t sz) -> uint32_t {
        const uint32_t k = sz >> 9;
        if (k == 0) return sz >> 3;
        if (k < 5) return (sz >> 6) + 0x38;
        if (k < 0x15) return k + 0x5B;
        if (k < 0x55) return (sz >> 12) + 0x6E;
        if (k < 0x155) return (sz >> 15) + 0x77;
        if (k < 0x555) return (sz >> 18) + 0x7C;
        return 0x7E;
    };
    auto done = [&](uint32_t victim) {
        handOver();
        jal(rdram, ctx, runtime, 0x315610u, {reent});
        ret(ctx, victim + 8);
    };
    auto setInuse = [&](uint32_t p, uint32_t sz) { g.st32(p + sz + 4, g.ld32(p + sz + 4) | 1); };
    uint32_t idx;
    if (nb < 0x1F8)
    {
        // a smallbin of exactly this size
        idx = nb >> 3;
        const uint32_t q = av + nb;
        leave(9, q);
        leave(10, idx);
        const uint32_t victim = g.ld32(q + 0xC);
        if (victim != q)
        {
            const uint32_t bk = g.ld32(victim + 0xC), fd = g.ld32(victim + 8), sz = size(victim);
            g.st32(fd + 0xC, bk);
            g.st32(bk + 8, fd);
            leave(8, bk);
            leave(6, fd);
            leave(5, sz);
            setInuse(victim, sz);
            done(victim);
            return;
        }
        idx += 2;
        leave(10, idx);
    }
    else
    {
        idx = binIndex(nb);
        const uint32_t b = bin(idx);
        leave(8, b);
        leave(10, idx);
        uint32_t victim = g.ld32(b + 0xC);
        for (;; victim = g.ld32(victim + 0xC))
        {
            if (victim == b)
            {
                ++idx;
                leave(10, idx);
                break;
            }
            const uint32_t sz = size(victim);
            const int64_t rem = remainderOf(sz);
            leave(5, sz);
            leave(7, static_cast<uint64_t>(rem));
            if (rem >= 0x10)
                break; // too big here: leave it for the remainder code below
            if (rem >= 0)
            {
                const uint32_t bk = g.ld32(victim + 0xC), fd = g.ld32(victim + 8);
                g.st32(fd + 0xC, bk);
                g.st32(bk + 8, fd);
                leave(6, fd);
                leave(8, bk);
                setInuse(victim, sz);
                done(victim);
                return;
            }
        }
    }
    // the last remainder: split it, or file it in its bin
    const uint32_t lr = g.ld32(lastRemainder + 8);
    if (lr != lastRemainder)
    {
        const uint32_t sz = size(lr);
        const int64_t rem = remainderOf(sz);
        leave(5, sz);
        leave(7, static_cast<uint64_t>(rem));
        if (rem >= 0x10)
        {
            g.st32(lr + 4, nb | 1);
            const uint32_t rest = lr + nb;
            g.st32(lastRemainder + 0xC, rest);
            g.st32(lastRemainder + 8, rest);
            const uint32_t foot = rest + static_cast<uint32_t>(rem);
            g.st32(rest + 8, lastRemainder);
            g.st32(rest + 4, static_cast<uint32_t>(rem) | 1);
            g.st32(rest + 0xC, lastRemainder);
            g.st32(foot, static_cast<uint32_t>(rem));
            leave(5, lastRemainder);
            leave(6, foot);
            leave(8, rest);
            done(lr);
            return;
        }
        g.st32(lastRemainder + 0xC, lastRemainder);
        g.st32(lastRemainder + 8, lastRemainder);
        if (rem >= 0)
        {
            setInuse(lr, sz);
            done(lr);
            return;
        }
        uint32_t fwd, bck;
        if (sz < 0x200)
        {
            const uint32_t i = sz >> 3;
            const uint32_t blocks = g.ld32(av + 4) | static_cast<uint32_t>(1ull << ((i >> 2) & 63));
            bck = bin(i);
            g.st32(av + 4, blocks);
            fwd = g.ld32(bck + 8);
            leave(7, i);
            leave(5, av);
        }
        else
        {
            const uint32_t i = binIndex(sz);
            const uint32_t b = bin(i);
            leave(7, i);
            leave(9, av);
            fwd = g.ld32(b + 8);
            if (fwd == b)
            {
                const uint32_t blocks = g.ld32(av + 4) | static_cast<uint32_t>(1ull << ((i >> 2) & 63));
                g.st32(av + 4, blocks);
                leave(5, blocks);
                bck = b;
            }
            else
            {
                // keep the bin sorted, largest first
                if (sz < size(fwd))
                {
                    fwd = g.ld32(fwd + 8);
                    while (fwd != b && sz < size(fwd))
                        fwd = g.ld32(fwd + 8);
                }
                bck = g.ld32(fwd + 0xC);
            }
        }
        g.st32(lr + 0xC, bck);
        g.st32(lr + 8, fwd);
        g.st32(bck + 8, lr);
        g.st32(fwd + 0xC, lr);
        leave(6, fwd);
        leave(8, bck);
    }
    // the binblocks bitmap: blocks of four bins with something in them
    uint64_t blocks = g.ld32(av + 4);
    uint64_t block = 1ull << ((idx >> 2) & 63);
    leave(5, blocks);
    leave(6, block);
    bool useTop = blocks < block;
    if (!useTop)
    {
        if ((block & blocks) == 0)
        {
            block <<= 1;
            idx = (idx & ~3u) + 4;
            while ((block & blocks) == 0)
            {
                block <<= 1;
                idx += 4;
            }
            leave(6, block);
            leave(10, idx);
        }
        for (;;)
        {
            uint32_t start = idx, q = bin(idx), b = q;
            leave(11, start);
            leave(9, q);
            for (;;)
            {
                leave(8, b);
                for (uint32_t victim = g.ld32(b + 0xC); victim != b; victim = g.ld32(victim + 0xC))
                {
                    const uint32_t sz = size(victim);
                    const int64_t rem = remainderOf(sz);
                    leave(5, sz);
                    leave(7, static_cast<uint64_t>(rem));
                    if (rem >= 0x10)
                    {
                        // split: the rest becomes the last remainder
                        const uint32_t fd = g.ld32(victim + 8), bk = g.ld32(victim + 0xC);
                        g.st32(victim + 4, nb | 1);
                        g.st32(fd + 0xC, bk);
                        g.st32(bk + 8, fd);
                        const uint32_t rest = victim + nb, foot = rest + static_cast<uint32_t>(rem);
                        g.st32(lastRemainder + 0xC, rest);
                        g.st32(lastRemainder + 8, rest);
                        g.st32(rest + 4, static_cast<uint32_t>(rem) | 1);
                        g.st32(rest + 8, lastRemainder);
                        g.st32(rest + 0xC, lastRemainder);
                        g.st32(foot, static_cast<uint32_t>(rem));
                        leave(5, sext32(static_cast<uint64_t>(rem)));
                        leave(6, foot);
                        leave(8, rest);
                        done(victim);
                        return;
                    }
                    if (rem >= 0)
                    {
                        setInuse(victim, sz);
                        const uint32_t bk = g.ld32(victim + 0xC), fd = g.ld32(victim + 8);
                        g.st32(fd + 0xC, bk);
                        g.st32(bk + 8, fd);
                        leave(8, bk);
                        leave(6, fd);
                        done(victim);
                        return;
                    }
                }
                // the next bin (two at a time below bin 0x3F)
                if (idx < 0x3F)
                {
                    b += 16;
                    idx += 2;
                }
                else
                {
                    b += 8;
                    idx += 1;
                }
                leave(8, b);
                leave(10, idx);
                if ((idx & 3) == 0)
                    break;
            }
            // clear the block's bit when all its bins are empty
            for (;;)
            {
                if ((start & 3) == 0)
                {
                    q -= 8;
                    g.st32(av + 4, g.ld32(av + 4) & ~static_cast<uint32_t>(sext32(block)));
                    break;
                }
                q -= 8;
                --start;
                if (g.ld32(q + 8) != q)
                    break;
            }
            leave(9, q);
            leave(11, start);
            block <<= 1;
            leave(6, block);
            const uint64_t now = g.ld32(av + 4);
            if (now < block || block == 0)
            {
                useTop = true;
                break;
            }
            if ((block & now) == 0)
            {
                const uint64_t bits = g.ld32(av + 4);
                do
                {
                    block <<= 1;
                    idx += 4;
                } while ((block & bits) == 0);
                leave(6, block);
                leave(10, idx);
            }
        }
    }
    // the top chunk, grown when too small
    int64_t rem = remainderOf(size(g.ld32(av + 8)));
    leave(7, static_cast<uint64_t>(rem));
    bool fits = !(size(g.ld32(av + 8)) < nb);
    if (fits)
        leave(6, av);
    if (!fits || rem < 0x10)
    {
        handOver();
        jal(rdram, ctx, runtime, 0x31CE70u, {reent, nb});
        rem = remainderOf(size(g.ld32(av + 8)));
        leave(7, static_cast<uint64_t>(rem));
        fits = !(size(g.ld32(av + 8)) < nb);
        if (fits)
            leave(6, av);
        if (!fits || rem < 0x10)
        {
            handOver();
            jal(rdram, ctx, runtime, 0x315610u, {reent});
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t top = g.ld32(av + 8);
    g.st32(top + 4, nb | 1);
    g.st32(av + 8, top + nb);
    g.st32(top + nb + 4, static_cast<uint32_t>(rem) | 1);
    leave(5, nb | 1);
    done(top);
}
