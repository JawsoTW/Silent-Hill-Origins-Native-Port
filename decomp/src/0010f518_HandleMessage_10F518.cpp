// 0x10F518 HandleMessage_10F518(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg), then by the message
// id msg->+0: *0x6B4318 clears +0x54; *0x6F8880 / *0x6F8898 move the state +0x44 on (1 -> 2 with func_10F670
// (0x10F670)(obj, +0x4C, 1), 3 -> 4 with func_10FC90 (0x10FC90)(obj) and obj->+8->+0x24 = 0, both only when
// func_10FCF8 (0x10FCF8)(obj) agrees); *0x6B4370 starts it (state 1, func_10F670(obj, +0x48, 0), obj->+8->+0x24 = 1)
// unless func_317258 (0x317258)(obj->+8->+4, msg->+4) says no; *0x6BF8C0 sends a started one to state 3
// (func_10F670(obj, +0x50, 0)); *0x6B4320 does nothing
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F518, HandleMessage_10F518, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6B4318u))
    {
        g.st32(obj + 0x54, 0);
        ret(ctx, 0x6B0000u);
        return;
    }
    if (id == g.ld32(0x6B4320u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        const uint32_t state = g.ld32(obj + 0x44);
        if (state == 1)
        {
            if (call(rdram, ctx, runtime, 0x10FCF8u, {obj}) == 0)
            {
                retVoid(ctx);
                return;
            }
            call(rdram, ctx, runtime, 0x10F670u, {obj, g.ld32(obj + 0x4C), 1});
            g.st32(obj + 0x44, 2);
            ret(ctx, 2);
            return;
        }
        if (state == 3)
        {
            if (call(rdram, ctx, runtime, 0x10FCF8u, {obj}) == 0)
            {
                retVoid(ctx);
                return;
            }
            call(rdram, ctx, runtime, 0x10FC90u, {obj});
            g.st32(obj + 0x44, 4);
            g.st32(g.ld32(obj + 8) + 0x24, 0);
            ret(ctx, 4);
            return;
        }
        ret(ctx, 3);
        return;
    }
    if (id == g.ld32(0x6B4370u))
    {
        const uint32_t refused = call(rdram, ctx, runtime, 0x317258u, {g.ld32(g.ld32(obj + 8) + 4), g.ld32(msg + 4)});
        if (refused != 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x10F670u, {obj, g.ld32(obj + 0x48), 0});
        g.st32(obj + 0x44, 1);
        g.st32(g.ld32(obj + 8) + 0x24, 1);
        ret(ctx, 1);
        return;
    }
    if (id != g.ld32(0x6BF8C0u))
    {
        ret(ctx, 0x6C0000u);
        return;
    }
    if (g.ld32(obj + 0x44) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x10F670u, {obj, g.ld32(obj + 0x50), 0});
    g.st32(obj + 0x44, 3);
    ret(ctx, 3);
}
