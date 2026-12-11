// 0x14F790 OnMessage_14F790(obj, msg): by the message type: *0x6F8880 runs func_150448 (0x150448)(obj, f12 =
// msg->+4->+8); *0x6B44C8 copies the position msg->+4 (12 bytes) to +0x20 and adds 1 to the float +0x24; *0x6BEFB8
// runs
// func_14F938 (0x14F938)(obj, msg->+4); *0x6BF888 / *0x6BF890 run func_150368 (0x150368)(obj); *0x6BF880 sets the
// pool
// size +0x18 = +0x1C = 15, makes that many nodes (func_2023C0 (0x2023C0)(0x190, 2), func_14D4A8 (0x14D4A8)) pushed on
// the
// list +8 (count +0xC; +0x180 next, +0x184 back) and func_1FF260 (0x1FF260)(obj, 0x6F8880, 0, 0x8000); *0x6BF8D0 runs
// func_150318 (0x150318)(obj, msg->+4). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14F790, OnMessage_14F790, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t type = g.ld32(msg);
    if (type == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        (static_cast<void>(call(rdram, ctx, runtime, 0x150448u, {obj, msg, type})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B44C8u))
    {
        const uint32_t pos = g.ld32(msg + 4);
        ctx->f[1] = 1.0f;
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(obj + 0x20 + i, g.ld32(pos + i));
        ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x24), ctx->f[1]);
        g.stf(obj + 0x24, ctx->f[0]);
        ret(ctx, pos);
        return;
    }
    if (type == g.ld32(0x6BEFB8u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x14F938u, {obj, g.ld32(msg + 4), type})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6BF888u) || type == g.ld32(0x6BF890u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x150368u, {obj, msg, type})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6BF880u))
    {
        const uint32_t list = obj + 8;
        g.st32(list + 0x14, 0xF);
        g.st32(list + 0x10, 0xF);
        uint32_t i = 0;
        do
        {
            const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x190, 2});
            call(rdram, ctx, runtime, 0x14D4A8u, {node});
            const uint32_t head = g.ld32(list);
            g.st32(node + 0x180, 0);
            g.st32(node + 0x184, 0);
            if (head != 0)
                g.st32(head + 0x184, node);
            ++i;
            g.st32(node + 0x184, 0);
            g.st32(node + 0x180, g.ld32(list));
            g.st32(list, node);
            g.st32(list + 4, g.ld32(list + 4) + 1);
        } while (i < g.ld32(list + 0x10));
        (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8880u, 0, 0x8000})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6BF8D0u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x150318u, {obj, g.ld32(msg + 4), type})), retVoid(ctx));
        return;
    }
    ret(ctx, 0x6C0000u);
}
