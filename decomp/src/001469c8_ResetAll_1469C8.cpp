// 0x1469C8 ResetAll_1469C8(): for each node of the list at *0x33847C (next at +0xEC) whose +0x100 is set:
// func_25EBA0 (0x25EBA0)(node->+0x11C, 0) and func_143430 (0x143430)(node, node->+0x1A0 != 0); then the function at
// *0x730FE8 with (10, 5) and with (11, 6)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1469C8, ResetAll_1469C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t node = g.ld32(0x33847Cu); node != 0; node = g.ld32(node + 0xEC))
    {
        if (g.ld32(node + 0x100) == 0)
            continue;
        call(rdram, ctx, runtime, 0x25EBA0u, {g.ld32(node + 0x11C), 0});
        call(rdram, ctx, runtime, 0x143430u, {node, g.ld32(node + 0x1A0) != 0 ? 1u : 0u});
    }
    const uint32_t table = 0x730FD8u;
    setReg(ctx, 2, g.ld32(table + 0x10));
    call(rdram, ctx, runtime, g.ld32(table + 0x10), {10, 5});
    setReg(ctx, 2, g.ld32(table + 0x10));
    call(rdram, ctx, runtime, g.ld32(table + 0x10), {11, 6});
    retVoid(ctx);
}
