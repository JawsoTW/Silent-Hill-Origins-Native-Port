// 0x30D718 WriteType13 (obj, s): writes the tag 0x13 (version 0) with 0x249E08(s->+0, &tag, 4) when the stream s->+0 is set (0 when that
// fails), then 0x30ADA8(0x2D6120(obj), s) must work; s->+4 += 4 when s is set; 1
#include "decomp_d.h"

PS2X_DECOMP(0x30D718, WriteType13, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t tag = frame.at(0);
    const uint32_t stream = g.ld32(s);
    g.st32(tag, 0x13);
    if (stream != 0)
    {
        jal(rdram, ctx, runtime, 0x249E08u, {stream, tag, 4u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t value = jal(rdram, ctx, runtime, 0x2D6120u, {obj});
    jal(rdram, ctx, runtime, 0x30ADA8u, {value, s});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 4);
    ret(ctx, 1);
}
