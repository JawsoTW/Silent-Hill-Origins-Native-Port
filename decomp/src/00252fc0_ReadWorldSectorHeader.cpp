// 0x252FC0 ReadWorldSectorHeader(stream, length, object): reads two words from the stream (0x249EF8 read(stream,
// buffer, 4)) into the object's plugin data (offset at 0x73561C) +0 and +0x14, then clears +0x14, makes the object
// current (0x735618, with the flag at 0x735628 = 1) and calls 0x252918 UpdateWorldSector735618. Returns stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252FC0, ReadWorldSectorHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(stream), object = arg(ctx, 2);
    const uint32_t data = object + g.ld32(0x73561Cu);
    call(rdram, ctx, runtime, 0x249EF8u, {s, data, 4});
    call(rdram, ctx, runtime, 0x249EF8u, {s, data + 0x14, 4});
    g.st32(data + 0x14, 0);
    g.st32(0x735618u, object);
    g.st32(0x735628u, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x252918u);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
