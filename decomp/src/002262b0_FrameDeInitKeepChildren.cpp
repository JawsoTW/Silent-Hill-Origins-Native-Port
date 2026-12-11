// 0x2262B0 FrameDeInitKeepChildren(frame) (RenderWare, the part of frame destruction before the memory goes):
// tears down the frame's plugin data (0x24E5F8 RwPluginRegistryDeInitObject on the frame registry 0x5C0400),
// takes it off its parent (0x226668 RwFrameRemoveChild) if it has one (+4), takes it off the dirty-frame list if
// it is on it (flags +3 & 3; link next +8, prev +0xC), and orphans each child (+0x98, siblings +0x9C: parent = NULL).
// v0 is left as the game leaves it (0 if it was not dirty, else the dirty link's prev word).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2262B0, FrameDeInitKeepChildren, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFrameRegistry = 0x5C0400u;
    const uint64_t frame = reg64(ctx, 4);
    const uint32_t f = static_cast<uint32_t>(frame);
    setReg64(ctx, 5, frame);
    call(rdram, ctx, runtime, 0x24E5F8u, {kFrameRegistry});
    if (g.ld32(f + 4u) != 0)
    {
        setReg64(ctx, 4, frame);
        call(rdram, ctx, runtime, 0x226668u);
    }
    setReg(ctx, 2, g.ld8(f + 3u) & 3u);
    if (reg64(ctx, 2) != 0)
    {
        g.st32(g.ld32(f + 0xCu), g.ld32(f + 8u));
        setReg(ctx, 2, g.ld32(f + 0xCu));
        g.st32(g.ld32(f + 8u) + 4u, g.ld32(f + 0xCu));
    }
    for (uint32_t child = g.ld32(f + 0x98u); child != 0; child = g.ld32(child + 0x9Cu))
        g.st32(child + 4u, 0);
    ctx->pc = reg(ctx, 31);
}
