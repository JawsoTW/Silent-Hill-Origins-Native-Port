// 0x140768 HandleMessage_140768(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg); then method
// 0x40 of obj's vtable at +0x34 with (1) for the message obj->+0x54, (0) for obj->+0x5C, and for obj->+0x64 (0) when
// obj->+0x50 is set, else (1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140768, HandleMessage_140768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    uint32_t on;
    if (id == g.ld32(obj + 0x54))
        on = 1;
    else if (id == g.ld32(obj + 0x5C))
        on = 0;
    else if (id == g.ld32(obj + 0x64))
        on = g.ld32(obj + 0x50) != 0 ? 0u : 1u;
    else
    {
        ret(ctx, g.ld32(obj + 0x64));
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, on});
    retVoid(ctx);
}
