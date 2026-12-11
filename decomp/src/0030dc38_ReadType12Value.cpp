// 0x30DC38 ReadType12Value (obj, s): tag type 0x12 version 0, then v = 0x30ABD8(&value, s) must work; 0x30F7E8(obj, value), s->+4 += 4, 1
#include "decomp_d.h"

PS2X_DECOMP(0x30DC38, ReadType12Value, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0x12u || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30ABD8u, {frame.at(4), s});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x30F7E8u, {obj, g.ld32(frame.at(4))});
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
