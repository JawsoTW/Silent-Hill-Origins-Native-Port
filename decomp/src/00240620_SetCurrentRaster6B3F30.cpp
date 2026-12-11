// 0x240620 SetCurrentRaster6B3F30(unused, raster): remembers raster at 0x6B3F30 and copies its width / height
// (the shorts at +0x1C / +0x1E) and the words at +0xC / +0x10 into 0x704100..0x70410C; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x240620, SetCurrentRaster6B3F30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kInfo = 0x704100u;
    const uint32_t raster = arg(ctx, 1);
    g.st32(0x6B3F30u, raster);
    const int32_t width = static_cast<int16_t>(g.ld16(raster + 0x1Cu));
    g.st32(kInfo, static_cast<uint32_t>(width));
    const int32_t height = static_cast<int16_t>(g.ld16(raster + 0x1Eu));
    g.st32(kInfo + 4u, static_cast<uint32_t>(height));
    const uint32_t wordC = g.ld32(raster + 0xCu);
    g.st32(kInfo + 8u, wordC);
    const uint32_t word10 = g.ld32(raster + 0x10u);
    g.st32(kInfo + 0xCu, word10);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 7, 0x700000u);
    setReg(ctx, 6, kInfo);
    setReg(ctx, 3, wordC);
    setReg(ctx, 4, word10);
    return ret(ctx, 1);
}
