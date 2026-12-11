// 0x228130 RwImageSetFromRaster(image, raster) (RenderWare): the device's image-from-raster (stdFunc
// rwSTANDARDIMAGEGETRASTER)(image, raster, 0); if that failed returns NULL. Otherwise a gamma-corrected raster
// (privateFlags +0x22 bit 0) marks the image gamma-corrected too (image->flags |= 2). Returns image.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x228130, RwImageSetFromRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t image = reg64(ctx, 4);
    const uint32_t raster = arg(ctx, 1);
    const uint32_t getRaster = g.ld32(rw_engine::stdFunc(rw_engine::kImageGetRaster));
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, getRaster);
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, getRaster);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    if ((g.ld8(raster + 0x22u) & 1u) != 0)
    {
        const uint32_t img = static_cast<uint32_t>(image);
        g.st32(img, g.ld32(img) | 2u);
    }
    setReg64(ctx, 2, image);
    ctx->pc = reg(ctx, 31);
}
