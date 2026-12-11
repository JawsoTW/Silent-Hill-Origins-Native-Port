// 0x244FC8 RasterBuildUploadPackets244FC8(raster): for each mip level (0 .. the ext byte +0x16 / 4) of a raster
// {+4 pixels, +8 palette, +0xC width, +0x10 height, +0x14 depth, +0x18 stride} whose rows are packed (stride ==
// width * depth / 8) and whose level data is 16-byte aligned, builds that level's upload packet (0x244ED8(width,
// height, pixels, depth, ext byte +0x34)) into ext +0x3C + 4 * level unless one is there; with the ext byte +0x34
// clear the slot is cleared instead. The levels follow each other, each rounded up to 16 bytes. Then, for a raster
// with a palette (ext +0x2C) of depth 1..8, the palette packet goes into ext +0x38 the same way, its size (8x2 or 16x16)
// from the tables at 0x6AB5B0 / 0x6AB5D0 and 32 bits per entry for palette format (ext +0xC bits 19..22) 0, else 16.
// Returns the ext byte +0x34 (0 when there is no palette packet to build).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x244FC8, RasterBuildUploadPackets244FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t raster = arg(ctx, 0);
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    const uint32_t depthAt = frame.at(0), packedAt = frame.at(4);
    g.st32(depthAt, g.ld32(raster + 0x14u));
    const int32_t rowBytes = static_cast<int32_t>(g.ld32(raster + 0xCu) * g.ld32(depthAt)) >> 3;
    g.st32(packedAt, g.ld32(raster + 0x18u) == static_cast<uint32_t>(rowBytes) ? 1u : 0u);

    uint32_t pixels = g.ld32(raster + 4u);
    for (int32_t level = 0;; ++level)
    {
        const int32_t width = static_cast<int32_t>(g.ld32(raster + 0xCu)) >> level;
        const int32_t height = static_cast<int32_t>(g.ld32(raster + 0x10u)) >> level;
        const int32_t stride = static_cast<int32_t>(g.ld32(raster + 0x18u)) >> level;
        const uint32_t slot = ext + 0x3Cu + 4u * static_cast<uint32_t>(level);
        if ((pixels & 0xFu) == 0 && g.ld32(packedAt) != 0)
        {
            if (g.ld32(slot) == 0 && g.ld8(ext + 0x34u) != 0)
            {
                // t1 (the slot offset) is kept on the stack around the call, as in the game
                setReg(ctx, 9, 4u * static_cast<uint32_t>(level));
                std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[9], 16);
                setReg(ctx, 8, g.ld8(ext + 0x34u));
                g.st32(slot, call(rdram, ctx, runtime, 0x244ED8u, {static_cast<uint32_t>(width), static_cast<uint32_t>(height), pixels, g.ld32(depthAt)}));
            }
            if (g.ld8(ext + 0x34u) == 0)
                g.st32(slot, 0);
        }
        pixels += static_cast<uint32_t>(stride * height);
        if (pixels & 0xFu)
            pixels = (pixels + 0xFu) & ~0xFu;
        if (static_cast<int32_t>(g.ld8(ext + 0x16u) >> 2) < level + 1)
            break;
    }

    if (g.ld32(ext + 0x2Cu) == 0)
        return ret(ctx, 0);
    const int32_t depth = static_cast<int32_t>(g.ld32(raster + 0x14u));
    if (depth >= 9)
        return ret(ctx, 0);
    const uint32_t index = static_cast<uint32_t>(depth - 1) * 4u;
    const uint32_t paletteWidth = g.ld32(0x6AB5B0u + index), paletteHeight = g.ld32(0x6AB5D0u + index); // 8x2 / 16x16
    const uint32_t format = (g.ld32(ext + 0xCu) >> 19) & 0xFu;
    const uint32_t bits = format == 0 ? 0x20u : 0x10u;
    if (g.ld32(ext + 0x38u) == 0 && g.ld8(ext + 0x34u) != 0)
    {
        setReg(ctx, 8, g.ld8(ext + 0x34u));
        setReg(ctx, 9, paletteHeight);
        g.st32(ext + 0x38u, call(rdram, ctx, runtime, 0x244ED8u, {paletteWidth, paletteHeight, g.ld32(raster + 8u), bits}));
    }
    const uint32_t keep = g.ld8(ext + 0x34u);
    if (keep == 0)
        g.st32(ext + 0x38u, 0);
    return ret(ctx, keep);
}
