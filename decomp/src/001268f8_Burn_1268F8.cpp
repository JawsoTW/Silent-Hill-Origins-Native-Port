// 0x1268F8 Burn_1268F8(obj, f12): unless +0xF64 is set, while the float +0xBDC is above 0 it loses f12 times
// +0xF60 (that step goes to +0xBE0); when it reaches 0 or less it is set to 0 and, with the halfword +0xBF6 above 0,
// the
// message +0xBF0 (obj) is sent (func_1FF460 (0x1FF460)); otherwise, with +0xC98 set, func_140FF8 (0x140FF8)(+0xF6C,
// f12 =
// 0.1) when +0xF6C is set. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1268F8, Burn_1268F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t msg = frame.at(0);
    const uint32_t off = g.ld32(obj + 0xF64);
    if (off != 0)
    {
        ret(ctx, off);
        return;
    }
    ctx->f[1] = g.ldf(obj + 0xBDC);
    ctx->f[2] = 0.0f;
    if (!setCC(ctx, FPU_C_OLT_S(ctx->f[2], ctx->f[1])))
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = FPU_MUL_S(ctx->f[12], g.ldf(obj + 0xF60));
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
    g.stf(obj + 0xBE0, ctx->f[0]);
    const bool out = setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[2]));
    g.stf(obj + 0xBDC, ctx->f[1]);
    if (!out)
    {
        const uint32_t lit = g.ld32(obj + 0xC98);
        if (lit == 0 || g.ld32(obj + 0xF6C) == 0)
        {
            ret(ctx, lit);
            return;
        }
        ctx->f[12] = asFloat(0x3DCCCCCDu); // 0.1
        (static_cast<void>(call(rdram, ctx, runtime, 0x140FF8u, {g.ld32(obj + 0xF6C)})), retVoid(ctx));
        return;
    }
    const int32_t count = static_cast<int16_t>(g.ld16(obj + 0xBF6));
    g.stf(obj + 0xBDC, ctx->f[2]);
    if (count <= 0)
    {
        ret(ctx, static_cast<uint32_t>(count));
        return;
    }
    const uint32_t to = g.ld32(obj + 0xBF0);
    g.st32(msg + 4, obj);
    g.st32(msg, to);
    if (to == g.ld32(0x701A70u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    if (g.ld32(to) == 0)
    {
        ret(ctx, 0);
        return;
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {msg, to})), retVoid(ctx));
}
