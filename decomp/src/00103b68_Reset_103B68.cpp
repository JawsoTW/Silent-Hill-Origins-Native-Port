// 0x103B68 Reset_103B68(obj): func_13B928 (0x13B928)(obj); the anim a = func_107B60 (0x107B60)(obj + 0x4C) is
// started (func_1DE578 (0x1DE578)) or, when +0x104 is 0, stopped (func_1DE5A0 (0x1DE5A0)); func_13BBC0
// (0x13BBC0)(obj,
// +0xC4, +0x104) when +0xC4 is set; func_107C30 (0x107C30)(obj + 0x4C, 0 or 2) with +0x80 = 0 or 1 by +0x10C; with
// +0x108
// set: when +0x100 is set the anim is started again and func_13BBC0(obj, +0xC4, 1), then func_107C40 (0x107C40)(obj +
// 0x4C); with +0xFC set func_1FF260 (0x1FF260)(obj + 0x38, id, 0x6895A0, 0x8000) for 0x6CBCF0 and 0x6CBCF8
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103B68, Reset_103B68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t anims = obj + 0x4C;
    call(rdram, ctx, runtime, 0x13B928u, {obj});
    const uint32_t on = g.ld32(obj + 0x104);
    const uint32_t anim = call(rdram, ctx, runtime, 0x107B60u, {anims});
    if (anim != 0)
    {
        if (on != 0)
            call(rdram, ctx, runtime, 0x1DE578u, {anim});
        else
            call(rdram, ctx, runtime, 0x1DE5A0u, {anim});
    }
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    if (g.ld32(obj + 0xC4) != 0)
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), on});
    if (g.ld32(obj + 0x10C) != 0)
    {
        call(rdram, ctx, runtime, 0x107C30u, {anims, 0});
        g.st32(anims + 0x34, 0);
    }
    else
    {
        call(rdram, ctx, runtime, 0x107C30u, {anims, 2});
        g.st32(anims + 0x34, 1);
    }
    if (g.ld32(obj + 0x108) != 0)
    {
        if (g.ld32(obj + 0x100) != 0)
        {
            const uint32_t again = call(rdram, ctx, runtime, 0x107B60u, {anims});
            if (again != 0)
                call(rdram, ctx, runtime, 0x1DE578u, {again});
            setReg(ctx, 5, g.ld32(obj + 0xC4));
            if (g.ld32(obj + 0xC4) != 0)
                call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 1});
        }
        call(rdram, ctx, runtime, 0x107C40u, {anims});
    }
    setReg(ctx, 2, g.ld32(obj + 0xFC));
    if (g.ld32(obj + 0xFC) != 0)
    {
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6CBCF0u, 0x6895A0u, 0x8000});
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6CBCF8u, 0x6895A0u, 0x8000});
    }
    retVoid(ctx);
}
