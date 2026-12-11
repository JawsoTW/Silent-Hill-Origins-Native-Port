// 0x141968 HandleMessage_141968(obj, msg): the base handler func_140768 (0x140768)(obj, msg); the message
// obj->+0x6C carries a matrix (msg->+4, 64 bytes) that goes to obj->+0x40 + 0x10, is turned by func_24BCD0
// (0x24BCD0)(it,
// obj + 0x8C, 1) and is copied on to the frame +0x44->+4 (+0x10), which func_2264B8 (0x2264B8) updates; *0x6B46A0 and
// *0x6BF880 give func_141F80 (0x141F80)(obj); *0x6B4500 gives func_142048 (0x142048)(obj) when msg->+4->+0x2C is 0;
// *0x6B4508 gives func_141F80(obj) when +0x98 is set
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141968, HandleMessage_141968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x140768u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x6C))
    {
        const uint32_t from = g.ld32(msg + 4), model = g.ld32(obj + 0x40);
        for (uint32_t i = 0; i < 0x40; i += 8)
            g.stu64(model + 0x10 + i, g.ldu64(from + i));
        for (int k = 0; k < 4; ++k) // a3, t0-t2 still hold the last words copied
            setReg64(ctx, 7 + k, g.ldu64(from + 0x20 + 8 * k));
        call(rdram, ctx, runtime, 0x24BCD0u, {model + 0x10, obj + 0x8C, 1});
        const uint32_t frameObj = g.ld32(g.ld32(obj + 0x44) + 4), src = g.ld32(obj + 0x40);
        for (uint32_t i = 0; i < 0x40; i += 8)
            g.stu64(frameObj + 0x10 + i, g.ldu64(src + 0x10 + i));
        setReg(ctx, 5, src);
        for (int k = 0; k < 3; ++k) // a2, a3, t0 likewise
            setReg64(ctx, 6 + k, g.ldu64(src + 0x38 + 8 * k));
        (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {frameObj})), retVoid(ctx));
        return;
    }
    if (id == g.ld32(0x6B46A0u) || id == g.ld32(0x6BF880u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x141F80u, {obj})), retVoid(ctx));
        return;
    }
    if (id == g.ld32(0x6B4500u))
    {
        if (g.ld32(g.ld32(msg + 4) + 0x2C) != 0)
        {
            ret(ctx, g.ld32(msg + 4) /* v0 is left as msg->+4 */);
            return;
        }
        (static_cast<void>(call(rdram, ctx, runtime, 0x142048u, {obj})), retVoid(ctx));
        return;
    }
    if (id != g.ld32(0x6B4508u))
    {
        ret(ctx, 0x6B0000u); // the lui of the message's address
        return;
    }
    if (g.ld32(obj + 0x98) == 0)
    {
        ret(ctx, 0);
        return;
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x141F80u, {obj})), retVoid(ctx));
}
