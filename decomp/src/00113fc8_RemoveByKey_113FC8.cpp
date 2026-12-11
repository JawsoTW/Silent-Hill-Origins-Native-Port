// 0x113FC8 RemoveByKey_113FC8(list, key): unlinks and frees (func_2022E0 (0x2022E0)) the first node of the
// singly linked list at list->+0 (next at +8) whose word +0 is key
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113FC8, RemoveByKey_113FC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), key = arg(ctx, 1);
    uint32_t prev = 0;
    for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(node + 8))
    {
        setReg(ctx, 2, g.ld32(node));
        if (g.ld32(node) != key)
        {
            prev = node;
            continue;
        }
        if (node == g.ld32(list))
            g.st32(list, g.ld32(node + 8));
        if (prev != 0)
            g.st32(prev + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        break;
    }
    retVoid(ctx);
}
