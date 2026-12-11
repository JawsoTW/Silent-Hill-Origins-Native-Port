// 0x1CB670 UpdateWaves5_26C590(obj, dt f12): for the 5 waves (0x1C bytes each from obj+0x350) whose amplitude
// (int, obj+0x274 + 4k) is above 0: both phases (+0, +4) advance by dt and go back to 0 past their period (+0x10,
// +0x14); value (+0x18) = (w(phase1 * freq1 (+8)) + w(phase2 * freq2 (+0xC))) * amplitude / 100 * 3, with
// w(t) = 0x26C590(2 * t * 3.14200) (0x40491687).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1CB670, UpdateWaves5_26C590, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kAmps = 0x274, kWaves = 0x350, kWaveSize = 0x1C;
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const float k = asFloat(0x40491687u);
    auto advance = [&](uint32_t phase, uint32_t period) {
        const float p = FPU_ADD_S(g.ldf(phase), dt);
        g.stf(phase, p);
        const float per = g.ldf(period);
        ctx->f[1] = p;
        ctx->f[0] = per;
        if (FPU_C_OLT_S(per, p))
            g.st32(phase, 0);
    };
    for (uint32_t w = 0; w < 5; ++w)
    {
        const uint32_t amp = obj + kAmps + w * 4u, wave = obj + kWaves + w * kWaveSize;
        setReg(ctx, 2, obj + kWaves);
        if (static_cast<int32_t>(g.ld32(amp)) <= 0)
            continue;
        advance(wave, wave + 0x10u);
        const float t1 = FPU_MUL_S(FPU_ADD_S(FPU_MUL_S(g.ldf(wave), g.ldf(wave + 8u)), FPU_MUL_S(g.ldf(wave), g.ldf(wave + 8u))), k);
        ctx->f[0] = g.ldf(wave + 8u);
        ctx->f[12] = t1;
        setReg(ctx, 4, wave);
        setReg(ctx, 2, obj + w * kWaveSize);
        call(rdram, ctx, runtime, 0x26C590u);
        const float s1 = ctx->f[0];
        advance(wave + 4u, wave + 0x14u);
        const float t2 = FPU_MUL_S(FPU_ADD_S(FPU_MUL_S(g.ldf(wave + 4u), g.ldf(wave + 0xCu)), FPU_MUL_S(g.ldf(wave + 4u), g.ldf(wave + 0xCu))), k);
        ctx->f[0] = g.ldf(wave + 0xCu);
        ctx->f[12] = t2;
        setReg(ctx, 4, wave + 4u);
        setReg(ctx, 3, obj + w * kWaveSize);
        setReg(ctx, 2, obj + w * kWaveSize);
        call(rdram, ctx, runtime, 0x26C590u);
        const float a = FPU_MUL_S(FPU_DIV_S(static_cast<float>(static_cast<int32_t>(g.ld32(amp))), 100.0f), 3.0f);
        const float v = FPU_MUL_S(FPU_ADD_S(s1, ctx->f[0]), a);
        ctx->f[0] = v;
        ctx->f[1] = a;
        ctx->f[2] = 100.0f;
        ctx->f[3] = 3.0f;
        setReg(ctx, 2, obj + w * kWaveSize);
        g.stf(wave + 0x18u, v);
    }
    setReg(ctx, 2, 0);
    retVoid(ctx);
}
