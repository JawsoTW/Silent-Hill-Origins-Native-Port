// 0x21C918 SmoothingOk(cinfo): libjpeg jdcoefct smoothing_ok. Only for a progressive image (+0xDC) with coefficient
// bits (+0xA0, 64 ints per component); the coefficient controller (+0x1AC) gets its latch (+0x70, six ints per
// component, made once with alloc_small(cinfo, 1, components * 0x18)). Each component (+0xD8, 0x54 bytes each,
// count +0x24) needs a quant table (+0x4C) whose values 0, 1, 8, 16, 9 and 2 are all set and a known DC bit count
// (bits[0] >= 0), else 0. Bits 1-5 are latched; returns 1 if any of them is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21C918, SmoothingOk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t coef = g.ld32(cinfo + 0x1ACu);
    if (g.ld32(cinfo + 0xDCu) == 0 || g.ld32(cinfo + 0xA0u) == 0)
    {
        ret(ctx, 0u);
        return;
    }
    if (g.ld32(coef + 0x70u) == 0)
    {
        const int64_t bytes = static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x24u))) * 0x18;
        ctx->lo = sext(static_cast<uint32_t>(bytes));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(bytes) >> 32));
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(mem);
        setReg(ctx, 3, mem);
        g.st32(coef + 0x70u, call(rdram, ctx, runtime, fn, {cinfo, 1u, static_cast<uint32_t>(bytes)})); // alloc_small
    }

    uint32_t latch = g.ld32(coef + 0x70u);
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    uint32_t useful = 0;
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u, latch += 0x18u)
    {
        const uint32_t q = g.ld32(comp + 0x4Cu);
        if (q == 0 || g.ld16(q) == 0 || g.ld16(q + 2u) == 0 || g.ld16(q + 0x10u) == 0 || g.ld16(q + 0x20u) == 0 ||
            g.ld16(q + 0x12u) == 0 || g.ld16(q + 4u) == 0)
        {
            ret(ctx, 0u);
            return;
        }
        const uint32_t bits = g.ld32(cinfo + 0xA0u) + static_cast<uint32_t>(ci) * 0x100u;
        if (static_cast<int32_t>(g.ld32(bits)) < 0)
        {
            ret(ctx, 0u);
            return;
        }
        for (uint32_t k = 1; k <= 5; ++k)
        {
            g.st32(latch + 4u * k, g.ld32(bits + 4u * k));
            if (g.ld32(bits + 4u * k) != 0)
                useful = 1;
        }
    }
    ret(ctx, useful);
}
