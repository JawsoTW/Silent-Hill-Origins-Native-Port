// 0x25C498 ReleaseSectorData78(world) (RenderWare): walks the world's BSP tree from its root (+0x1C; NULL returns
// NULL) the same way as RpWorldForAllWorldSectors (left +8 before right +0xC, pending right children on an
// unchecked 0x100-byte stack in its frame) and, for every sector (type +0 negative) holding something at +0x78,
// releases it with 0x258990 and clears the pointer. Returns world.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25C498, ReleaseSectorData78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x150); // the game's stack frame: callees see the same stack addresses
    const uint64_t world = reg64(ctx, 4);
    uint32_t node = g.ld32(static_cast<uint32_t>(world) + 0x1Cu);
    if (node == 0)
        return ret(ctx, 0);
    uint32_t top = stackFrame.at(0);
    int32_t pending = 0;
    do
    {
        if (static_cast<int32_t>(g.ld32(node)) < 0)
        {
            const uint32_t held = g.ld32(node + 0x78u);
            if (held != 0)
            {
                call(rdram, ctx, runtime, 0x258990u, {held});
                g.st32(node + 0x78u, 0);
            }
            node = g.ld32(top);
            --pending;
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
