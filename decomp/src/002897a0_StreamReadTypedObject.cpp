// 0x2897A0 StreamReadTypedObject(object, stream): reads the 0x2C-byte header written by StreamWriteTypedObject
// (0x24D518; anything short gives 0), finds chunk 0xD with 0x249C28 (0 when missing), reads the body into +0x10
// (0x306720, result not checked), then takes the type (+0), +4 and the 0x20 bytes for +0x90 from the header and sets
// the flags (+8) to 6; returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2897A0, StreamReadTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the header is read to its +0
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x2Cu}) != 0x2Cu)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0xDu, 0, 0}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x306720u, {stream, object + 0x10u});
    g.st32(object, g.ld32(header + 4u));
    g.st32(object + 4u, g.ld32(header + 8u));
    for (uint32_t i = 0; i < 0x20u; ++i)
        g.st8(object + 0x90u + i, g.ld8(header + 0x0Cu + i));
    g.st32(object + 8u, 6);
    return ret(ctx, object);
}
