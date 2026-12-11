// 0x224E68 RwCameraEndUpdate(camera) (RenderWare): calls the camera's own endUpdate function (+0x1C) with the same
// arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x224E68, RwCameraEndUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t endUpdate = g.ld32(arg(ctx, 0) + 0x1C);
    setReg(ctx, 2, endUpdate);
    call(rdram, ctx, runtime, endUpdate);
    ctx->pc = reg(ctx, 31);
}
