// 0x228340 RwRasterUnlockPalette(raster) (RenderWare): the device's palette unlock (stdFunc
// rwSTANDARDRASTERUNLOCKPALETTE)(NULL, raster, 0), then clears the raster's palette-lock bits (0x18 of the private
// flags byte at +0x22). Returns raster (whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x228340, RwRasterUnlockPalette, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t unlock = g.ld32(rw_engine::stdFunc(rw_engine::kRasterUnlockPalette));
    setReg64(ctx, 6, 0);
    setReg64(ctx, 5, raster);
    setReg64(ctx, 4, 0);
    setReg(ctx, 2, unlock);
    call(rdram, ctx, runtime, unlock);
    const uint32_t privateFlags = static_cast<uint32_t>(raster) + 0x22;
    g.st8(privateFlags, static_cast<uint8_t>(g.ld8(privateFlags) & 0xE7));
    setReg64(ctx, 2, raster);
    retVoid(ctx);
}
