// 0x1CB7C0 SetCrowdVolume_1CB7C0(obj): n = the sum of the five counts +0x274 .. +0x284. With n above 0 it starts
// the sound *(obj +0x264) once (0x174FA0, +0x290 = 1) and sets its volume 0x175018(sound, f12 = clamp(n / 500 *
// 0.5 + 0.5, 0.5, 1)) and pitch 0x175040(sound, f12 = clamp(n / 500 * 0.75 + 0.25, 0.25, 1)). Returns +0x284 when n
// is 0 or less. The function list runs this entry on into the next functions; only this first function is
// written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1CB7C0, SetCrowdVolume_1CB7C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x40);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0u), reg64(ctx, 31));
        g.stf(f.at(0x30u), ctx->f[20]);
    }
    int32_t n = 0;
    for (uint32_t k = 0; k < 5; ++k)
        n += static_cast<int32_t>(g.ld32(obj + 0x274u + k * 4u));
    if (n <= 0)
    {
        ret(ctx, g.ld32(obj + 0x284u));
        return;
    }
    if (g.ld32(obj + 0x290u) == 0)
    {
        g.st32(obj + 0x290u, 1);
        call(rdram, ctx, runtime, 0x174FA0u, {g.ld32(obj + 0x264u)});
    }
    const float count = static_cast<float>(n);
    auto clamp = [&](float v, float lo)
    {
        if (setCC(ctx, FPU_C_LE_S(v, lo)))
            return lo;
        if (!setCC(ctx, FPU_C_LE_S(1.0f, v)))
            return v;
        return 1.0f;
    };
    const float volume = clamp(FPU_ADD_S(FPU_MUL_S(FPU_DIV_S(FPU_SUB_S(count, 0.0f), 500.0f), 0.5f), 0.5f), 0.5f);
    const float pitch = clamp(FPU_ADD_S(FPU_MUL_S(FPU_DIV_S(FPU_SUB_S(count, 0.0f), 500.0f), 0.75f), 0.25f), 0.25f);
    ctx->f[12] = volume;
    call(rdram, ctx, runtime, 0x175018u, {g.ld32(obj + 0x264u)});
    ctx->f[12] = pitch;
    call(rdram, ctx, runtime, 0x175040u, {g.ld32(obj + 0x264u)});
    retVoid(ctx);
}
