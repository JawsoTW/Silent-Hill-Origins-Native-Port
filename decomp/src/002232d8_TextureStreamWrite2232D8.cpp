// 0x2232D8 TextureStreamWrite(texture, stream): writes the texture chunk (0x249BD0(stream, 6, 0x223278(texture),
// 0x37002, 0x65)), its struct chunk (type 1, 4 bytes) holding the +0x50 halfword with bit 16 set when the raster
// (+0) exists and lacks flag 0x10 at byte +0x23, both names (0x24F360(texture+0x10 / +0x30, stream)) and the
// plugin data (0x24DE98(0x5C0448, stream, texture)). Returns texture, or NULL when a write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2232D8, TextureStreamWrite2232D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t texture = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t size = call(rdram, ctx, runtime, 0x223278u);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 6, size, 0x37002u, 0x65}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1, 4, 0x37002u, 0x65}) == 0)
        return ret(ctx, 0);
    const uint32_t raster = g.ld32(texture);
    uint32_t keep = 0;
    if (raster != 0)
        keep = (g.ld8(raster + 0x23u) & 0x10u) == 0 ? 1 : 0;
    const uint32_t word = stackFrame.at(0);
    g.st32(word, g.ld16(texture + 0x50u) | (keep << 16));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, word, 4}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24F360u, {texture + 0x10u, stream}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24F360u, {texture + 0x30u, stream}) == 0)
        return ret(ctx, 0);
    return ret(ctx, call(rdram, ctx, runtime, 0x24DE98u, {0x5C0448u, stream, texture}) != 0 ? texture : 0);
}
