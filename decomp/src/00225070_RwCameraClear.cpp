// 0x225070 RwCameraClear(camera, colour, clearMode) (RenderWare): the device's camera clear (stdFunc
// rwSTANDARDCAMERACLEAR) with the same arguments. Returns camera (whole register) when it worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225070, RwCameraClear, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t camera = reg64(ctx, 4);
    const uint32_t clear = g.ld32(rw_engine::stdFunc(rw_engine::kCameraClear));
    setReg(ctx, 2, clear);
    call(rdram, ctx, runtime, clear);
    setReg64(ctx, 2, reg64(ctx, 2) != 0 ? camera : 0);
    retVoid(ctx);
}
