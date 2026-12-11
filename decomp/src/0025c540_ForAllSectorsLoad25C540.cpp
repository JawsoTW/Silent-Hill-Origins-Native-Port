// 0x25C540 ForAllSectorsLoad25C540(world) (RenderWare world): walks the world's BSP tree (+0x1C) with a stack of
// up to 64 far children in its own frame: plane nodes (+0 >= 0) go to the near child (+8) and push the far one
// (+0xC). A sector (+0 < 0) without data (+0x78) gets 0x258838(+0x84) and 0x25B988(world, that, sector, world +0x10
// table entry +0x80 * 4), which gives the world to go on with; a NULL from either (or an empty tree) gives NULL.
// Returns the world.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25C540, ForAllSectorsLoad25C540, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x160);
    uint32_t world = arg(ctx, 0);
    uint32_t node = g.ld32(world + 0x1Cu);
    if (node == 0)
        return ret(ctx, 0);
    uint32_t top = frame.at(0); // the stack of far children, one word above the frame's start each
    int32_t depth = 0;
    do
    {
        if (static_cast<int32_t>(g.ld32(node)) >= 0)
        {
            top += 4u;
            ++depth;
            g.st32(top, g.ld32(node + 0xCu));
            node = g.ld32(node + 8u);
            continue;
        }
        const uint32_t entry = g.ld32(world + 0x10u) + (static_cast<uint32_t>(g.ld16(node + 0x80u)) << 2);
        if (g.ld32(node + 0x78u) == 0)
        {
            const uint32_t data = call(rdram, ctx, runtime, 0x258838u, {g.ld16(node + 0x84u)});
            if (data == 0)
                return ret(ctx, 0);
            world = call(rdram, ctx, runtime, 0x25B988u, {world, data, node, entry});
            if (world == 0)
                return ret(ctx, 0);
        }
        node = g.ld32(top);
        --depth;
        top -= 4u;
    } while (depth >= 0);
    return ret(ctx, world);
}
