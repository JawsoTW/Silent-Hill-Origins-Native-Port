// 0x29B630 StreambufSetbufVirtual(buffer, area, length) (C++ library): another streambuf::setbuf(): 0 when the
// buffer's sync (vtable +0x50: slot +0x5C, called on the buffer moved by the slot's this-offset at +0x58) gives -1;
// else uses the given area (clearing the unbuffered flag 2), or with no area or length goes unbuffered on its
// one-byte short buffer (+0x4B..+0x4C), through 0x29B760(buffer, start, end, 0); empties the put area, frees a
// backup area (0x29C7B8) when reading one (flag 0x100), empties the get area and returns the buffer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B630, StreambufSetbufVirtual, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t buffer = arg(ctx, 0), area = arg(ctx, 1), length = arg(ctx, 2);
    const uint32_t vtable = g.ld32(buffer + 0x50u);
    const int32_t thisOffset = static_cast<int16_t>(g.ld16(vtable + 0x58u));
    setReg(ctx, 4, buffer + static_cast<uint32_t>(thisOffset));
    if (static_cast<int32_t>(call(rdram, ctx, runtime, g.ld32(vtable + 0x5Cu))) == -1)
        return ret(ctx, 0);
    const uint32_t flags = g.ld32(buffer);
    if (area == 0 || length == 0)
    {
        g.st32(buffer, flags | 2u);
        call(rdram, ctx, runtime, 0x29B760u, {buffer, buffer + 0x4Bu, buffer + 0x4Cu, 0});
    }
    else
    {
        g.st32(buffer, flags & ~2u);
        call(rdram, ctx, runtime, 0x29B760u, {buffer, area, area + length, 0});
    }
    g.st32(buffer + 0x14u, 0);
    g.st32(buffer + 0x10u, 0);
    g.st32(buffer + 0x18u, 0);
    if (g.ld32(buffer) & 0x100u)
        call(rdram, ctx, runtime, 0x29C7B8u, {buffer});
    g.st32(buffer + 0xCu, 0);
    g.st32(buffer + 4u, 0);
    g.st32(buffer + 8u, 0);
    return ret(ctx, buffer);
}
