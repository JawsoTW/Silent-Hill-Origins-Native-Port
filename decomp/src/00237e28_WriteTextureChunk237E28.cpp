// 0x237E28 WriteTextureChunk(stream, texture): writes the texture's struct chunk (0x249BD0(stream, 1, 8, 0x37002,
// 0x65)) holding {*0x6B3548, the +0x50 halfword}, its two names (0x24F360(texture+0x10 / +0x30, stream)), then a
// second struct chunk sized 0x237800(raster) for the raster (texture+0) written by 0x237820(stream, raster,
// size). Returns 1 when everything was written, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x237E28, WriteTextureChunk237E28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), texture = arg(ctx, 1);
    const uint32_t raster = g.ld32(texture);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1, 8, 0x37002u, 0x65}) == 0)
        return ret(ctx, 0);
    const uint32_t header = stackFrame.at(0);
    g.st32(header + 4u, g.ld16(texture + 0x50u));
    g.st32(header, g.ld32(0x6B3548u));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 8}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24F360u, {texture + 0x10u, stream}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24F360u, {texture + 0x30u, stream}) == 0)
        return ret(ctx, 0);
    const uint32_t size = call(rdram, ctx, runtime, 0x237800u, {raster});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1, size, 0x37002u, 0x65}) == 0)
        return ret(ctx, 0);
    return ret(ctx, call(rdram, ctx, runtime, 0x237820u, {stream, raster, size}) != 0 ? 1 : 0);
}
