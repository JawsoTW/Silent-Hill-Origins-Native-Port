// 0x30DD70 ReadType1EThen2D6B18 (obj, stream): reads a tag word (0x249EF8(stream->+0, &w, 4)) that must be type 0x1E version 0; then a type 3 version 0
// tag and its word (into sp+4; stream->+4 += 8 when stream is set); then 0x2D6B18(obj) and stream->+4 += 4; 0 when any read
// or check fails, else 1
#include "decomp_d.h"

PS2X_DECOMP(0x30DD70, ReadType1EThen2D6B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t tag = frame.at(0), word = frame.at(4), tag2 = frame.at(8);
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(stream), tag, 4u});
    if (reg64(ctx, 2) == 0 || (g.ld32(tag) & 0xFFFF) != 0x1E || (g.ld32(tag) >> 16) != 0)
    {
        ret(ctx, 0);
        return;
    }
    bool ok = false;
    jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(stream), tag2, 4u});
    if (reg64(ctx, 2) != 0 && (g.ld32(tag2) & 0xFFFF) == 3 && (g.ld32(tag2) >> 16) == 0)
    {
        jal(rdram, ctx, runtime, 0x249EF8u, {g.ld32(stream), word, 4u});
        if (reg64(ctx, 2) != 0)
        {
            if (stream != 0)
                g.st32(stream + 4, g.ld32(stream + 4) + 8);
            ok = true;
        }
    }
    if (!ok)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2D6B18u, {obj});
    if (stream != 0)
        g.st32(stream + 4, g.ld32(stream + 4) + 4);
    ret(ctx, 1);
}
