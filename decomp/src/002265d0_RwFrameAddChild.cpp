// 0x2265D0 RwFrameAddChild(parent, child) (RenderWare): takes the child off its old parent first (0x226668
// RwFrameRemoveChild) if it has one (+4), puts it at the front of the parent's children (+0x98, siblings +0x9C),
// sets its parent, gives its subtree the parent's root (0x225EF0 with the parent's root +0xA0); if the child was
// on the dirty-frame list (flags +3 & 3; link next +8, prev +0xC) takes it off and clears those flags; then marks
// it for update (0x2264B8 RwFrameUpdateObjects). Returns parent.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2265D0, RwFrameAddChild, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t parent = reg64(ctx, 4), child = reg64(ctx, 5);
    const uint32_t p = static_cast<uint32_t>(parent), c = static_cast<uint32_t>(child);
    if (g.ld32(c + 4u) != 0)
    {
        setReg64(ctx, 4, child);
        call(rdram, ctx, runtime, 0x226668u);
    }
    g.st32(c + 0x9Cu, g.ld32(p + 0x98u));
    g.st32(p + 0x98u, c);
    g.st32(c + 4u, p);
    setReg64(ctx, 4, child);
    call(rdram, ctx, runtime, 0x225EF0u, {c, g.ld32(p + 0xA0u)});
    if (g.ld8(c + 3u) & 3u)
    {
        g.st32(g.ld32(c + 0xCu), g.ld32(c + 8u));
        g.st32(g.ld32(c + 8u) + 4u, g.ld32(c + 0xCu));
        g.st8(c + 3u, g.ld8(c + 3u) & 0xFCu);
    }
    setReg64(ctx, 4, child);
    call(rdram, ctx, runtime, 0x2264B8u);
    setReg64(ctx, 2, parent);
    ctx->pc = reg(ctx, 31);
}
