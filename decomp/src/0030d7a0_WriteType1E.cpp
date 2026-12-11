// 0x30D7A0 WriteType1E (obj, s): when the stream s->+0 is set, writes the tag 0x1E, then 3 and obj->+0x44 (0x249E08(stream, &word, 4) each, in a
// 0x40-byte stack frame; 0 when one fails while the stream is still set); s->+4 += 8 and += 4 when s is set; 1
#include "decomp_d.h"

PS2X_DECOMP(0x30D7A0, WriteType1E, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), s = arg(ctx, 1);
    auto write = [&](uint32_t stream, uint32_t at) {
        jal(rdram, ctx, runtime, 0x249E08u, {stream, at, 4u});
        return reg64(ctx, 2) != 0;
    };
    g.st32(frame.at(0), 0x1E);
    uint32_t stream = g.ld32(s);
    if (stream != 0 && !write(stream, frame.at(0)))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(4), g.ld32(obj + 0x44));
    g.st32(frame.at(8), 3);
    stream = g.ld32(s);
    if (stream != 0)
    {
        if (!write(stream, frame.at(8)))
        {
            ret(ctx, 0);
            return;
        }
        stream = g.ld32(s);
        if (stream != 0 && !write(stream, frame.at(4)) && g.ld32(s) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (s != 0)
    {
        g.st32(s + 4, g.ld32(s + 4) + 8);
        g.st32(s + 4, g.ld32(s + 4) + 4);
    }
    ret(ctx, 1);
}
