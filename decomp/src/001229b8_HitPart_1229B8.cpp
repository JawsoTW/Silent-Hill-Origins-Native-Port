// 0x1229B8 HitPart_1229B8(obj): the hit h = func_1A0610 (0x1A0610)(obj + 0x320, -1); when its time h->+4 is
// between 0 and func_102530 (0x102530)(obj)'s float, the part id = func_103448 (0x103448)(obj, h->+0, -1) is looked
// up
// among the +0x25C handles at +0x21C (func_165870 (0x165870)(*0x338668, handle)), and for the first that matches the
// method +0x34/+0x2A8 (obj, handle, h) runs and its result is returned (else the count times 4).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1229B8, HitPart_1229B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t hit = call(rdram, ctx, runtime, 0x1A0610u, {obj + 0x320, 0xFFFFFFFFu});
    if (hit == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x102530u, {obj});
    ctx->f[2] = ctx->f[0];
    ctx->f[1] = g.ldf(hit + 4);
    ctx->f[0] = 0.0f;
    if (!setCC(ctx, FPU_C_OLE_S(ctx->f[0], ctx->f[1])) || !setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[2])))
    {
        ret(ctx, v0);
        return;
    }
    const uint32_t part = call(rdram, ctx, runtime, 0x103448u, {obj, g.ld32(hit), 0xFFFFFFFFu});
    uint32_t i = 0;
    for (; i < g.ld32(obj + 0x25C); i = (i + 1) & 0xFF)
    {
        const uint32_t handle = g.ld32(obj + 0x21C + 4 * i);
        if (call(rdram, ctx, runtime, 0x165870u, {g.ld32(0x338668u), handle}) != part)
            continue;
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2A8));
        const uint32_t method = g.ld32(vtable + 0x2AC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        (static_cast<void>(call(rdram, ctx, runtime, method, {obj + delta, handle, hit})), retVoid(ctx));
        return;
    }
    ret(ctx, i << 2); // the delay slot of the loop branch leaves i * 4 in v0
}
