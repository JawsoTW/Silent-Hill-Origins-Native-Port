// 0x107C40 Reset_107C40(obj): +0x18 = 1, +0x28 = 0; when +0x20 is set the same steps as SetLevel_107B70
// with 0.0f (func_276498 (0x276498) with the float +0x28 and func_250BC8 (0x250BC8) when +0x1C is set, func_1DEDE0
// (0x1DEDE0), func_1DB920 (0x1DB920) unless +4, func_1DBA18 (0x1DBA18) unless +0, func_1ED958 (0x1ED958)(obj->+0x30)
// when set); then method 0x20 of the vtable at +0x38 and func_1ED558 (0x1ED558)(obj->+0x30) when that is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107C40, Reset_107C40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x18, 1);
    g.st32(obj + 0x28, 0);
    setReg(ctx, 3, g.ld32(obj + 0x20));
    if (g.ld32(obj + 0x20) != 0)
    {
        if (g.ld32(obj + 0x1C) != 0)
        {
            ctx->f[12] = g.ldf(obj + 0x28);
            call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0x1C) + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0x1C)});
        }
        const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(obj + 0x20) + 4), g.ld32(g.ld32(r + 0xC) + 4)});
        if (g.ld32(obj + 4) == 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x1DB920u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj) == 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x1DBA18u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj + 0x30) != 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x1ED958u, {g.ld32(obj + 0x30)});
        }
    }
    const uint32_t vtable = g.ld32(obj + 0x38);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x20));
    const uint32_t method = g.ld32(vtable + 0x24);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    if (g.ld32(obj + 0x30) != 0)
        call(rdram, ctx, runtime, 0x1ED558u, {g.ld32(obj + 0x30)});
    retVoid(ctx);
}
