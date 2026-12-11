// 0x113BA8 Add_113BA8(obj, item): when item is one of the obj->+0xC entries at obj + 0xD8 (index i): it is
// taken off the list at obj + 0x1A8 (func_113FC8 (0x113FC8)), a new 12-byte node {item, i, old head} (func_2023C0
// (0x2023C0)(12, 2)) becomes the head, then method 0x58 of item (vtable at +0x34)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x113BA8, Add_113BA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    setReg(ctx, 2, g.ld32(obj + 0xC));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0xC)); ++i)
    {
        setReg(ctx, 2, 0);
        if (g.ld32(obj + 0xD8 + static_cast<uint32_t>(i) * 4) != item)
            continue;
        call(rdram, ctx, runtime, 0x113FC8u, {obj + 0x1A8, item});
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {12, 2});
        const uint32_t head = g.ld32(obj + 0x1A8);
        g.st32(obj + 0x1A8, node);
        g.st32(node + 4, static_cast<uint32_t>(i));
        g.st32(node + 8, head);
        g.st32(node, item);
        const uint32_t vtable = g.ld32(item + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58));
        const uint32_t method = g.ld32(vtable + 0x5C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {item + delta});
        break;
    }
    retVoid(ctx);
}
