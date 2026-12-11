// 0x1387D0 PickAimMotion_1387D0(obj): picks the up / down aiming motion for obj's current motion (+0x1A8). The
// current motion is found among four named motions (FindEntry60ByName_101BA0 (0x101BA0) with the names at 0x68E570,
// 0x68E5E8, 0x68E648, 0x68E6B8), each with its aim-up and aim-down motions named after it. With both found, the aim
// point
// (the target's, FollowWithinRange_188060 (0x188060), else obj's point plus its facing, GetPart30_13C3C0 (0x13C3C0))
// against obj's point 1.4 up (GetPart40Vec40_13C308 (0x13C308)) picks the motion (+0x1AAC: down when below), and the
// angle between the flat and the full direction (Acosf26CC80_26CC80 (0x26CC80), in degrees, up to 50) over 50 is the
// blend +0x1AA8. Returns 1, or 0 when no motion matched.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1387D0, PickAimMotion_1387D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t eye = frame.at(0), aim = frame.at(0x10), full = frame.at(0x20), flat = frame.at(0x30);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // each motion name, then its aim-up and aim-down names
    static const uint32_t kNames[4][3] = {{0x68E570u, 0x68E598u, 0x68E5C0u},
                                          {0x68E5E8u, 0x68E608u, 0x68E628u},
                                          {0x68E648u, 0x68E670u, 0x68E690u},
                                          {0x68E6B8u, 0x68E6D8u, 0x68E6F8u}};
    uint32_t up = 0xFFFFFFFFu, down = 0xFFFFFFFFu;
    for (const auto &names : kNames)
    {
        const uint32_t current = g.ld32(obj + 0x1A8);
        if (call(rdram, ctx, runtime, 0x101BA0u, {obj, names[0]}) == current)
        {
            up = call(rdram, ctx, runtime, 0x101BA0u, {obj, names[1]});
            down = call(rdram, ctx, runtime, 0x101BA0u, {obj, names[2]});
            break;
        }
    }
    if (up == 0xFFFFFFFFu || down == 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x13C308u, {obj, eye});
    g.stf(eye + 4, FPU_ADD_S(g.ldf(eye + 4), asFloat(0x3FB33333u))); // 1.4
    const uint32_t target = g.ld32(obj + 0x1538);
    if (target != 0)
    {
        call(rdram, ctx, runtime, 0x188060u, {target, aim});
    }
    else
    {
        copy3(aim, eye);
        const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(aim + c, FPU_ADD_S(g.ldf(aim + c), g.ldf(facing + c)));
    }
    const float aimY = g.ldf(aim + 4), eyeY = g.ldf(eye + 4);
    g.st32(obj + 0x1AAC, setCC(ctx, FPU_C_LT_S(aimY, eyeY)) ? down : up);
    g.stf(flat + 4, FPU_SUB_S(aimY, eyeY));
    g.stf(flat + 0, FPU_SUB_S(g.ldf(aim + 0), g.ldf(eye + 0)));
    g.stf(flat + 8, FPU_SUB_S(g.ldf(aim + 8), g.ldf(eye + 8)));
    copy3(full, flat);
    copy3(flat, full);
    g.st32(flat + 4, 0);
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(full + 4)) << 32 | g.ld32(full));
    for (uint32_t v : {flat, full})
    {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        float k = ctx->f[1];
        if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
            k = FPU_DIV_S(1.0f, ctx->f[1]);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(v + c, FPU_MUL_S(g.ldf(v + c), k));
    }
    const float xx = FPU_MUL_S(g.ldf(flat + 0), g.ldf(full + 0)), yy = FPU_MUL_S(g.ldf(flat + 4), g.ldf(full + 4));
    const float xy = FPU_ADD_S(xx, yy);
    ctx->f[12] = FPU_ADD_S(xy, FPU_MUL_S(g.ldf(flat + 8), g.ldf(full + 8)));
    call(rdram, ctx, runtime, 0x26CC80u);
    const float most = 50.0f;
    float degrees = FPU_DIV_S(FPU_MUL_S(ctx->f[0], 180.0f), asFloat(0x40490FD8u)); // pi
    if (setCC(ctx, FPU_C_LT_S(most, degrees)))
        degrees = most;
    ctx->f[0] = FPU_DIV_S(degrees, most);
    g.stf(obj + 0x1AA8, ctx->f[0]);
    ret(ctx, 1);
}
