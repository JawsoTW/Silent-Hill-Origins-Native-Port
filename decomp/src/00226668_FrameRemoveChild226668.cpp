// 0x226668 FrameRemoveChild226668(frame) (RenderWare RwFrameRemoveChild): unlinks frame from its parent's (+4) child
// list (first child +0x98, next sibling +0x9C), clears its parent and next links, makes it the root of its own
// hierarchy (0x225EF0(frame, frame)) and marks it dirty (0x2264B8). Returns frame.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226668, FrameRemoveChild226668, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t frame64 = reg64(ctx, 4);
    const uint32_t frame = static_cast<uint32_t>(frame64);
    const uint32_t parent = g.ld32(frame + 4u);
    const uint32_t first = g.ld32(parent + 0x98u);
    if (first == frame)
        g.st32(parent + 0x98u, g.ld32(frame + 0x9Cu));
    else
    {
        uint32_t prev = first;
        while (g.ld32(prev + 0x9Cu) != frame)
            prev = g.ld32(prev + 0x9Cu);
        g.st32(prev + 0x9Cu, g.ld32(frame + 0x9Cu));
    }
    g.st32(frame + 4u, 0);
    g.st32(frame + 0x9Cu, 0);
    call(rdram, ctx, runtime, 0x225EF0u, {frame, frame});
    call(rdram, ctx, runtime, 0x2264B8u, {frame});
    setReg64(ctx, 2, frame64);
    ctx->pc = reg(ctx, 31);
}
