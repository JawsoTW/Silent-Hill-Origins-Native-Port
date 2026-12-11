// 0x30DCD0 ReadType13Object (obj, s): tag type 0x13 version 0, then 0x30AFB8(&value, s) must work; 0x2D6080(obj, value), 0x2D68E8(value)
// (drops the reference), s->+4 += 4, 1
#include "decomp_d.h"

PS2X_DECOMP(0x30DCD0, ReadType13Object, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0x13u || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30AFB8u, {frame.at(4), s});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2D6080u, {obj, g.ld32(frame.at(4))});
    jal(rdram, ctx, runtime, 0x2D68E8u, {g.ld32(frame.at(4))});
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
