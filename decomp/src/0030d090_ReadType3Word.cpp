// 0x30D090 ReadType3Word (obj, s): tag type 3 version 0 (as ReadTypeCThen2D6B18), then reads 4 bytes into obj (0x249EF8(s->+0, obj, 4));
// s->+4 += 8 and 1 when that worked, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x30D090, ReadType3Word, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    const uint32_t word = frame.at(0);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), word, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(word) & 0xFFFFu) != 0x3u || (g.ld32(word) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(s), obj, 4u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (s != 0)
        g.st32(s + 4, g.ld32(s + 4) + 8);
    ret(ctx, 1);
}
