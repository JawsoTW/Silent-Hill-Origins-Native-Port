// 0x11CAC8 FollowTarget_11CAC8(cam, target): a follow camera's update for a target (its +0x34 flag 1 set). The point
// followed
// is the target's position (led by its velocity +0xC times +0x138 with +0x13C and flag 2) raised by +0x48 (with
// +0x44) or +0x110, pulled to within +0x144 of the eye +0xC0 on the flat; it is kept at +0x148 and the look point
// +0x128 eases toward it (jumping there with +0x134) by 1 - (1 / (1 + d * +0x124^3) * +0x120)^(3/60), d its distance
// (at most +0x140 with +0x13C). The look direction by mode +0x114: 0 the eye-to-look direction through the matrix
// +0xD0 with its tilt kept within +0x11C (tan +0x118), then through +0x90; 1 the rows +0x90..+0xCF copied to the
// matrix; 2 as 0 with the part along the normal +0x90 taken out first; 3 flattened between the two matrices. With the
// target's flag 0x20 (and +0x38 not 1) the result blends by +0x38 toward the mode-0 direction. The matrix +0x40 is
// rebuilt from the up +0xA0 and that direction (not after mode 1 alone), then cleaned (func_24B650) and
// relinked.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11CAC8, FollowTarget_11CAC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), target = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t point = frame.at(0), gap = frame.at(0x10), dir = frame.at(0x20);
    const uint32_t flat = frame.at(0x30), other = frame.at(0x40);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    auto normalize = [&](uint32_t to, uint32_t from) { call(rdram, ctx, runtime, 0x24EA20u, {to, from}); };
    auto transform = [&](uint32_t v, uint32_t m) { call(rdram, ctx, runtime, 0x24EC28u, {v, v, m}); };
    auto dot3 = [&](uint32_t p, uint32_t q) {
        const float x = FPU_MUL_S(g.ldf(p), g.ldf(q)), y = FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 4));
        return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 8)));
    };
    // the direction from the eye +0xC0 to the look point +0x128, into v
    auto eyeToLook = [&](uint32_t v) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_SUB_S(g.ldf(cam + 0x128 + o), g.ldf(cam + 0xC0 + o)));
    };
    // v's tilt kept within +0x11C of the flat (flat = v without y, normalised); then v through the matrix +0x90
    auto limitTilt = [&](uint32_t v, uint32_t level) {
        copy3(level, v);
        g.stf(level + 4, 0.0f);
        normalize(level, level);
        if (setCC(ctx, FPU_C_LT_S(dot3(level, v), g.ldf(cam + 0x11C))))
        {
            const bool up = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(v + 4)));
            ctx->f[12] = g.ldf(cam + 0x118);
            call(rdram, ctx, runtime, 0x26C680u, {});
            g.stf(level + 4, up ? ctx->f[0] : FPU_NEG_S(ctx->f[0]));
            normalize(v, level);
        }
        transform(v, cam + 0x90);
    };

    if (target == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t flags = g.ld8(target + 0x34);
    if ((flags & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }

    // the point followed
    copy3(point, target);
    if (g.ld32(cam + 0x13C) != 0 && (flags & 2) != 0)
    {
        const float lead = g.ldf(cam + 0x138);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(point + o, FPU_ADD_S(g.ldf(point + o), FPU_MUL_S(g.ldf(target + 0xC + o), lead)));
    }
    g.stf(point + 4, FPU_ADD_S(g.ldf(point + 4), g.ld32(cam + 0x44) != 0 ? g.ldf(cam + 0x48) : g.ldf(cam + 0x110)));
    copy3(gap, point);
    g.st32(gap + 4, 0);
    copy3(dir, cam + 0xC0);
    g.st32(dir + 4, 0);
    copy3(flat, gap);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(flat + o, FPU_SUB_S(g.ldf(flat + o), g.ldf(dir + o)));
    {
        const float x = g.ldf(flat), y = g.ldf(flat + 4), z = g.ldf(flat + 8);
        const float distance = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
        if (setCC(ctx, FPU_C_LT_S(distance, g.ldf(cam + 0x144))))
        {
            // within +0x144 of the eye on the flat: out to +0x144
            call(rdram, ctx, runtime, 0x1190B0u, {flat, flat});
            const float length = FPU_SQRT_S(ctx->f[0]);
            const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
            const float reach = g.ldf(cam + 0x144);
            g.stf(flat, FPU_MUL_S(FPU_MUL_S(g.ldf(flat), scale), reach));
            g.stf(flat + 8, FPU_MUL_S(FPU_MUL_S(g.ldf(flat + 8), scale), reach));
            g.stf(flat + 4, FPU_MUL_S(FPU_MUL_S(g.ldf(flat + 4), scale), reach));
            copy3(other, dir);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(other + o, FPU_ADD_S(g.ldf(other + o), g.ldf(flat + o)));
            g.stf(point, g.ldf(other));
            g.stf(point + 8, g.ldf(other + 8));
        }
    }

    // the look point eases toward it
    if (g.ld32(cam + 0x134) != 0)
        copy3(cam + 0x128, point);
    copy3(cam + 0x148, point);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(gap + o, FPU_SUB_S(g.ldf(point + o), g.ldf(cam + 0x128 + o)));
    call(rdram, ctx, runtime, 0x24EAA0u, {gap});
    float distance = ctx->f[0];
    if (g.ld32(cam + 0x13C) != 0 && setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x140), distance)))
        distance = g.ldf(cam + 0x140);
    {
        const float k = g.ldf(cam + 0x124);
        const float damp = FPU_DIV_S(1.0f, FPU_ADD_S(FPU_MUL_S(distance, FPU_MUL_S(FPU_MUL_S(k, k), k)), 1.0f));
        const float base = FPU_MUL_S(g.ldf(cam + 0x120), damp);
        ctx->f[12] = FPU_MUL_S(base, FPU_MUL_S(base, base));
        ctx->f[13] = asFloat(0x3C888889u); // 1 / 60
        call(rdram, ctx, runtime, 0x26CFB0u, {});
        const float step = FPU_SUB_S(1.0f, ctx->f[0]);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(cam + 0x128 + o, FPU_ADD_S(g.ldf(cam + 0x128 + o), FPU_MUL_S(g.ldf(gap + o), step)));
    }

    // the look direction by mode
    const uint32_t rows = g.ld32(cam + 0x40) + 0x10;
    bool blend = false;
    int32_t mode = static_cast<int32_t>(g.ld32(cam + 0x114));
    if ((g.ld8(target + 0x34) & 0x20) != 0)
        blend = mode > 0;
    if (blend && setCC(ctx, FPU_C_EQ_S(g.ldf(target + 0x38), 1.0f)))
    {
        blend = false;
        mode = 0;
    }
    switch (mode)
    {
    case 0:
        eyeToLook(dir);
        normalize(dir, dir);
        transform(dir, cam + 0xD0);
        limitTilt(dir, flat);
        break;
    case 1:
    {
        const uint32_t m = g.ld32(cam + 0x40);
        copy3(dir, cam + 0xB0);
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.stu64(m + 0x10 + o, g.ldu64(cam + 0x90 + o));
        break;
    }
    case 2:
    {
        eyeToLook(dir);
        normalize(dir, dir);
        // the part along the normal +0x90 taken out
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        const float nx = g.ldf(cam + 0x90), ny = g.ldf(cam + 0x94), nz = g.ldf(cam + 0x98);
        const float along = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, nx), FPU_MUL_S(y, ny)), FPU_MUL_S(z, nz)));
        g.stf(dir + 8, FPU_ADD_S(z, FPU_MUL_S(nz, along)));
        g.stf(dir, FPU_ADD_S(x, FPU_MUL_S(nx, along)));
        g.stf(dir + 4, FPU_ADD_S(y, FPU_MUL_S(ny, along)));
        normalize(dir, dir);
        transform(dir, cam + 0xD0);
        limitTilt(dir, flat);
        break;
    }
    case 3:
        eyeToLook(dir);
        normalize(dir, dir);
        transform(dir, cam + 0xD0);
        g.st32(dir + 4, 0);
        normalize(dir, dir);
        transform(dir, cam + 0x90);
        break;
    default:
        break;
    }
    if (blend)
    {
        // toward the mode-0 direction by the target's +0x38
        eyeToLook(flat);
        normalize(flat, flat);
        transform(flat, cam + 0xD0);
        limitTilt(flat, other);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(other + o, FPU_SUB_S(g.ldf(flat + o), g.ldf(dir + o)));
        const float weight = g.ldf(target + 0x38);
        g.stf(dir + 8, FPU_ADD_S(g.ldf(dir + 8), FPU_MUL_S(g.ldf(other + 8), weight)));
        g.stf(dir, FPU_ADD_S(g.ldf(dir), FPU_MUL_S(g.ldf(other), weight)));
        g.stf(dir + 4, FPU_ADD_S(g.ldf(dir + 4), FPU_MUL_S(g.ldf(other + 4), weight)));
        normalize(dir, dir);
    }

    // the matrix: up +0xA0 and the direction, right = up x at, then up = at x right
    if (blend || mode != 1)
    {
        const uint32_t right = rows, up = rows + 0x10, at = rows + 0x20;
        copy3(up, cam + 0xA0);
        copy3(at, dir);
        {
            const float ux = g.ldf(up), uy = g.ldf(up + 4), uz = g.ldf(up + 8);
            const float ax = g.ldf(at), ay = g.ldf(at + 4), az = g.ldf(at + 8);
            g.stf(right, FPU_SUB_S(FPU_MUL_S(uy, az), FPU_MUL_S(uz, ay)));
            g.stf(right + 8, FPU_SUB_S(FPU_MUL_S(ux, ay), FPU_MUL_S(uy, ax)));
            g.stf(right + 4, FPU_SUB_S(FPU_MUL_S(uz, ax), FPU_MUL_S(ux, az)));
        }
        normalize(right, right);
        const float ax = g.ldf(at), ay = g.ldf(at + 4), az = g.ldf(at + 8);
        const float rx = g.ldf(right), ry = g.ldf(right + 4), rz = g.ldf(right + 8);
        g.stf(up, FPU_SUB_S(FPU_MUL_S(ay, rz), FPU_MUL_S(az, ry)));
        g.stf(up + 8, FPU_SUB_S(FPU_MUL_S(ax, ry), FPU_MUL_S(ay, rx)));
        g.stf(up + 4, FPU_SUB_S(FPU_MUL_S(az, rx), FPU_MUL_S(ax, rz)));
    }
    if (g.ld32(cam + 0x134) != 0)
        g.st32(cam + 0x134, 0);
    call(rdram, ctx, runtime, 0x24B650u, {rows});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(cam + 0x40)});
    retVoid(ctx);
}
