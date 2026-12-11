// 0x1AA7F0 SetPathPlane_1AA7F0(obj, t): clamps t to 0.001 .. 0.999, takes the point and direction at t on the path
// +0x1C (0x2859C0(path, 10, point, dir)), flattens the direction (y = 0) and normalizes it (0x24EA20), flips it when
// +0x2C is negative, and stores the plane: direction at +0x30 and +0xB0, point at +0xA0, distance -(dir . point) at
// +0xC0 and t at +0xD0. Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// The vectors pass through stack temporaries on the way, as the game does.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AA7F0, SetPathPlane_1AA7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    float t = ctx->f[12];
    Frame f(ctx, 0xB0);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x80u), q[0]);
        g.st64(f.at(0x88u), q[1]);
        g.st64(f.at(0x70u), q[2]);
        g.st64(f.at(0x78u), q[3]);
        g.st64(f.at(0x60u), reg64(ctx, 31));
        g.stf(f.at(0x98u), ctx->f[21]);
        g.stf(f.at(0x90u), ctx->f[20]);
        g.stf(f.at(0xA0u), ctx->f[22]);
    }
    if (setCC(ctx, FPU_C_LE_S(t, 0.0f)))
        t = asFloat(0x3A83126Fu); // 0.001
    if (setCC(ctx, FPU_C_LE_S(1.0f, t)))
        t = asFloat(0x3F7FBE77u); // 0.999
    const uint32_t point = f.at(0), dir = f.at(0x10u);
    ctx->f[12] = t;
    call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(obj + 0x1Cu), 10, point, dir});
    g.stf(dir + 4u, 0.0f);
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const float sign = setCC(ctx, FPU_C_LT_S(g.ldf(obj + 0x2Cu), 0.0f)) ? -1.0f : 1.0f;
    for (uint32_t k = 0; k < 3; ++k)
        g.stf(dir + k * 4u, FPU_MUL_S(g.ldf(dir + k * 4u), sign));
    auto copy3 = [&](uint32_t to, uint32_t from) { for (uint32_t k = 0; k < 12; k += 4) g.st32(to + k, g.ld32(from + k)); };
    copy3(f.at(0x20u), dir);
    copy3(obj + 0x30u, f.at(0x20u));
    copy3(f.at(0x20u), point);
    copy3(obj + 0xA0u, f.at(0x20u));
    copy3(f.at(0x20u), dir);
    copy3(f.at(0x50u), point);
    copy3(f.at(0x30u), f.at(0x20u));
    const float dot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(f.at(0x20u)), g.ldf(f.at(0x50u))),
                                          FPU_MUL_S(g.ldf(f.at(0x24u)), g.ldf(f.at(0x54u)))),
                                FPU_MUL_S(g.ldf(f.at(0x28u)), g.ldf(f.at(0x58u))));
    const float distance = -dot;
    g.stf(f.at(0x40u), distance);
    copy3(obj + 0xB0u, f.at(0x30u));
    g.stf(obj + 0xD0u, t);
    g.stf(obj + 0xC0u, distance);
    ctx->f[0] = distance;
    ret(ctx, 1);
}
