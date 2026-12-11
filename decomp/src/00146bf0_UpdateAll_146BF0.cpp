// 0x146BF0 UpdateAll_146BF0(a, ?, x): with f = the float at a->+0x48, for each node of the list at
// *0x33847C (next at +0xEC) whose +0x100 and +0x1B8 are both set: func_1436F0 (0x1436F0)(node, x, f)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146BF0, UpdateAll_146BF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), x = arg(ctx, 2);
    const float f = g.ldf(a + 0x48);
    setReg(ctx, 2, 0x340000u);
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
    {
        setReg(ctx, 2, g.ld32(node + 0x100));
        if (g.ld32(node + 0x100) == 0)
            continue;
        setReg(ctx, 2, g.ld32(node + 0x1B8));
        if (g.ld32(node + 0x1B8) == 0)
            continue;
        ctx->f[12] = f;
        call(rdram, ctx, runtime, 0x1436F0u, {node, x});
    }
    retVoid(ctx);
}
