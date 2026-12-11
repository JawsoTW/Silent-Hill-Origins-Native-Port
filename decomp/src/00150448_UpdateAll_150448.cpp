// 0x150448 UpdateAll_150448(pool, dt f12): goes through the pool's used list (head +0x10, count +0x14; node links
// next +0x180, prev +0x184): a running node (+0xD4 set) is updated with func_14D788 (0x14D788)(node, dt); a finished
// one is shut down (ReleaseFieldD8_14F1D0 (0x14F1D0)(node)) and moved to the front of the free list (head +8, counts
// +0xC and +0x1C). v0 is the last free count or what the last update returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150448, UpdateAll_150448, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x50);
    for (uint32_t node = g.ld32(pool + 0x10); node != 0;)
    {
        const uint32_t following = g.ld32(node + 0x180);
        if (g.ld32(node + 0xD4) != 0)
        {
            setReg(ctx, 4, node);
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x14D788u);
            node = following;
            continue;
        }
        call(rdram, ctx, runtime, 0x14F1D0u, {node});
        // Unlink it from the used list.
        if (const uint32_t prev = g.ld32(node + 0x184); prev != 0)
            g.st32(prev + 0x180, g.ld32(node + 0x180));
        if (const uint32_t next = g.ld32(node + 0x180); next != 0)
            g.st32(next + 0x184, g.ld32(node + 0x184));
        if (g.ld32(pool + 0x10) == node)
            g.st32(pool + 0x10, g.ld32(node + 0x180));
        g.st32(pool + 0x14, g.ld32(pool + 0x14) - 1);
        // Push it on the free list.
        if (const uint32_t head = g.ld32(pool + 8); head != 0)
            g.st32(head + 0x184, node);
        const uint32_t head = g.ld32(pool + 8);
        g.st32(node + 0x184, 0);
        g.st32(node + 0x180, head);
        g.st32(pool + 8, node);
        const uint32_t freeCount = g.ld32(pool + 0xC) + 1, total = g.ld32(pool + 0x1C) + 1;
        g.st32(pool + 0xC, freeCount);
        g.st32(pool + 0x1C, total);
        setReg(ctx, 2, freeCount);
        node = following;
    }
    retVoid(ctx);
}
