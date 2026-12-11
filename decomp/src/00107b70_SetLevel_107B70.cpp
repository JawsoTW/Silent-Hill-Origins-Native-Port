// 0x107B70 SetLevel_107B70(obj, f): obj->+0x28 = f; when obj->+0x20 is set: func_276498 (0x276498)(obj->+0x1C->
// +0x20) with f and func_250BC8 (0x250BC8)(obj->+0x1C) when +0x1C is set, func_1DEDE0 (0x1DEDE0)(obj->+0x20->+4,
// func_1D8030 (0x1D8030)()->+0xC->+4), func_1DB920 (0x1DB920)(obj->+0x20) with f unless +4 is set, func_1DBA18
// (0x1DBA18)(obj->+0x20) with f unless +0 is set, func_1ED958 (0x1ED958)(obj->+0x30) with f when that is set; returns
// the float at +0x28
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107B70, SetLevel_107B70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float f = ctx->f[12];
    g.stf(obj + 0x28, f);
    setReg(ctx, 2, g.ld32(obj + 0x20));
    if (g.ld32(obj + 0x20) != 0)
    {
        if (g.ld32(obj + 0x1C) != 0)
        {
            ctx->f[12] = f;
            call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0x1C) + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0x1C)});
        }
        const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(obj + 0x20) + 4), g.ld32(g.ld32(r + 0xC) + 4)});
        if (g.ld32(obj + 4) == 0)
        {
            ctx->f[12] = f;
            call(rdram, ctx, runtime, 0x1DB920u, {g.ld32(obj + 0x20)});
        }
        setReg(ctx, 2, g.ld32(obj));
        if (g.ld32(obj) == 0)
        {
            ctx->f[12] = f;
            call(rdram, ctx, runtime, 0x1DBA18u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj + 0x30) != 0)
        {
            ctx->f[12] = f;
            call(rdram, ctx, runtime, 0x1ED958u, {g.ld32(obj + 0x30)});
        }
    }
    ctx->f[0] = g.ldf(obj + 0x28);
    retVoid(ctx);
}
