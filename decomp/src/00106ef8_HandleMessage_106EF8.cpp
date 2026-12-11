// 0x106EF8 HandleMessage_106EF8(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg); for the
// message at *0x6B46A0, with target = msg->+4: method 0x80 of target (vtable at +0x34) with (each item's word +0) for
// the items of the list at obj->+0x48 (next at +4), then method 0x90 of target
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106EF8, HandleMessage_106EF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    setReg(ctx, 2, 0x6B0000u);
    if (g.ld32(msg) != g.ld32(0x6B46A0u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t target = g.ld32(msg + 4);
    for (uint32_t item = g.ld32(obj + 0x48); item != 0; item = g.ld32(item + 4))
    {
        const uint32_t vtable = g.ld32(target + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x80));
        const uint32_t method = g.ld32(vtable + 0x84);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {target + delta, g.ld32(item)});
    }
    const uint32_t vtable2 = g.ld32(target + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x90));
    const uint32_t method2 = g.ld32(vtable2 + 0x94);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {target + delta2});
    retVoid(ctx);
}
