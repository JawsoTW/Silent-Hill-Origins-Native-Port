// 0x1B6E38 DrawMarker_1B6E38(pos, item): 0x1B4010(pos+8); a cleared 0x100-byte buffer gets 0x1B38A8(buf, 0x69CB88, 0)
// with the quad (pos x, pos y, 40, 40, *0x730FE0, 1 / item+0x80, 0, 0, stack 1.0, 1.0), then 0x1B3FE0(buf, 4); +0x14
// = 0.0f when +0x18 is 0, and +0x18 = 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B6E38, DrawMarker_1B6E38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 0), item = arg(ctx, 1);
    Frame f(ctx, 0x170);
    call(rdram, ctx, runtime, 0x1B4010u, {g.ld32(pos + 8u)});
    const float scale = FPU_DIV_S(1.0f, g.ldf(item + 0x80u));
    const uint32_t buf = f.at(0x10u);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x100u});
    setReg(ctx, 2, 0x730000u);
    ctx->f[14] = 40.0f;
    ctx->f[12] = g.ldf(pos);
    ctx->f[13] = g.ldf(pos + 4u);
    ctx->f[18] = 0.0f;
    ctx->f[16] = g.ldf(0x730FE0u);
    ctx->f[19] = 0.0f;
    ctx->f[17] = scale;
    ctx->f[15] = 40.0f;
    g.stf(f.at(8u), 1.0f);
    g.stf(f.at(0), 1.0f);
    call(rdram, ctx, runtime, 0x1B38A8u, {buf, 0x69CB88u, 0});
    call(rdram, ctx, runtime, 0x1B3FE0u, {buf, 4});
    setReg(ctx, 2, g.ld32(pos + 0x18u));
    if (g.ld32(pos + 0x18u) == 0)
        g.stf(pos + 0x14u, 0.0f);
    g.st32(pos + 0x18u, 0);
    retVoid(ctx);
}
