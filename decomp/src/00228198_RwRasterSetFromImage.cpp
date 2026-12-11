// 0x228198 RwRasterSetFromImage(raster, image) (RenderWare): the device's raster-from-image (stdFunc
// rwSTANDARDRASTERSETIMAGE)(raster, image, 0); if that failed returns NULL. Otherwise a gamma-corrected image
// (flags bit 1) marks the raster gamma-corrected too (privateFlags +0x22 |= 1). Returns raster.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x228198, RwRasterSetFromImage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t image = arg(ctx, 1);
    const uint32_t setImage = g.ld32(rw_engine::stdFunc(rw_engine::kRasterSetImage));
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, setImage);
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, setImage);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    if ((g.ld32(image) & 2u) != 0)
    {
        const uint32_t r = static_cast<uint32_t>(raster);
        g.st8(r + 0x22u, g.ld8(r + 0x22u) | 1u);
    }
    setReg64(ctx, 2, raster);
    ctx->pc = reg(ctx, 31);
}
