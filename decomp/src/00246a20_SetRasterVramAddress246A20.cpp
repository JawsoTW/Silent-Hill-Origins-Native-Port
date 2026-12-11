// 0x246A20 SetRasterVramAddress(raster): ext = raster + plugin offset *0x6B416C. Skipped (returning the value
// tested) when raster is the current one (0x5C11A4), has flag 0x80 at +0x20, has no +4 data or ext+0x58 is
// already set. Otherwise asks the uploader callback (0x5C11A0)(raster, 1); when that gave ext+0x58 a block and
// the uploader is open (0x5C1180), puts the block's base ((+4 >> 6) & 0x3FFF) into the low 14 bits of ext+8 and
// (base + ext+0x10) & 0x3FFF into bits 5..18 of ext+0xC. Returns the last value computed, as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x246A20, SetRasterVramAddress246A20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = arg(ctx, 0);
    const uint32_t uploader = 0x5C1180u;
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    const uint32_t current = g.ld32(uploader + 0x24u);
    if (raster == current)
        return ret(ctx, current);
    if (const uint32_t bit = g.ld8(raster + 0x20u) & 0x80u)
        return ret(ctx, bit);
    if (g.ld32(raster + 4u) == 0)
        return ret(ctx, 0);
    if (const uint32_t block = g.ld32(ext + 0x58u))
        return ret(ctx, block);
    call(rdram, ctx, runtime, g.ld32(uploader + 0x20u), {raster, 1});
    const uint32_t block = g.ld32(ext + 0x58u);
    const uint32_t open = g.ld32(uploader);
    if (block == 0 || open == 0)
        return ret(ctx, open);
    const uint32_t base = g.ld32(block + 4u) >> 6;
    const uint32_t second = ((base + g.ld32(ext + 0x10u)) & 0x3FFFu) << 5;
    g.st32(ext + 8u, (g.ld32(ext + 8u) & 0xFFFFC000u) | (base & 0x3FFFu));
    g.st32(ext + 0xCu, (g.ld32(ext + 0xCu) & 0xFFF8001Fu) | second);
    return ret(ctx, second);
}
