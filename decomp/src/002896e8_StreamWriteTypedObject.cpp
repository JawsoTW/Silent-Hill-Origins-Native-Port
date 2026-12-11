// 0x2896E8 StreamWriteTypedObject(object, stream): writes the object's 0x2C-byte header with 0x24D6A8 (version 1, its
// type +0, its +4 and the 0x20 bytes at +0x90), then its body (+0x10) with 0x306570; returns the object, or 0 when
// either write fails. The game leaves the object's +4 in argument register 3 for the header write.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2896E8, StreamWriteTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the header is at its +0
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    const uint32_t type = g.ld32(object), extra = g.ld32(object + 4u);
    g.st32(header, 1);
    g.st32(header + 4u, type);
    g.st32(header + 8u, extra);
    for (uint32_t i = 0; i < 0x20u; ++i)
        g.st8(header + 0x0Cu + i, g.ld8(object + 0x90u + i));
    setReg(ctx, 7, extra);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 0x2Cu}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x306570u, {object + 0x10u, stream}) == 0)
        return ret(ctx, 0);
    return ret(ctx, object);
}
