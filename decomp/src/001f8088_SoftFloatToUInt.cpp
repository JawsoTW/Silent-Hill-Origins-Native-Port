// 0x1F8088 SoftFloatToUInt(f12): unpacks the float (kept on the stack) with 0x1F7FC8 into {class, sign, exp,
// fraction}: classes 0-2 or a negative sign -> 0; class 4 (infinity) or exp >= 32 -> 0xFFFFFFFF; exp < 0 -> 0;
// exp 31 -> fraction << 1; else fraction >> (30 - exp). (0x30-byte frame: f12 at +0x10, return address +0x20.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8088, SoftFloatToUInt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20), reg64(ctx, 31));
    g.stf(f.at(0x10), ctx->f[12]);
    setReg(ctx, 4, f.at(0x10));
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x1F7FC8u);
    const uint32_t cls = g.ld32(f.at(0));
    if (cls == 2 || cls < 2)
        return ret(ctx, 0);
    if (g.ld32(f.at(4)) != 0)
        return ret(ctx, 0);
    const int32_t e = static_cast<int32_t>(g.ld32(f.at(8)));
    if (cls == 4)
        return ret(ctx, 0xFFFFFFFFu);
    if (e < 0)
        return ret(ctx, 0);
    if (!(e < 0x20))
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t frac = g.ld32(f.at(0xC));
    if (!(e < 0x1F))
        return ret(ctx, frac << ((static_cast<uint32_t>(e) - 0x1Eu) & 31u));
    ret(ctx, frac >> ((0x1Eu - static_cast<uint32_t>(e)) & 31u));
}
