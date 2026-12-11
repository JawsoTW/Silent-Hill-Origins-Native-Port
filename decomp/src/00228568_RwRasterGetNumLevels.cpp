// 0x228568 RwRasterGetNumLevels(raster) (RenderWare): a raster without mipmaps (format flag 0x8000, the byte at
// +0x23 being the top of the format) has 1 level; otherwise asks the device (stdFunc
// rwSTANDARDRASTERGETMIPLEVELS)(&numLevels, raster, 0) and returns numLevels, or -1 if that failed.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x228568, RwRasterGetNumLevels, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = arg(ctx, 0);
    const uint32_t numLevels = stackFrame.at(0);
    setReg(ctx, 3, 0x730000u);
    if (((g.ld8(raster + 0x23u) << 8) & 0x8000u) == 0)
        return ret(ctx, 1);
    const uint32_t getMipLevels = g.ld32(rw_engine::stdFunc(rw_engine::kRasterGetMipLevels));
    setReg(ctx, 2, getMipLevels);
    call(rdram, ctx, runtime, getMipLevels, {numLevels, raster, 0});
    const bool ok = reg64(ctx, 2) != 0;
    ret(ctx, ok ? g.ld32(numLevels) : 0xFFFFFFFFu);
}
