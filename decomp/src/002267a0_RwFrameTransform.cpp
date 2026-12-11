// 0x2267A0 RwFrameTransform(frame, matrix, combine) (RenderWare): 0x24BE90 RwMatrixTransform(&frame->modelling,
// matrix, combine), then 0x2264B8 RwFrameUpdateObjects(frame). Returns frame (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2267A0, RwFrameTransform, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint64_t frame = reg64(ctx, 4);
    Frame stackFrame(ctx, 0x20); // the game's frame: the matrix code copies a stack temporary whole, unset words too
    call(rdram, ctx, runtime, 0x24BE90u, {static_cast<uint32_t>(frame) + 0x10}); // matrix, combine passed through
    setReg64(ctx, 4, frame);
    call(rdram, ctx, runtime, 0x2264B8u);
    setReg64(ctx, 2, frame);
    retVoid(ctx);
}
