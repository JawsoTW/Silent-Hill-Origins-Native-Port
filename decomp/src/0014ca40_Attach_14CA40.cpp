// 0x14CA40 Attach_14CA40(obj, part, on): for part->+0 set, a = func_25E7D8 (0x25E7D8)(it) != 0: with on set
// and not yet attached: func_17BA40 (0x17BA40)(*0x33870C, part->+0, (*0x33870C)->+0xC), func_1058A0 (0x1058A0)
// (part->+0xC, 1) when set, the sound {*0x6B4778, part->+0} sent (func_1FF460 (0x1FF460)), and obj->+0x150 = 0;
// with on 0 and attached: func_17BA68 (0x17BA68)(*0x33870C, part->+0), func_1058A0(part->+0xC, 0) when set, the
// sound {*0x6B4780, part->+0} sent; each send skipped when the handle is the "none" handle *0x701A70 or its word +0
// is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14CA40, Attach_14CA40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), part = arg(ctx, 1), on = arg(ctx, 2);
    const Frame frame(ctx, 0x50);
    if (g.ld32(part) == 0)
    {
        retVoid(ctx);
        return;
    }
    const bool attached = call(rdram, ctx, runtime, 0x25E7D8u, {g.ld32(part)}) != 0;
    setReg(ctx, 2, attached ? 1u : 0u);
    if (on != 0 ? attached : !attached)
    {
        if (on == 0)
            setReg(ctx, 2, 0x340000u);
        retVoid(ctx);
        return;
    }
    const uint32_t player = g.ld32(0x33870Cu);
    if (on != 0)
        call(rdram, ctx, runtime, 0x17BA40u, {player, g.ld32(part), g.ld32(player + 0xC)});
    else
        call(rdram, ctx, runtime, 0x17BA68u, {player, g.ld32(part)});
    if (g.ld32(part + 0xC) != 0)
        call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(part + 0xC), on != 0 ? 1u : 0u});
    setReg(ctx, 2, 0x6B0000u);
    const uint32_t handle = g.ld32(on != 0 ? 0x6B4778u : 0x6B4780u);
    const uint32_t item = g.ld32(part);
    setReg(ctx, 4, g.ld32(0x701A70u));
    setReg(ctx, 5, item);
    setReg(ctx, 6, handle);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        setReg(ctx, 4, frame.at(0));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), item);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), item, handle});
        }
    }
    if (on != 0)
        g.st32(obj + 0x150, 0);
    retVoid(ctx);
}
