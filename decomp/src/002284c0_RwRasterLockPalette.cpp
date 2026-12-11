// 0x2284C0 RwRasterLockPalette(raster, lockMode) (RenderWare): the device's palette lock (stdFunc
// rwSTANDARDRASTERLOCKPALETTE)(&palette, raster, lockMode), palette a stack word (0x20-byte frame, not set first).
// Returns palette when that worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2284C0, RwRasterLockPalette, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t palette = stackFrame.at(0);
    const uint64_t raster = reg64(ctx, 4), lockMode = reg64(ctx, 5);
    const uint32_t lock = g.ld32(rw_engine::stdFunc(rw_engine::kRasterLockPalette));
    setReg64(ctx, 6, lockMode);
    setReg64(ctx, 5, raster);
    setReg(ctx, 4, palette);
    setReg(ctx, 2, lock);
    call(rdram, ctx, runtime, lock);
    ret(ctx, reg64(ctx, 2) != 0 ? g.ld32(palette) : 0);
}
