// 0x1081F0 Destroy_1081F0(obj, flags): frees every node of the list at obj->+8 (next at +0) and each
// node's buffer +0xC (func_2022E0 (0x2022E0)), then obj when flags & 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1081F0, Destroy_1081F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    while (g.ld32(obj + 8) != 0)
    {
        const uint32_t node = g.ld32(obj + 8);
        g.st32(obj + 8, g.ld32(node));
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node + 0xC)});
        call(rdram, ctx, runtime, 0x2022E0u, {node});
    }
    setReg(ctx, 2, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
