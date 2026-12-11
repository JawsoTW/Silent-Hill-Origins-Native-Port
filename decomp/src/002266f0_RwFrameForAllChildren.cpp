// 0x2266F0 RwFrameForAllChildren(frame, callBack, data) (RenderWare): calls callBack(child, data) for each child of
// frame (child +0x98, next sibling +0x9C, read before each call), stopping when it returns NULL. Returns frame.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2266F0, RwFrameForAllChildren, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t frame = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    uint32_t child = g.ld32(static_cast<uint32_t>(frame) + 0x98u);
    setReg(ctx, 2, child);
    while (child != 0)
    {
        const uint32_t next = g.ld32(child + 0x9Cu);
        setReg(ctx, 4, child);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        child = next;
        setReg(ctx, 2, next);
    }
    setReg64(ctx, 2, frame);
    ctx->pc = reg(ctx, 31);
}
