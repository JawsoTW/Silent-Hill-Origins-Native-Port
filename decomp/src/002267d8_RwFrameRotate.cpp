// 0x2267D8 RwFrameRotate(frame, axis, angle in f12, combine) (RenderWare): 0x24B8C8 RwMatrixRotate(
// &frame->modelling, axis, angle, combine), then 0x2264B8 RwFrameUpdateObjects(frame). Returns frame.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2267D8, RwFrameRotate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint64_t frame = reg64(ctx, 4);
    Frame stackFrame(ctx, 0x20); // the game's frame: the matrix code copies a stack temporary whole, unset words too
    call(rdram, ctx, runtime, 0x24B8C8u, {static_cast<uint32_t>(frame) + 0x10}); // axis, f12, combine passed through
    setReg64(ctx, 4, frame);
    call(rdram, ctx, runtime, 0x2264B8u);
    setReg64(ctx, 2, frame);
    retVoid(ctx);
}
