// 0x225EF0 _rwSetHierarchyRoot(frame, root) (RenderWare): frame->root (+0xA0) = root, and the same for every frame
// below it (children from +0x98, then each one's next sibling at +0x9C), depth first as the game recurses.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225EF0, RwSetHierarchyRoot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t frame = arg(ctx, 0), root = arg(ctx, 1);
    g.st32(frame + 0xA0, root);
    for (uint32_t child = g.ld32(frame + 0x98); child != 0; child = g.ld32(child + 0x9C))
        call(rdram, ctx, runtime, 0x225EF0u, {child, root});
    ctx->pc = reg(ctx, 31); // v0 untouched
}
