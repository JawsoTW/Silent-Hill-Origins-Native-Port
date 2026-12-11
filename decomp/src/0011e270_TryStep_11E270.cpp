// 0x11E270 TryStep_11E270(cam, from, fallback, to, f12, f13): tries to move the camera along the flat direction
// from from to to. Unless Call24B670x2_11E0F0 (0x11E0F0) on its point +0xE0 says no (0 is returned), the flat
// direction
// (+0x100; fallback when under 0.0001 long) is normalised, its side (up x it, normalised) is kept with the point at
// 0x6B45A0 / 0x6B45B0, and StepAlongIfOver_11EBC0 (0x11EBC0) is tried along the side, then (with 0x6B45A0 the other
// way)
// along the other side. Returns 1 when a step was taken, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11E270, TryStep_11E270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), from = arg(ctx, 1), fallback = arg(ctx, 2), to = arg(ctx, 3);
    const float a = ctx->f[12], b = ctx->f[13];
    const Frame frame(ctx, 0xB0);
    const uint32_t side = frame.at(0), up = frame.at(0x10), step = frame.at(0x20), flip = frame.at(0x30);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    if (call(rdram, ctx, runtime, 0x11E0F0u, {cam, cam + 0xE0}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t dir = cam + 0x100;
    g.stf(up + 8, FPU_SUB_S(g.ldf(to + 8), g.ldf(from + 8)));
    g.stf(up + 0, FPU_SUB_S(g.ldf(to + 0), g.ldf(from + 0)));
    g.stf(up + 4, FPU_SUB_S(g.ldf(to + 4), g.ldf(from + 4)));
    copy3(side, up);
    copy3(dir, side);
    g.st32(dir + 4, 0);
    const float dx = g.ldf(dir), dy = g.ldf(dir + 4), dz = g.ldf(dir + 8);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    if (setCC(ctx, FPU_C_LT_S(len2, asFloat(0x38D1B717u)))) // 0.0001
    {
        copy3(dir, fallback);
        g.st32(dir + 4, 0);
    }
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
    float k = ctx->f[1];
    if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
        k = FPU_DIV_S(1.0f, ctx->f[1]);
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
    // side = up x dir, with up (0, 1, 0)
    const float one = 1.0f;
    g.stf(up + 4, one);
    g.st32(up + 0, 0);
    g.st32(up + 8, 0);
    const float ux = g.ldf(up + 0), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
    const float nx = g.ldf(dir + 0), ny = g.ldf(dir + 4), nz = g.ldf(dir + 8);
    g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(uy, nz), FPU_MUL_S(ny, uz)));
    g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ux, ny), FPU_MUL_S(uy, nx)));
    g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(nx, uz), FPU_MUL_S(ux, nz)));
    call(rdram, ctx, runtime, 0x1190B0u, {side, side});
    ctx->f[0] = FPU_SQRT_S(ctx->f[0]);
    float k2 = ctx->f[0];
    if (setCC(ctx, FPU_C_LT_S(uz, ctx->f[0])))
        k2 = FPU_DIV_S(one, ctx->f[0]);
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(side + c, FPU_MUL_S(g.ldf(side + c), k2));
    copy3(0x6B45B0u, cam + 0xE0);
    copy3(0x6B45A0u, side);
    copy3(step, side);
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(side + 4)) << 32 | g.ld32(side));
    setReg(ctx, 7, g.ld32(side + 8));
    ctx->f[12] = a;
    ctx->f[13] = b;
    const uint32_t first = call(rdram, ctx, runtime, 0x11EBC0u, {cam, step});
    ctx->f[0] = g.ldf(side);
    if (first != 0)
    {
        ret(ctx, 1);
        return;
    }
    // the other side
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(flip + c, FPU_NEG_S(g.ldf(side + c)));
    copy3(step, flip);
    copy3(0x6B45A0u, step);
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(flip + c, FPU_NEG_S(g.ldf(side + c)));
    copy3(step, flip);
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(flip + 4)) << 32 | g.ld32(flip));
    setReg(ctx, 7, g.ld32(flip + 8));
    ctx->f[12] = a;
    ctx->f[13] = b;
    ret(ctx, call(rdram, ctx, runtime, 0x11EBC0u, {cam, step}) != 0 ? 1u : 0u);
}
