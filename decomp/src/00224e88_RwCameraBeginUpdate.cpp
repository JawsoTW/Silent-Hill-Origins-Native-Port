// 0x224E88 RwCameraBeginUpdate(camera) (RenderWare): calls the camera's own beginUpdate function (+0x18) with the
// same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x224E88, RwCameraBeginUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t beginUpdate = g.ld32(arg(ctx, 0) + 0x18);
    setReg(ctx, 2, beginUpdate); // v0 holds the pointer as the game calls through it
    call(rdram, ctx, runtime, beginUpdate);
    ctx->pc = reg(ctx, 31);
}
