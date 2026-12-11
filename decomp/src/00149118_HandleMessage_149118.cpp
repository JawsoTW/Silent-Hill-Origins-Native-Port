// 0x149118 HandleMessage_149118(obj, msg): the base handler func_147A10 (0x147A10)(obj, msg); then the
// message obj->+0xE8 -> func_1491E0 (0x1491E0)(obj) in state +0x180 = 0 or func_149368 (0x149368)(obj) in state 3; in
// states 1 and 2: the message obj->+0xF0 -> func_149330 (0x149330)(obj), the one at *0x6F8880 -> method 0x80 of obj's
// vtable at +0x34 with the float at msg->+4->+8
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149118, HandleMessage_149118, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x147A10u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    const uint32_t state = g.ld32(obj + 0x180);
    if (id == g.ld32(obj + 0xE8))
    {
        setReg(ctx, 2, 3);
        if (state == 0)
            call(rdram, ctx, runtime, 0x1491E0u, {obj});
        else if (state == 3)
            call(rdram, ctx, runtime, 0x149368u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, state - 1 < 2 ? 1 : 0);
    if (state - 1 >= 2)
    {
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0xF0))
    {
        call(rdram, ctx, runtime, 0x149330u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id != g.ld32(0x6F8880u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x80));
    const uint32_t method = g.ld32(vtable + 0x84);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, g.ld32(msg + 4));
    ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
    call(rdram, ctx, runtime, method, {obj + delta, method});
    retVoid(ctx);
}
