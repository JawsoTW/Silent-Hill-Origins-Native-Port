// 0x135420 AimAngles_135420(out, matrix, target, behind): the angles in degrees from matrix (right +0, up +0x10,
// at +0x20, position +0x30) to target, into out = {pitch, yaw}. The direction (scaled by 100 when its length squared
// is
// under 0.9, then unit length: Dot3_1190B0 (0x1190B0), left as is when not above 0) is behind when its dot with "at"
// is 0 or less (*behind, when given). Flattened onto the up plane (the same scaling and unit length) its angle to
// "at"
// (Acosf26CC80 (0x26CC80) of the dot held to -1..1) is the yaw, negative on the left (right dot below 0). The pitch
// is
// the angle between the flat and the full direction, negative below; 0 when behind. Returns out.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x135420, AimAngles_135420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1), target = arg(ctx, 2), behindAt = arg(ctx, 3);
    const Frame frame(ctx, 0xF0);
    const uint32_t angles = frame.at(0), from = frame.at(0x10), dir = frame.at(0x20), flat = frame.at(0x30);
    const uint32_t lift = frame.at(0x40), up = frame.at(0x50), upPart = frame.at(0x60);
    const uint32_t kRight = m + 0x0, kUp = m + 0x10, kAt = m + 0x20;
    const float kNear = asFloat(0x3F666666u), kToDegrees = asFloat(0x42652EE0u);
    auto copy3 = [&](uint32_t to, uint32_t src) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(src + o));
    };
    auto dot = [&](uint32_t a, uint32_t b) {
        const float x = FPU_MUL_S(g.ldf(a + 0), g.ldf(b + 0)), y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
        return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    // a short v (length squared under 0.9) times 100, then unit length
    auto unit = [&](uint32_t v) {
        if (setCC(ctx, FPU_C_LT_S(dot(v, v), kNear)))
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(v + o, FPU_MUL_S(g.ldf(v + o), 100.0f));
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        ctx->f[3] = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            ctx->f[3] = FPU_DIV_S(1.0f, len);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), ctx->f[3]));
    };
    // the angle (degrees) whose cosine is c, held to -1..1
    auto angle = [&](float c) {
        if (setCC(ctx, FPU_C_LT_S(1.0f, c)))
            c = 1.0f;
        if (setCC(ctx, FPU_C_LT_S(c, -1.0f)))
            c = -1.0f;
        ctx->f[12] = c;
        call(rdram, ctx, runtime, 0x26CC80u);
        return FPU_MUL_S(ctx->f[0], kToDegrees);
    };
    copy3(from, m + 0x30);
    copy3(dir, target);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(dir + o, FPU_SUB_S(g.ldf(dir + o), g.ldf(from + o)));
    unit(dir);
    const bool behind = setCC(ctx, FPU_C_LE_S(dot(dir, kAt), 0.0f));
    if (behindAt != 0)
        g.st32(behindAt, behind ? 1u : 0u);
    // the direction flattened onto the up plane
    copy3(flat, dir);
    const float rise = dot(flat, kUp);
    copy3(up, kUp);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(upPart + o, FPU_MUL_S(g.ldf(up + o), -rise));
    copy3(lift, upPart);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(flat + o, FPU_ADD_S(g.ldf(flat + o), g.ldf(lift + o)));
    setReg(ctx, 6, g.ld32(upPart + 8)); // a2: left by the copy
    unit(flat);
    const float yaw = angle(dot(flat, kAt));
    g.stf(angles + 4, yaw);
    ctx->f[0] = FPU_MUL_S(g.ldf(flat + 8), g.ldf(kRight + 8));
    if (setCC(ctx, FPU_C_LT_S(dot(flat, kRight), 0.0f))) // to the left
    {
        ctx->f[0] = -yaw;
        g.stf(angles + 4, ctx->f[0]);
    }
    if (behind)
    {
        g.stf(angles + 0, 0.0f);
    }
    else
    {
        const float pitch = angle(dot(flat, dir));
        g.stf(angles + 0, pitch);
        ctx->f[0] = FPU_MUL_S(g.ldf(dir + 8), g.ldf(kUp + 8));
        if (setCC(ctx, FPU_C_LT_S(dot(dir, kUp), 0.0f))) // below
        {
            ctx->f[0] = -pitch;
            g.stf(angles + 0, ctx->f[0]);
        }
    }
    g.st64(out, g.ld64(angles));
    ret(ctx, out);
}
