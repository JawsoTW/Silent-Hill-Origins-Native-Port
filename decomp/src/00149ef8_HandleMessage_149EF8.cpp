// 0x149EF8 HandleMessage_149EF8(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg); the message
// *0x6BEEA0 aimed at obj->+0x74 (msg->+4->+0): a position on the stack (func_13C3F8 (0x13C3F8)(obj, buf)) sent with
// the sound *0x6BEEA8 ({handle, buf} to func_1FF460 (0x1FF460) unless the handle is the "none" handle *0x701A70 or
// its
// word +0 is 0); the message obj->+0x44 when +0x6C is set: func_14A140 (0x14A140)(obj), +0x68 = 1 and, when +0x64 is
// set, the member +0x44 unregistered (func_1FEC30 (0x1FEC30)(obj + 0x38, it), func_1FEB08 (0x1FEB08)); the message
// obj->+0x4C sets +0x6C = 1, obj->+0x54 sets it to 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149EF8, HandleMessage_149EF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6BEEA0u))
    {
        setReg(ctx, 2, g.ld32(msg + 4));
        if (g.ld32(obj + 0x74) != g.ld32(g.ld32(msg + 4)))
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x13C3F8u, {obj, frame.at(0)});
        const uint32_t handle = g.ld32(0x6BEEA8u);
        setReg(ctx, 2, 0x6C0000u); // the lui of the handle's address
        if (handle == g.ld32(0x701A70u))
        {
            retVoid(ctx);
            return;
        }
        setReg(ctx, 2, frame.at(0x40));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0x40), handle);
            g.st32(frame.at(0x44), frame.at(0));
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x40)});
        }
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x44))
    {
        setReg(ctx, 2, g.ld32(obj + 0x6C));
        if (g.ld32(obj + 0x6C) == 0)
        {
            retVoid(ctx);
            return;
        }
        call(rdram, ctx, runtime, 0x14A140u, {obj});
        g.st32(obj + 0x68, 1);
        setReg(ctx, 2, 1);
        if (g.ld32(obj + 0x64) != 0)
        {
            call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
            call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
        }
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x4C))
    {
        g.st32(obj + 0x6C, 1);
        setReg(ctx, 2, 1);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x54));
    if (id == g.ld32(obj + 0x54))
        g.st32(obj + 0x6C, 0);
    retVoid(ctx);
}
