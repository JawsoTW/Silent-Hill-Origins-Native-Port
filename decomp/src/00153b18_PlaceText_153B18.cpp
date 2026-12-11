// 0x153B18 PlaceText_153B18(obj): when +0xA4 is set, measures the text 0x3385EC of the font obj->+0x68 at size 14
// (Call2175B8Then215DD8 (0x2174A8), width in f0) and draws it right-aligned at (256 - width - 30, 423) with the colour
// 0x3385D8 (0x3385E0 when +0x9C is 0), then the text 0x3385F0 at (286, 423) with the other colour (func_2172B0
// (0x2172B0)(font, text, &pos, colour), size 14 in f12).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x153B18, PlaceText_153B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t pos = frame.at(0);
    if (g.ld32(obj + 0xA4) == 0)
        return ret(ctx, 0u);
    const float size = 14.0f;
    ctx->f[13] = 0.0f;
    ctx->f[12] = size;
    call(rdram, ctx, runtime, 0x2174A8u, {g.ld32(obj + 0x68), g.ld32(0x3385ECu)});
    const float width = ctx->f[0];
    call(rdram, ctx, runtime, 0x3124F4u, {pos, 0, 8});
    const float x = sub_s(sub_s(256.0f, width), 30.0f);
    ctx->f[0] = 30.0f;
    ctx->f[1] = 423.0f;
    g.stf(pos + 4, 423.0f);
    g.stf(pos, x);
    const bool off = g.ld32(obj + 0x9C) == 0;
    const uint32_t first = off ? 0x3385E0u : 0x3385D8u, second = off ? 0x3385D8u : 0x3385E0u;
    ctx->f[12] = size;
    call(rdram, ctx, runtime, 0x2172B0u, {g.ld32(obj + 0x68), g.ld32(0x3385ECu), pos, first});
    ctx->f[0] = 286.0f;
    setReg(ctx, 2, 0x340000u);
    g.stf(pos, 286.0f);
    ctx->f[12] = size;
    call(rdram, ctx, runtime, 0x2172B0u, {g.ld32(obj + 0x68), g.ld32(0x3385F0u), pos, second});
    retVoid(ctx);
}
