// 0x2250A8 RwCameraShowRaster(camera, device, flags) (RenderWare): shows the camera's frame buffer (+0x60) with
// 0x2285B8 RwRasterShowRaster(frameBuffer, device, flags). Returns camera when that worked, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2250A8, RwCameraShowRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint64_t camera = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2285B8u, {g.ld32(static_cast<uint32_t>(camera) + 0x60)});
    setReg64(ctx, 2, reg64(ctx, 2) != 0 ? camera : 0);
    retVoid(ctx);
}
