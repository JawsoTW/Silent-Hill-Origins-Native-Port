// 0x1AACE8 UpdatePath_1AACE8(walker, out): clears out's step (+0x20, 3 words). While a path request is pending
// (+0x1200) it waits for the search at +0xD0 (0x1A92C8), takes its result (0x1A92D0) into +0x160 and either
// starts walking it (+0x24 = 1, 0x1AC060(+0x170)) or marks it failed (+0x1204 = 1), then hands the search back
// (0x1AA160(0x1A9F10(), +0xD0)). While walking it steps the path (0x1AB918(+0x170, out)); at the end it stops,
// clears the point list at +0x30 (count +0xB0, 16 bytes each) and frees the result (0x1AA690(0x1AA4A0(), +0x160)).
// Otherwise the callback at +0x28 (out, &zero) and 0x1AB5D0 / 0x1AB688 give the step for out. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AACE8, UpdatePath_1AACE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t walker = arg(ctx, 0), out = arg(ctx, 1);
    Frame f(ctx, 0x70);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        const uint32_t offs[4] = {0x60u, 0x50u, 0x40u, 0x30u}; // s0 .. s3
        for (uint32_t k = 0; k < 4; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    const uint32_t step = f.at(0); // a zero vector on the stack
    g.st32(step, 0);
    g.st32(step + 4u, 0);
    g.st32(step + 8u, 0);
    auto copy12 = [&](uint32_t to, uint32_t from)
    {
        g.st32(to, g.ld32(from));
        g.st32(to + 4u, g.ld32(from + 4u));
        g.st32(to + 8u, g.ld32(from + 8u));
    };
    copy12(out + 0x20u, step);
    const uint32_t search = walker + 0xD0u, path = walker + 0x170u, points = walker + 0x30u;
    if (g.ld32(walker + 0x1200u) != 0)
    {
        if (call(rdram, ctx, runtime, 0x1A92C8u, {search}) == 0)
        {
            ret(ctx, 1);
            return;
        }
        const uint32_t result = call(rdram, ctx, runtime, 0x1A92D0u, {search});
        g.st32(walker + 0x160u, result);
        if (result != 0)
        {
            g.st32(walker + 0x1204u, 0);
            g.st32(walker + 0x1200u, 0);
            g.st32(walker + 0x24u, 1);
            call(rdram, ctx, runtime, 0x1AC060u, {path, result});
        }
        else
        {
            g.st32(walker + 0x24u, 0);
            g.st32(walker + 0x1204u, 1);
            g.st32(walker + 0x1200u, 0);
            setReg(ctx, 5, 0);
        }
        const uint32_t pool = call(rdram, ctx, runtime, 0x1A9F10u, {});
        call(rdram, ctx, runtime, 0x1AA160u, {pool, search});
        ret(ctx, 1);
        return;
    }
    if (g.ld32(walker + 0x24u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    if (call(rdram, ctx, runtime, 0x1AB918u, {path, out}) != 0)
    {
        g.st32(path + 4u, 0);
        g.st32(path + 0x1078u, 0);
        g.st32(walker + 0x24u, 0);
        uint32_t k = 0;
        while (k < g.ld32(points + 0x80u)) // re-read each time: the clearing can reach the count itself
        {
            copy12(points + k * 0x10u, step);
            ++k;
            setReg(ctx, 6, 0);
            setReg(ctx, 7, 0);
        }
        g.st32(points + 0x80u, 0);
        setReg(ctx, 4, k);
        const uint32_t pool = call(rdram, ctx, runtime, 0x1AA4A0u, {k, points});
        call(rdram, ctx, runtime, 0x1AA690u, {pool, g.ld32(walker + 0x160u)});
        g.st32(walker + 0x160u, 0);
        ret(ctx, 1);
        return;
    }
    const uint32_t callback = g.ld32(walker + 0x28u);
    setReg(ctx, 5, f.at(0x10u));
    if (callback == 0)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(f.at(0x10u), 0);
    call(rdram, ctx, runtime, callback, {out, f.at(0x10u)});
    call(rdram, ctx, runtime, 0x1AB5D0u, {points, out + 0x20u});
    call(rdram, ctx, runtime, 0x1AB688u, {step, points});
    copy12(out + 0x20u, step);
    setReg(ctx, 4, g.ld32(step + 8u));
    ret(ctx, 1);
}
