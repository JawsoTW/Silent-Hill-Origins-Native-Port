// 0x1F7CF8 SoftDoubleToInt(x): unpacks the soft double x (kept on the stack) with 0x1F7328 into {class, sign, exp,
// ?, mantissa (64-bit at +0x10)}: classes 0-2 -> 0; class 4 (infinity) or exp >= 31 -> 0x7FFFFFFF / 0x80000000 by
// sign; exp < 0 -> 0; else mantissa >> (60 - exp), negated when the sign is set. (0x40-byte frame: x at +0x20,
// return address +0x30.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7CF8, SoftDoubleToInt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    g.st64(f.at(0x20), reg64(ctx, 4));
    g.st64(f.at(0x30), reg64(ctx, 31));
    setReg(ctx, 5, f.at(0));
    setReg(ctx, 4, f.at(0x20));
    call(rdram, ctx, runtime, 0x1F7328u);
    const uint32_t cls = g.ld32(f.at(0));
    if (cls == 2 || cls < 2)
        return ret(ctx, 0);
    const int32_t e = static_cast<int32_t>(g.ld32(f.at(8)));
    if (cls != 4)
    {
        if (e < 0)
            return ret(ctx, 0);
        if (e < 0x1F)
        {
            const uint64_t m = g.ld64(f.at(0x10));
            const uint32_t sh = (0x3Cu - static_cast<uint32_t>(e)) & 63u;
            const uint32_t v = static_cast<uint32_t>(m >> sh);
            const uint32_t sign = g.ld32(f.at(4));
            return ret(ctx, sign != 0 ? 0u - v : v);
        }
    }
    const uint32_t sign = g.ld32(f.at(4));
    ret(ctx, sign != 0 ? 0x80000000u : 0x7FFFFFFFu);
}
