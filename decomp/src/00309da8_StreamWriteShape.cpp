// 0x309DA8 StreamWriteShape (shape, stream): writes a shape to a buffered stream (stream +0 the sink, +4 the running size): the
// word 0xB, then by the shape's kind (the halfword at shape +0x5C, through the jump table at 0x6B0EC0; 11 and up as 4)
// a chunk type and the value 3 written in the order value, type (each through 0x249E08(sink, &word, 4) while there is a
// sink; the size grows by 8), then the kind's writer (shape, stream); each success adds 4 to the size; returns 1, or 0
// when a write fails
#include "decomp_d.h"

PS2X_DECOMP(0x309DA8, StreamWriteShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shape = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t words = frame.at(0);
    g.st32(words, 0xB);
    if (const uint32_t sink = g.ld32(stream); sink != 0 && jal(rdram, ctx, runtime, 0x249E08u, {sink, words, 4}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    struct Kind
    {
        uint32_t type, slot, writer;
    };
    static const Kind kinds[11] = {
        {0xC, 0x8, 0x30D398u},  {0xD, 0xC, 0x30D3F8u},  {0xE, 0x10, 0x30D458u}, {0xF, 0x14, 0x30D4B8u},
        {0x1F, 0x30, 0x30D888u}, {0x10, 0x18, 0x30D598u}, {0x11, 0x1C, 0x30A720u}, {0x12, 0x20, 0x30D690u},
        {0x13, 0x24, 0x30D718u}, {0x1E, 0x28, 0x30D7A0u}, {0x1D, 0x2C, 0x30B1F0u}};
    const uint32_t index = g.ld16(g.ld32(shape + 0x5C));
    const Kind &kind = kinds[index < 11 ? index : 4];
    g.st32(words + 4, kind.type);
    g.st32(words + kind.slot, 3);
    // the two words: 0 when a write fails while the sink is still there
    bool ok = true;
    if (g.ld32(stream) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(stream), words + kind.slot, 4}) == 0)
            ok = false;
        else if (g.ld32(stream) != 0 && jal(rdram, ctx, runtime, 0x249E08u, {g.ld32(stream), words + 4, 4}) == 0 &&
                 g.ld32(stream) != 0)
            ok = false;
    }
    if (ok && stream != 0)
        g.st32(stream + 4, g.ld32(stream + 4) + 8);
    if (!ok || jal(rdram, ctx, runtime, kind.writer, {shape, stream}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (stream != 0)
        g.st32(stream + 4, g.ld32(stream + 4) + 4);
    ret(ctx, 1);
}
