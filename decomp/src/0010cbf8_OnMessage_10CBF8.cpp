// 0x10CBF8 OnMessage_10CBF8(obj, msg): the sound manager's messages: *0x6F8880 / *0x6F8898 count +0x13F4, run
// func_2DC608 (0x2DC608), with +8 set func_2736B8 (0x2736B8) and func_10DB38 (0x10DB38)(obj, type is *0x6F8898, f12 =
// msg->+4->+8), and with +0xC set func_10D1D8 (0x10D1D8)(obj, f12); *0x6B4328 pauses (func_10CF80 (0x10CF80)(obj, 1),
// *0x3382EC = 1, func_2E9D80 (0x2E9D80)(+0x1244, 3) when func_10E8E0 (0x10E8E0) says yes); *0x6B4330 resumes
// (func_10E6C0 (0x10E6C0)(obj, 1), *0x3382EC = 0, func_2E9D80(+0x1244, 2) and func_2E9C60 (0x2E9C60)(+0x1244, 0));
// *0x6B4338 / 48 run func_10D0A8 (0x10D0A8)(obj, 0 / 1), *0x6B4340 / 50 func_10E760 (0x10E760)(obj, 0 / 1), *0x6B4358
// func_10CE40 (0x10CE40)(obj, f12 = 0); *0x6BF8B8 sets +0x13F0 = 1, *0x6BF8C0 clears it and sets +0xC = 1. Returns
// what
// the code leaves in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10CBF8, OnMessage_10CBF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t type = g.ld32(msg);
    if (type == g.ld32(0x6F8880u) || type == g.ld32(0x6F8898u))
    {
        const uint32_t count = g.ld32(obj + 0x13F4) + 1;
        const uint32_t data = g.ld32(msg + 4);
        g.st32(obj + 0x13F4, count);
        call(rdram, ctx, runtime, 0x2DC608u);
        if (g.ld32(obj + 0x8) != 0)
        {
            call(rdram, ctx, runtime, 0x2736B8u);
            ctx->f[12] = g.ldf(data + 8);
            const uint32_t frameMsg = g.ld32(msg) == g.ld32(0x6F8898u) ? 1u : 0u;
            call(rdram, ctx, runtime, 0x10DB38u, {obj, frameMsg});
        }
        if (g.ld32(obj + 0xC) == 0)
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[12] = g.ldf(data + 8);
        (static_cast<void>(call(rdram, ctx, runtime, 0x10D1D8u, {obj})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4328u))
    {
        call(rdram, ctx, runtime, 0x10CF80u, {obj, 1});
        g.st32(0x3382ECu, 1);
        const uint32_t on = call(rdram, ctx, runtime, 0x10E8E0u, {obj});
        if (on == 0 || g.ld32(obj + 0x1244) == 0)
        {
            ret(ctx, on);
            return;
        }
        (static_cast<void>(call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x1244), 3})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4330u))
    {
        call(rdram, ctx, runtime, 0x10E6C0u, {obj, 1});
        g.st32(0x3382ECu, 0);
        const uint32_t on = call(rdram, ctx, runtime, 0x10E8E0u, {obj});
        const uint32_t stream = g.ld32(obj + 0x1244);
        if (on == 0 || stream == 0)
        {
            ret(ctx, on);
            return;
        }
        call(rdram, ctx, runtime, 0x2E9D80u, {stream, 2});
        (static_cast<void>(call(rdram, ctx, runtime, 0x2E9C60u, {stream, 0})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4338u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x10D0A8u, {obj, 0})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4340u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x10E760u, {obj, 0})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4348u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x10D0A8u, {obj, 1})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4350u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x10E760u, {obj, 1})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4358u))
    {
        ctx->f[12] = 0.0f;
        (static_cast<void>(call(rdram, ctx, runtime, 0x10CE40u, {obj})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6BF8B8u))
    {
        g.st32(obj + 0x13F0, 1);
        ret(ctx, 1);
        return;
    }
    if (g.ld32(msg) != g.ld32(0x6BF8C0u))
    {
        ret(ctx, 0x6C0000u);
        return;
    }
    uint32_t v0 = g.ld32(obj + 0xC);
    g.st32(obj + 0x13F0, 0);
    if (v0 == 0)
    {
        v0 = 1;
        g.st32(obj + 0xC, 1);
    }
    ret(ctx, v0);
}
