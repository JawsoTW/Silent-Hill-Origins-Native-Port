// 0x152B60 Setup_152B60(obj): registers 0x6F8880, 0x6F8898 (with 0x8000) and 0x6F8918 (with 1) on the list +0x38
// (Call1FECD8IfNot701A70 0x1FF260), lays the panel out (+0xB4 = 340, +0xAC = 86 or 43 when 0x33830C->+0x198 is set,
// +0xB8 = +0xA8 * 14 * Const1_75 (0x216F08), +0xB0 = 416 - +0xB8), +0x68 = GetCurrent702D34 (0x216EA0)(0),
// Refresh_153998 (0x153998)(obj); with +0xA4 set hashes the names 0x3385CC / 0x3385D0 into 0x3385EC / 0x3385F0
// (HashNameNoCase_1F36B8 0x1F3648 with 0). Ends with +0x6C = +0x7C and returns it.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x152B60, Setup_152B60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FF260u, {list, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {list, 0x6F8898u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {list, 0x6F8918u, 0, 1});
    call(rdram, ctx, runtime, 0x216F08u);
    const float scale = ctx->f[0];
    const float width = mul_s(mul_s(cvtsw(static_cast<int32_t>(g.ld32(obj + 0xA8))), 14.0f), scale);
    ctx->f[5] = 14.0f;
    ctx->f[4] = 340.0f;
    ctx->f[2] = 86.0f;
    ctx->f[1] = width;
    ctx->f[3] = sub_s(416.0f, width);
    g.stf(obj + 0xB4, 340.0f);
    g.stf(obj + 0xAC, 86.0f);
    g.stf(obj + 0xB8, width);
    g.stf(obj + 0xB0, ctx->f[3]);
    setReg(ctx, 4, 0x340000u);
    const uint32_t config = g.ld32(0x33830Cu);
    setReg(ctx, 2, config);
    if (g.ld32(config + 0x198) != 0)
    {
        ctx->f[0] = 43.0f;
        g.stf(obj + 0xAC, 43.0f);
    }
    g.st32(obj + 0x68, call(rdram, ctx, runtime, 0x216EA0u, {0}));
    call(rdram, ctx, runtime, 0x153998u, {obj});
    if (g.ld32(obj + 0xA4) != 0)
    {
        const uint32_t first = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x3385CCu), 0});
        const uint32_t name = g.ld32(0x3385D0u);
        g.st32(0x3385ECu, first);
        setReg(ctx, 6, 0x340000u);
        g.st32(0x3385F0u, call(rdram, ctx, runtime, 0x1F3648u, {name, 0}));
    }
    const uint32_t value = g.ld32(obj + 0x7C);
    g.st32(obj + 0x6C, value);
    ret(ctx, value);
}
