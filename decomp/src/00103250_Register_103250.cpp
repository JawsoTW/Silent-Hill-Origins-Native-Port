// 0x103250 Register_103250(obj, desc): desc gets the six handlers 0x102F40, 0x102FA0, 0x103090, 0x1030F0,
// 0x103208 and 0x1031B0 (+0x18), +0x14 = 0 and +0x1C = obj; unless func_102F10 (0x102F10)(pool, obj) (pool =
// *0x338280)
// already has it, the first free node n (pool->+0, linked through +4 next and +8 previous) moves to the head of the
// used
// list (pool->+8, count +0xC), the free count +0x14 goes down and n->+0 = obj; returns the used count (or 102F10's
// answer / 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103250, Register_103250, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), desc = arg(ctx, 1);
    g.st32(desc + 0, 0x102F40u);
    g.st32(desc + 4, 0x102FA0u);
    g.st32(desc + 8, 0x103090u);
    g.st32(desc + 0xC, 0x1030F0u);
    g.st32(desc + 0x10, 0x103208u);
    g.st32(desc + 0x18, 0x1031B0u);
    g.st32(desc + 0x1C, obj);
    g.st32(desc + 0x14, 0);
    const uint32_t pool = g.ld32(0x338280u);
    const uint32_t found = call(rdram, ctx, runtime, 0x102F10u, {pool, obj});
    if (found != 0)
    {
        ret(ctx, found);
        return;
    }
    const uint32_t node = g.ld32(pool);
    if (node == 0)
    {
        ret(ctx, 0);
        return;
    }
    // off the free list
    if (g.ld32(node + 8) != 0)
        g.st32(g.ld32(node + 8) + 4, g.ld32(node + 4));
    if (g.ld32(node + 4) != 0)
        g.st32(g.ld32(node + 4) + 8, g.ld32(node + 8));
    if (g.ld32(pool) == node)
        g.st32(pool, g.ld32(node + 4));
    g.st32(pool + 4, g.ld32(pool + 4) - 1);
    // onto the head of the used list
    const uint32_t head = g.ld32(pool + 8);
    if (head != 0)
        g.st32(head + 8, node);
    g.st32(node + 8, 0);
    g.st32(node + 4, g.ld32(pool + 8));
    g.st32(pool + 8, node);
    const uint32_t used = g.ld32(pool + 0xC) + 1;
    g.st32(pool + 0xC, used);
    g.st32(pool + 0x14, g.ld32(pool + 0x14) - 1);
    g.st32(node, obj);
    ret(ctx, used);
}
