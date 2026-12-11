// 0x146940 ResetAll_146940(): when the player object at *0x33870C has a +0xC object in state 2 (its
// +0xC0): for each node of the list at *0x33847C (next at +0xEC) whose +0x100 is set: func_25EBA0 (0x25EBA0)(node->
// +0x11C, 0), func_144CC0 (0x144CC0)(node) and func_143F48 (0x143F48)(node)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146940, ResetAll_146940, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sub = g.ld32(g.ld32(0x33870Cu) + 0xC);
    setReg(ctx, 2, sub);
    if (sub == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(sub + 0xC0) ^ 2);
    if (g.ld32(sub + 0xC0) != 2)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
    {
        setReg(ctx, 2, g.ld32(node + 0x100));
        if (g.ld32(node + 0x100) == 0)
            continue;
        call(rdram, ctx, runtime, 0x25EBA0u, {g.ld32(node + 0x11C), 0});
        call(rdram, ctx, runtime, 0x144CC0u, {node});
        call(rdram, ctx, runtime, 0x143F48u, {node});
    }
    retVoid(ctx);
}
