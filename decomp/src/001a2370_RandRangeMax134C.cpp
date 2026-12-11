// 0x1A2370 RandRangeMax134C(obj, lo f12, hi f13): x = lo + rand() * 2^-31 * (hi - lo), at least 0;
// obj+0x134C = max(obj+0x134C, x), also returned in f0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A2370, RandRangeMax134C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const float lo = ctx->f[12], hi = ctx->f[13];
    call(rdram, ctx, runtime, 0x316030u);
    float k;
    {
        const uint32_t bits = 0x30000000u;
        std::memcpy(&k, &bits, 4);
    }
    float r = static_cast<float>(static_cast<int32_t>(reg(ctx, 2)));
    const float d = FPU_SUB_S(hi, lo);
    r = FPU_MUL_S(r, k);
    r = FPU_MUL_S(r, d);
    float x = FPU_ADD_S(lo, r);
    ctx->f[2] = 0.0f;
    if (FPU_C_OLT_S(x, 0.0f))
        x = ctx->f[2];
    const float cur = g.ldf(o + 0x134Cu);
    ctx->f[1] = cur;
    const float m = FPU_C_OLT_S(x, cur) ? cur : x;
    ctx->f[0] = m;
    g.stf(o + 0x134Cu, m);
    retVoid(ctx);
}
