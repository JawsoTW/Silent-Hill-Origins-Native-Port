// 0x15F4E0 ScatterPoints_15F4E0(obj, owner): makes two sets of random points once, while owner+0x14 is set: set 1 has
// obj+0x54 points at obj+0x50, set 2 obj+0x70 points at obj+0x6C (16 bytes each, func_202490 (0x202490)(count * 16,
// 2), cleared with memset (0x3124F4)). Each point is (x, y, z) = ((2r - 1) * w, r * h, (2r - 1) * w) with r = rand
// (0x316030) / 2^31 and (w, h) = (obj+0x58, obj+0x5C) for set 1, (obj+0x74, obj+0x5C) for set 2. With owner+0x14 set
// it then places both sets with func_15F750 (0x15F750)(obj, owner, points, count) (f12 / f13 = obj+0x58 / +0x5C and
// obj+0x74 / +0x78), and obj+0xB0 takes the float at ((owner+0x14)+0x40)+0x44 after each set 1 build and at the end.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15F4E0, ScatterPoints_15F4E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t owner = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const float kInvRandMax = fbits(0x30000000u); // 2^-31
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / add.s / sub.s go through the recompiler's FPU helpers.
    const auto randomUnit = [&]() {
        return mul_s(cvtsw(int32_t(call(rdram, ctx, runtime, 0x316030u))), kInvRandMax);
    };
    const auto build = [&](uint32_t pointsAt, uint32_t countAt, uint32_t widthAt) {
        const uint32_t points = call(rdram, ctx, runtime, 0x202490u, {g.ld32(countAt) << 4, 2});
        g.st32(pointsAt, points);
        call(rdram, ctx, runtime, 0x3124F4u, {points, 0, g.ld32(countAt) << 4});
        if (int32_t(g.ld32(countAt)) <= 0)
            return;
        uint32_t p = g.ld32(pointsAt);
        int32_t i = 0;
        do
        {
            i++;
            float r = randomUnit();
            ctx->f[0] = mul_s(sub_s(add_s(r, r), 1.0f), g.ldf(widthAt));
            g.stf(p, ctx->f[0]);
            ctx->f[0] = mul_s(randomUnit(), g.ldf(obj + 0x5C));
            g.stf(p + 4, ctx->f[0]);
            r = randomUnit();
            ctx->f[0] = mul_s(sub_s(add_s(r, r), 1.0f), g.ldf(widthAt));
            g.stf(p + 8, ctx->f[0]);
            p += 0x10;
        } while (i < int32_t(g.ld32(countAt)));
    };
    const auto takeScale = [&]() {
        ctx->f[0] = g.ldf(g.ld32(g.ld32(owner + 0x14) + 0x40) + 0x44);
        g.stf(obj + 0xB0, ctx->f[0]);
    };

    if (g.ld32(obj + 0x50) == 0 && g.ld32(owner + 0x14) != 0)
    {
        build(obj + 0x50, obj + 0x54, obj + 0x58);
        takeScale();
    }
    if (int32_t(g.ld32(obj + 0x70)) > 0 && g.ld32(obj + 0x6C) == 0)
    {
        if (g.ld32(owner + 0x14) == 0)
            return ret(ctx, 0);
        build(obj + 0x6C, obj + 0x70, obj + 0x74);
    }
    const uint32_t ready = g.ld32(owner + 0x14);
    if (ready == 0)
        return ret(ctx, 0);
    ctx->f[12] = g.ldf(obj + 0x58);
    ctx->f[13] = g.ldf(obj + 0x5C);
    call(rdram, ctx, runtime, 0x15F750u, {obj, owner, g.ld32(obj + 0x50), g.ld32(obj + 0x54)});
    ctx->f[12] = g.ldf(obj + 0x74);
    ctx->f[13] = g.ldf(obj + 0x78);
    call(rdram, ctx, runtime, 0x15F750u, {obj, owner, g.ld32(obj + 0x6C), g.ld32(obj + 0x70)});
    const uint32_t again = g.ld32(owner + 0x14);
    takeScale();
    ret(ctx, again);
}
