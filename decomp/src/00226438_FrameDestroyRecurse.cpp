// 0x226438 FrameDestroyRecurse(frame) (RenderWare, under RwFrameDestroyHierarchy): if frame is set, destroys all its
// children's hierarchies first (child +0x98, next sibling +0x9C, read before each child goes), then the frame itself
// (0x2263F0). The game calls itself for each child; so does this, each level with its own stack frame.
#include "ps2x_decomp.h"

namespace
{
void destroyRecurse(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t frame)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    if (frame == 0)
        return;
    uint32_t child = g.ld32(frame + 0x98u);
    while (child != 0)
    {
        const uint32_t next = g.ld32(child + 0x9Cu);
        setReg(ctx, 4, child);
        destroyRecurse(rdram, ctx, runtime, child);
        child = next;
    }
    call(rdram, ctx, runtime, 0x2263F0u, {frame});
}
}

PS2X_DECOMP(0x226438, FrameDestroyRecurse, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    destroyRecurse(rdram, ctx, runtime, arg(ctx, 0));
    ctx->pc = reg(ctx, 31);
}
