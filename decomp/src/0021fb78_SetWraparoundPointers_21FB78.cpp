// 0x21FB78 SetWraparoundPointers(cinfo): libjpeg's jdmainct set_wraparound_pointers. For each component (+0x24
// of them, 0x54-byte infos from +0xD8) with rgroup = v_samp_factor (+0xC) * DCT_scaled_size (+0x24) / M (+0x13C),
// both funny-pointer lists (main controller +0x1A8's +0x38 / +0x3C) get rgroup entries copied from rgroup*(M+1)
// on into the rgroup before the start, and the first rgroup copied into rgroup*(M+2) on. An M of 0 hits the
// game's divide-by-zero break (PS2Recomp: handleBreak, then its division by 0). Returns 0 (the count with none).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21FB78, SetWraparoundPointers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };
    const auto multiply = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        setLoHi(static_cast<uint32_t>(p), static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    const int32_t components = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    const uint32_t main = g.ld32(cinfo + 0x1A8u);
    const uint32_t m = g.ld32(cinfo + 0x13Cu);
    if (components <= 0) // PS2Recomp's blez looks at the low 32 bits (the same here)
        return ret(ctx, static_cast<uint32_t>(components));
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
        const uint32_t xbuf0 = g.ld32(g.ld32(main + 0x38u) + static_cast<uint32_t>(ci) * 4u);
        const uint32_t xbuf1 = g.ld32(g.ld32(main + 0x3Cu) + static_cast<uint32_t>(ci) * 4u);
        if (rgroup <= 0) // PS2Recomp's blez looks at the low 32 bits (the same here)
            continue;
        const uint32_t r = static_cast<uint32_t>(rgroup);
        const uint32_t far = multiply(r, m + 1u) * 4u;
        const uint32_t past = multiply(r, m + 2u) * 4u;
        for (uint32_t i = 0; i < r; ++i)
        {
            g.st32(xbuf0 - r * 4u + i * 4u, g.ld32(xbuf0 + far + i * 4u));
            g.st32(xbuf1 - r * 4u + i * 4u, g.ld32(xbuf1 + far + i * 4u));
            g.st32(xbuf0 + past + i * 4u, g.ld32(xbuf0 + i * 4u));
            g.st32(xbuf1 + past + i * 4u, g.ld32(xbuf1 + i * 4u));
        }
    }
    ret(ctx, 0);
}
