// 0x276238 StreamWriteRwObject1B(object, stream): writes the object as chunk 0x1B (version 0x37002, size from
// 0x276310) with a struct of four words: 0x100, the first word of its class (object +0 points to it), +4, +8 (raw,
// 0x249E08) and +0xC (0x249D70), then lets the class write the rest (class +0x24, called with object and stream);
// returns 1, or 0 when a write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276238, StreamWriteRwObject1B, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the 0x100 word is at its +0
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    g.st32(header, 0x100);
    const uint32_t size = call(rdram, ctx, runtime, 0x276310u);
    call(rdram, ctx, runtime, 0x249BD0u, {stream, 0x1Bu, size, 0x37002u, 0x65u});
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, header, 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(object), 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249E08u, {stream, object + 4u, 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249E08u, {stream, object + 8u, 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249D70u, {stream, object + 0xCu, 4}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, g.ld32(g.ld32(object) + 0x24u), {object, stream});
    return ret(ctx, 1);
}
