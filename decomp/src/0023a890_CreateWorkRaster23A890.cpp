// 0x23A890 CreateWorkRaster23A890(): the second work raster, made like 0x23A738's but from the description at
// 0x703CA8 (parent, width, height, flags | 2 from +0 / +4 / +8 / +0x14; RwRasterCreate 0x2286C0, not checked) with
// gp-0x7BCC set to 1 around the create. Type byte (+0x20) 0x85, width and height (+0xC / +0x10) rounded up to
// powers of two (0x230310 gives the top bit), and the GS words of its extension (offset at 0x6B416C): +8 gets the
// base / width fields from the 64-bit word at 0x7350D0 (bits 9-14 and 15-19) and log2 width / height in bits 26-29
// / 30-31, +0xC log2 height >> 2, +0x17 = 1, +0x16 = 0. Gives the raster.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23A890, CreateWorkRaster23A890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    const uint32_t desc = 0x703CA8u, gp = reg(ctx, 28);
    g.st8(gp - 0x7BCCu, 1);
    const uint32_t raster = call(rdram, ctx, runtime, 0x2286C0u,
                                 {g.ld32(desc), g.ld32(desc + 4u), g.ld32(desc + 8u), g.ld32(desc + 0x14u) | 2u});
    g.st8(gp - 0x7BCCu, 0);
    g.st8(raster + 0x20u, 0x85u);
    setReg(ctx, 2, 0x85u);
    for (const uint32_t field : {0xCu, 0x10u}) // a size that is not a power of two goes up to the next one
    {
        const uint32_t top = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + field)});
        const uint32_t size = g.ld32(raster + field), below = size & ((1u << (top & 31u)) - 1u);
        if (below != 0)
            g.st32(raster + field, (size - below) << 1);
    }
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    g.st32(ext + 8u, 0);
    const uint32_t base = static_cast<uint32_t>((static_cast<int64_t>(g.ld64(0x7350D0u)) >> 9) & 0x3F) << 14;
    g.st32(ext + 8u, base);
    const uint32_t width = static_cast<uint32_t>((static_cast<int64_t>(g.ld64(0x7350D0u)) >> 15) & 0x1F) << 20;
    g.st32(ext + 8u, base | width);
    const uint32_t logWidth = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0xCu)});
    const uint32_t word8 = g.ld32(ext + 8u);
    g.st32(ext + 0xCu, 0);
    g.st32(ext + 8u, word8 | ((logWidth & 0xFu) << 26));
    const uint32_t logHeight = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0x10u)});
    g.st32(ext + 8u, g.ld32(ext + 8u) | (logHeight << 30));
    const uint32_t logHeight2 = call(rdram, ctx, runtime, 0x230310u, {g.ld32(raster + 0x10u)});
    const uint32_t wordC = g.ld32(ext + 0xCu);
    g.st8(ext + 0x17u, 1);
    g.st8(ext + 0x16u, 0);
    g.st32(ext + 0xCu, wordC | ((logHeight2 & 0xFu) >> 2));
    return ret(ctx, raster);
}
