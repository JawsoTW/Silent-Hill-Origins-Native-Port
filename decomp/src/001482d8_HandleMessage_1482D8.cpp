// 0x1482D8 HandleMessage_1482D8(obj, msg): the base handler func_147A10 (0x147A10)(obj, msg); then while
// obj->+0xD8 is 0: the message obj->+0xF8 -> func_148398 (0x148398)(obj) when +0x128 is 0, else func_1484A8
// (0x1484A8)(obj); once +0xD8 is set: the message obj->+0x100 -> func_148470 (0x148470)(obj), the one at *0x6F8880 ->
// method 0x80 of obj's vtable at +0x34 with the float at msg->+4->+8
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1482D8, HandleMessage_1482D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x147A10u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (g.ld32(obj + 0xD8) == 0)
    {
        setReg(ctx, 2, g.ld32(obj + 0xF8));
        if (id != g.ld32(obj + 0xF8))
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, g.ld32(obj + 0x128) == 0 ? 0x148398u : 0x1484A8u, {obj});
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x100))
    {
        call(rdram, ctx, runtime, 0x148470u, {obj});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id != g.ld32(0x6F8880u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vt = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vt + 0x80));
    const uint32_t method = g.ld32(vt + 0x84);
    setReg(ctx, 2, vt);
    ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
    call(rdram, ctx, runtime, method, {obj + delta, method});
    retVoid(ctx);
}
