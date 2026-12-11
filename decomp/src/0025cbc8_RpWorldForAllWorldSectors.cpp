// 0x25CBC8 RpWorldForAllWorldSectors(world, callBack, data) (RenderWare): walks the world's BSP tree from its root
// (+0x1C) depth first, left child (+8) before right (+0xC), keeping the right children still to visit on a small
// stack of words in its own stack frame (the game does not check its 0x100 bytes). A node whose type (+0) is
// negative is a sector: callBack(sector, data) is called for it, and NULL ends the walk. Returns world.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25CBC8, RpWorldForAllWorldSectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x160); // the game's stack frame: callees see the same stack addresses
    const uint64_t world = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    uint32_t top = stackFrame.at(0); // the last pushed right child; the stack starts one word above
    int32_t pending = 0;
    uint32_t node = g.ld32(static_cast<uint32_t>(world) + 0x1Cu);
    do
    {
        if (static_cast<int32_t>(g.ld32(node)) < 0)
        {
            setReg(ctx, 4, node);
            setReg64(ctx, 5, data);
            call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
            --pending;
            if (reg64(ctx, 2) == 0)
                break;
            node = g.ld32(top);
            top -= 4u;
        }
        else
        {
            top += 4u;
            ++pending;
            g.st32(top, g.ld32(node + 0xCu));
            node = g.ld32(node + 8u);
        }
    } while (pending >= 0);
    setReg64(ctx, 2, world);
    ctx->pc = reg(ctx, 31);
}
