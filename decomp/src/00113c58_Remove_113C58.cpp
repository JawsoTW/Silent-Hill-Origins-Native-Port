// 0x113C58 Remove_113C58(obj, item): unlinks and frees (func_2022E0 (0x2022E0)) the first node of the list at
// obj->+0x1A8 (next at +8) whose word +0 is item, then method 0x60 of item (vtable at +0x34)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113C58, Remove_113C58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t list = obj + 0x1A8;
    uint32_t prev = 0;
    for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(node + 8))
    {
        setReg(ctx, 2, g.ld32(node));
        if (g.ld32(node) != item)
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
    const uint32_t vtable = g.ld32(item + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60));
    const uint32_t method = g.ld32(vtable + 0x64);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {item + delta});
    retVoid(ctx);
}
