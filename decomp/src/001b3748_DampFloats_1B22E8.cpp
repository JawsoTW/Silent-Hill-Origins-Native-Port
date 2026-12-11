// 0x1B3748 DampFloats_1B22E8(a, b): *a *= (0x1B22E8(a, b) ? 0.5626 : 0.7507) (constants 0x3F100901 / 0x3F40300C),
// then *b *= 0.875.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B3748, DampFloats_1B22E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1B22E8u);
    const uint32_t k = reg64(ctx, 2) != 0 ? 0x3F100901u : 0x3F40300Cu;
    float kf;
    std::memcpy(&kf, &k, 4);
    g.stf(a, FPU_MUL_S(g.ldf(a), kf));
    const float y = FPU_MUL_S(g.ldf(b), 0.875f);
    ctx->f[0] = y;
    ctx->f[1] = 0.875f;
    g.stf(b, y);
    retVoid(ctx);
}
