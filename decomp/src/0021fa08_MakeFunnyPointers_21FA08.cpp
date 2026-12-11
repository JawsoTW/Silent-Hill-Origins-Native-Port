// 0x21FA08 MakeFunnyPointers(cinfo): libjpeg jdmainct make_funny_pointers. For each component (+0x24 of them,
// 0x54-byte infos from +0xD8) with rgroup = v_samp_factor (+0xC) * DCT_scaled_size (+0x24) / M (+0x13C): both
// funny-pointer lists (main controller +0x1A8's +0x38 / +0x3C) start as copies of the buffer's rgroup * (M + 2) row
// pointers (+8 + ci * 4); the second list swaps the last two row groups (M - 2 and M); the first list's rgroup
// entries before its start all point at its first row. An M of 0 hits the game's divide-by-zero break. Returns 0,
// or the component count when there are none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21FA08, MakeFunnyPointers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    for (int s = 0; s <= 3; ++s)
        std::memcpy(mem(rdram, frame.at(0x30u - 0x10u * static_cast<uint32_t>(s))), &ctx->r[16 + s], 16);
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };
    const auto multiply = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        setLoHi(static_cast<uint32_t>(p), static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    const int32_t components = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    const uint32_t main = g.ld32(cinfo + 0x1A8u);
    const uint32_t m = g.ld32(cinfo + 0x13Cu);
    if (components <= 0)
    {
        ret(ctx, static_cast<uint32_t>(components));
        return;
    }
    uint32_t info = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < components; ++ci, info += 0x54u)
    {
        const uint32_t scaled = multiply(g.ld32(info + 0xCu), g.ld32(info + 0x24u));
        const int32_t divisor = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        // PS2RECOMP-QUIRK: div by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
        // handleBreak and the game keeps going; on the PS2 the break traps first.
        if (divisor == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7 (divide by zero)
        const int32_t dividend = static_cast<int32_t>(scaled);
        int32_t rgroup;
        if (divisor == 0)
        {
            rgroup = dividend < 0 ? 1 : -1;
            setLoHi(static_cast<uint32_t>(rgroup), static_cast<uint32_t>(dividend));
        }
        else if (divisor == -1 && dividend == INT32_MIN)
        {
            rgroup = INT32_MIN;
            setLoHi(static_cast<uint32_t>(INT32_MIN), 0);
        }
        else
        {
            rgroup = dividend / divisor;
            setLoHi(static_cast<uint32_t>(rgroup), static_cast<uint32_t>(dividend % divisor));
        }
        const uint32_t r = static_cast<uint32_t>(rgroup);
        const uint32_t buf = g.ld32(main + 8u + static_cast<uint32_t>(ci) * 4u);
        const uint32_t xbuf0 = g.ld32(g.ld32(main + 0x38u) + static_cast<uint32_t>(ci) * 4u);
        const uint32_t xbuf1 = g.ld32(g.ld32(main + 0x3Cu) + static_cast<uint32_t>(ci) * 4u);

        const int32_t all = static_cast<int32_t>(multiply(r, m + 2u));
        for (int32_t i = 0; i < all; ++i)
        {
            const uint32_t p = g.ld32(buf + static_cast<uint32_t>(i) * 4u);
            g.st32(xbuf1 + static_cast<uint32_t>(i) * 4u, p);
            g.st32(xbuf0 + static_cast<uint32_t>(i) * 4u, p);
        }
        const int32_t two = static_cast<int32_t>(r * 2u);
        const uint32_t atM = multiply(r, m) * 4u;
        if (two > 0)
        {
            const uint32_t atM2 = multiply(r, m - 2u) * 4u;
            for (int32_t i = 0; i < two; ++i)
            {
                const uint32_t k = static_cast<uint32_t>(i) * 4u;
                g.st32(xbuf1 + atM2 + k, g.ld32(buf + atM + k));
                g.st32(xbuf1 + atM + k, g.ld32(buf + atM2 + k));
            }
        }
        for (int32_t i = 0; i < rgroup; ++i)
            g.st32(xbuf0 - r * 4u + static_cast<uint32_t>(i) * 4u, g.ld32(xbuf0));
    }
    ret(ctx, 0);
}
