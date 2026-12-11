// 0x228620 RwRasterSubRaster(subRaster, raster, rect) (RenderWare): only for a raster made without its own pixels
// (privateFlags +0x21 bit 0x80), else returns NULL. Sets the sub raster's width/height (+0xC/+0x10) from the rect
// (w +8, h +0xC) and its offsets (+0x1C/+0x1E) to the raster's plus the rect's x/y (+0/+4), then asks the device
// (stdFunc rwSTANDARDRASTERSUBRASTER at 0x731040) with (subRaster, raster, 0). On success the sub raster's parent
// (+0) becomes the raster's parent and subRaster is returned; otherwise NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x228620, RwRasterSubRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kSubRasterFunc = 0x731040u;
    const uint64_t subRaster = reg64(ctx, 4), raster = reg64(ctx, 5);
    const uint32_t sub = static_cast<uint32_t>(subRaster), r = static_cast<uint32_t>(raster), rect = arg(ctx, 2);
    setReg64(ctx, 8, reg64(ctx, 6));
    if ((g.ld8(sub + 0x21u) & 0x80u) == 0)
        return ret(ctx, 0);
    g.st32(sub + 0xCu, g.ld32(rect + 8u));
    g.st32(sub + 0x10u, g.ld32(rect + 0xCu));
    g.st16(sub + 0x1Cu, static_cast<uint16_t>(g.ld16(r + 0x1Cu) + g.ld16(rect)));
    g.st16(sub + 0x1Eu, static_cast<uint16_t>(g.ld16(r + 0x1Eu) + g.ld16(rect + 4u)));
    setReg64(ctx, 4, subRaster);
    setReg64(ctx, 5, raster);
    setReg64(ctx, 6, 0);
    setReg(ctx, 7, 0x730000u);
    call(rdram, ctx, runtime, g.ld32(kSubRasterFunc));
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    g.st32(sub, g.ld32(r));
    setReg64(ctx, 2, subRaster);
    ctx->pc = reg(ctx, 31);
}
