// 0x106E90 Visit_106E90(list, obj): calls obj's virtual method at vtable (+0x34) +0x80 with each item of the
// list at list->+0x48 (node +0 item, +4 next), then its method at +0x90
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106E90, Visit_106E90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x48); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t item = g.ld32(node);
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x80));
        const uint32_t method = g.ld32(vtable + 0x84);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, item});
    }
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x90));
        const uint32_t method = g.ld32(vtable + 0x94);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, obj + delta);
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
