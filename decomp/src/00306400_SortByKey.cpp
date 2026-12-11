// 0x306400 SortByKey (base, n, size, keyOffset, lo, hi): nothing without a base, with records smaller than keyOffset + 4, or unless lo < hi; for
// 6 records or more first 0x306230(base, last, size, keyOffset, t0 = 1 << 0x3061F0(..)) (a partial pass); then the record
// with the smallest key word (at keyOffset) among the first five (or n) is swapped (a word at a time) to the front and
// 0x306360(base, n, size, keyOffset) sorts the rest (its result is returned)
#include "decomp_d.h"

PS2X_DECOMP(0x306400, SortByKey, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t base = arg(ctx, 0), size = arg(ctx, 2), keyOffset = arg(ctx, 3);
    const uint64_t n = reg64(ctx, 5), size64 = reg64(ctx, 6), keyOffset64 = reg64(ctx, 7);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 6) < sext(keyOffset + 4))
    {
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, reg64(ctx, 9)); // a0 = hi, as the game leaves it for the calls below
    if (!(reg64(ctx, 8) < reg64(ctx, 9)))
    {
        ret(ctx, n < 6 ? 1u : 0u); // the game's v0 here is the next test (n < 6), done in the branch's delay slot
        return;
    }
    if (!(n < 6))
    {
        const uint32_t last = (static_cast<uint32_t>(n) - 1) * size + base;
        const uint32_t bits = jal(rdram, ctx, runtime, 0x3061F0u);
        setReg(ctx, 8, 1u << (bits & 31));
        jal(rdram, ctx, runtime, 0x306230u, {base, last, size, keyOffset});
    }
    if (n < 2)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t top = static_cast<uint32_t>(n) - 1 < 4 ? static_cast<uint32_t>(n) - 1 : 4;
    uint32_t best = top, bestKey = g.ld32(top * size + base + keyOffset);
    for (int32_t k = static_cast<int32_t>(top) - 1; k != -1; --k)
    {
        const uint32_t key = g.ld32(static_cast<uint32_t>(k) * size + base + keyOffset);
        if (key < bestKey)
        {
            bestKey = key;
            best = static_cast<uint32_t>(k);
        }
    }
    if (best != 0 && !(size < 4))
    {
        uint32_t a = best * size + base, b = base;
        for (uint32_t left = size; !(left < 4); a += 4, b += 4)
        {
            const uint32_t x = g.ld32(b);
            left -= 4;
            const uint32_t y = g.ld32(a);
            g.st32(a, x);
            g.st32(b, y);
        }
    }
    setReg(ctx, 4, base);
    setReg64(ctx, 5, n);
    setReg64(ctx, 6, size64);
    setReg64(ctx, 7, keyOffset64);
    setReg(ctx, 8, best);
    setReg(ctx, 9, 0u - size);
    jal(rdram, ctx, runtime, 0x306360u);
    retVoid(ctx);
}
