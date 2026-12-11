// 0x1903E8 FindAndUse_1903E8(obj, key): finds the first node of the list at obj->+0xB4 (node +0 item, +4 next)
// whose item has +0x2C == key; returns func_18D700 (0x18D700)(obj, that item or 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1903E8, FindAndUse_1903E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    uint32_t found = 0;
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0xB4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t item = g.ld32(node);
        if (sext(g.ld32(item + 0x2C)) == key)
        {
            found = item;
            break;
        }
    }
    setReg(ctx, 7, found);
    call(rdram, ctx, runtime, 0x18D700u, {arg(ctx, 0), found});
    retVoid(ctx);
}
