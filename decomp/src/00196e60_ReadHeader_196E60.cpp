// 0x196E60 ReadHeader_196E60(stream, x): reads three header words into the stack (func_24D518 (0x24D518)(stream,
// dst, 4) each), the word 0x338BC0 = x, makes the 8-byte record {tag, data} (func_2023C0 (0x2023C0)(8, 2)) with tag
// = the third word; data = func_1A0DD8 (0x1A0DD8)(stream) when the tag is 'ANIM' (0x4D494E41), else 0; returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196E60, ReadHeader_196E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), x = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    for (uint32_t i = 0; i < 3; ++i)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, frame.at(4 * i));
        setReg(ctx, 6, 4);
        call(rdram, ctx, runtime, 0x24D518u);
    }
    call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
    const uint64_t recordWhole = reg64(ctx, 2);
    const uint32_t record = static_cast<uint32_t>(recordWhole);
    const uint32_t tag = g.ld32(frame.at(8));
    g.st32(0x338BC0u, static_cast<uint32_t>(x));
    g.st32(record, tag);
    g.st32(record + 4, 0);
    setReg(ctx, 4, tag);
    if (tag == 0x4D494E41u)
    {
        setReg64(ctx, 4, stream);
        call(rdram, ctx, runtime, 0x1A0DD8u);
        g.st32(record + 4, reg(ctx, 2));
    }
    setReg64(ctx, 2, recordWhole);
    retVoid(ctx);
}
