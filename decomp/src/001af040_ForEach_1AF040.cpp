// 0x1AF040 ForEach_1AF040(obj, x): when +0x20 is set, each item of the list at +0x34 (node: +0 item, +4 next) gets
// method 0x14 (vtable at +0x258) with x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF040, ForEach_1AF040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    setReg(ctx, 2, g.ld32(obj + 0x20u));
    if (g.ld32(obj + 0x20u) == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t node = g.ld32(obj + 0x34u); node != 0; node = g.ld32(node + 4u))
    {
        const uint32_t item = g.ld32(node);
        setReg(ctx, 6, item);
        setReg64(ctx, 5, x);
        if (item == 0)
            continue;
        const uint32_t vt = g.ld32(item + 0x258u);
        const uint32_t fn = g.ld32(vt + 0x14u);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn,
             {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))))});
    }
    retVoid(ctx);
}
