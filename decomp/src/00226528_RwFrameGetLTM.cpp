// 0x226528 RwFrameGetLTM(frame) (RenderWare): if the root of the frame's hierarchy (frame->root, +0xA0) has its
// "LTM out of date" private flag (bit 0 of the byte at +3), brings the hierarchy up to date first (0x2295B0
// _rwFrameSyncHierarchyLTM(root)). Returns &frame->ltm (+0x50).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226528, RwFrameGetLTM, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t frame = arg(ctx, 0);
    const uint32_t root = g.ld32(frame + 0xA0);
    if (g.ld8(root + 3) & 1)
        call(rdram, ctx, runtime, 0x2295B0u, {root});
    ret(ctx, frame + 0x50);
}
