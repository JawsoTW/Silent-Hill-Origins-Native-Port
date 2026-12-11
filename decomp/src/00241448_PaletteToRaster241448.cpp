// 0x241448 PaletteToRaster241448(raster, palette) (fills a palettised raster's CLUT, at raster +8, from 8-bit RGBA
// entries): by the raster format (+0x23 & 0x6F): PAL4 1555 (0x40 / 0x41) or 8888 (0x45) take 16 entries in order;
// PAL8 1555 (0x20 / 0x21) or 8888 (0x25) take 256 with the GS CSM1 order (entry i comes from palette index
// (i & 0xE7) | swap[(i >> 3) & 3], the swap table 0, 0x10, 8, 0x18 at 0x6AB3A0, so bits 3 and 4 trade places).
// 1555 keeps the top 5 bits of each colour and alpha bit 7; 8888 keeps the colours, alpha * 0x808081 >> 24 (about
// half). The CLUT is then written back from the cache (0x321B90). Other formats do nothing.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x241448, PaletteToRaster241448, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t raster64 = reg64(ctx, 4);
    const uint32_t raster = static_cast<uint32_t>(raster64), palette = reg(ctx, 5);
    auto to16 = [&](uint32_t e)
    {
        const uint32_t r = g.ld8(e), gr = g.ld8(e + 1u), b = g.ld8(e + 2u), a = g.ld8(e + 3u);
        return static_cast<uint16_t>((r >> 3) | ((gr << 2) & 0x3E0u) | ((b << 7) & 0x7C00u) | ((a << 8) & 0x8000u));
    };
    auto to32 = [&](uint32_t e)
    {
        const uint32_t r = g.ld8(e), gr = g.ld8(e + 1u), b = g.ld8(e + 2u), a = g.ld8(e + 3u);
        return (b << 16) | (gr << 8) | r | ((a * 0x808081u) & 0xFF000000u);
    };
    auto writeBack = [&](uint32_t bytes) // 0x321B90(clut, clut + bytes - 1)
    {
        const uint32_t clut = g.ld32(raster + 8u);
        setReg64(ctx, 11, raster64);
        call(rdram, ctx, runtime, 0x321B90u, {clut, clut + bytes - 1u});
        finish(reg64(ctx, 2));
    };
    const uint32_t swap = 0x6AB3A0u;

    const uint32_t format = g.ld8(raster + 0x23u) & 0x6Fu;
    switch (format)
    {
    case 0x40: case 0x41: // PAL4 1555
    {
        uint32_t out = g.ld32(raster + 8u);
        for (uint32_t k = 0; k < 16; ++k, out += 2u)
            g.st16(out, to16(palette + 4u * k));
        setReg64(ctx, 6, sext(palette + 0x40u));
        setReg64(ctx, 7, sext(g.ld32(raster + 8u)));
        setReg64(ctx, 8, ~0ull);
        return writeBack(0xA0u);
    }
    case 0x45: // PAL4 8888
    {
        uint32_t out = g.ld32(raster + 8u);
        for (uint32_t k = 0; k < 16; ++k, out += 4u)
            g.st32(out, to32(palette + 4u * k));
        setReg64(ctx, 6, sext(palette + 0x40u));
        setReg64(ctx, 7, sext(g.ld32(raster + 8u)));
        setReg64(ctx, 8, ~0ull);
        setReg64(ctx, 9, 0x808081u);
        setReg64(ctx, 10, 0xFFFFFFFFFF000000ull);
        return writeBack(0xC0u);
    }
    case 0x20: case 0x21: case 0x25: // PAL8, CSM1 order
    {
        const bool full = format == 0x25u;
        uint32_t out = g.ld32(raster + 8u);
        uint32_t e = 0;
        for (uint32_t i = 0; i < 0x100u; ++i)
        {
            e = palette + 4u * ((i & 0xE7u) | g.ld32(swap + ((static_cast<uint32_t>(static_cast<int32_t>(i) >> 1)) & 0xCu)));
            if (full)
            {
                g.st32(out, to32(e));
                out += 4u;
            }
            else
            {
                g.st16(out, to16(e));
                out += 2u;
            }
        }
        setReg64(ctx, 6, full ? g.ld8(e) : (g.ld8(e + 3u) << 8) & 0x8000u);
        setReg64(ctx, 7, 0);
        setReg64(ctx, 8, 0x100u);
        setReg64(ctx, 9, sext(g.ld32(raster + 8u)));
        setReg64(ctx, 10, full ? 0x808081u : swap);
        return writeBack(full ? 0x480u : 0x280u);
    }
    default:
        finish(format - 0x20u < 0x26u ? 0x6AB4F0u : format);
    }
}
