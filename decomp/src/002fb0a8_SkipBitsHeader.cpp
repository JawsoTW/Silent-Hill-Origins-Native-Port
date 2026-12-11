// 0x2FB0A8 SkipBitsHeader(bs): bit reader bs = {64-bit bit buffer +0 (next bit at the top), 64-bit bits used +8,
// read pointer +0x14, bit count +0x18, wrap-to pointer +0x1C, end +0x20}. Drops 56 bits (buffer << 56, count - 56)
// and refills, then 40, then 24 more while the top bit is 1; each refill loads bytes while the count is below 57
// (wrapping the pointer at the end). The bits-used counter goes up by what was dropped. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2FB0A8, SkipBitsHeader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bs = arg(ctx, 0);
    auto refill = [&]()
    {
        const uint32_t end = g.ld32(bs + 0x20);
        int32_t count;
        do
        {
            const uint32_t p = g.ld32(bs + 0x14);
            count = static_cast<int32_t>(g.ld32(bs + 0x18));
            const uint64_t byte = g.ld8(p);
            const uint64_t bits = g.ld64(bs) | (byte << ((0x38u - static_cast<uint32_t>(count)) & 63));
            g.st64(bs, bits);
            g.st32(bs + 0x14, p + 1);
            if (!(p + 1 < end))
                g.st32(bs + 0x14, g.ld32(bs + 0x1C));
            count += 8;
            g.st32(bs + 0x18, static_cast<uint32_t>(count));
        } while (count < 0x39);
    };
    auto step = [&](unsigned shift, uint32_t keep)
    {
        g.st64(bs, g.ld64(bs) << shift);
        const int32_t count = static_cast<int32_t>(g.ld32(bs + 0x18) - keep);
        g.st32(bs + 0x18, static_cast<uint32_t>(count));
        const uint64_t used = g.ld64(bs + 8);
        if (count < 0x39)
            refill();
        g.st64(bs + 8, used + keep);
    };
    // (the original reads the count before writing the shifted buffer; same values, the order of the two stores kept)
    step(56, 0x38);
    step(40, 0x28);
    while ((g.ld64(bs) >> 63) == 1)
        step(24, 0x18);
    ret(ctx, 1);
}
