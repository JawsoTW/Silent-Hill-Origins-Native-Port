// 0x1F7D90 SoftDoubleToUInt(x): unpacks the soft double x (kept on the stack) with 0x1F7328: classes 0-2 or a
// negative sign -> 0; class 4 (infinity) or exp >= 32 -> 0xFFFFFFFF (as a 64-bit -1); exp < 0 -> 0; else the low
// 32 bits of mantissa >> (60 - exp), sign-extended. (0x40-byte frame: x at +0x20, return address +0x30.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7D90, SoftDoubleToUInt, ps2x_decomp::Calls)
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
    if (g.ld32(f.at(4)) != 0)
        return ret(ctx, 0);
    const int32_t e = static_cast<int32_t>(g.ld32(f.at(8)));
    if (cls == 4)
        return ret(ctx, 0xFFFFFFFFu);
    if (e < 0)
        return ret(ctx, 0);
    if (!(e < 0x20))
        return ret(ctx, 0xFFFFFFFFu);
    const uint64_t m = g.ld64(f.at(0x10));
    uint64_t v;
    if (e < 0x3D)
        v = m >> ((0x3Cu - static_cast<uint32_t>(e)) & 63u);
    else
        v = m << ((static_cast<uint32_t>(e) - 0x3Cu) & 63u);
    ret(ctx, static_cast<uint32_t>(v));
}
