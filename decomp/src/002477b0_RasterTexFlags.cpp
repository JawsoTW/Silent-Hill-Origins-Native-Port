// 0x2477B0 RasterTexFlags(raster, out, kind): builds a 64-bit GS word from the raster's plugin data (the raster plus
// the offset at 0x6B416C): byte +0x16 in bits 0-7, bits 12-13 of halfword +0x14 at bits 19-20 and its low 12 bits at
// bits 32-43, then ORs in a value chosen by kind: 2 -> 0x60, 3 -> 0x80, 4 -> 0x120, 6 -> 0x160, below 2 -> 0, any
// other -> 0xC0. Stores it at out (sd) and returns raster.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2477B0, RasterTexFlags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t raster = arg(ctx, 0), out = arg(ctx, 1);
    const int32_t kind = static_cast<int32_t>(arg(ctx, 2));
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    const uint32_t h = g.ld16(ext + 0x14);
    uint64_t word = g.ld8(ext + 0x16) | (static_cast<uint64_t>(h & 0xFFF) << 32) | (static_cast<uint64_t>((h >> 12) & 3) << 19);
    if (kind == 2)
        word |= 0x60;
    else if (kind < 2)
        word |= 0;
    else if (kind == 4)
        word |= 0x120;
    else if (kind == 3)
        word |= 0x80;
    else if (kind == 6)
        word |= 0x160;
    else
        word |= 0xC0;
    g.st64(out, word);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
