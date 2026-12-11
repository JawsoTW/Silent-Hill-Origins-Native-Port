// 0x131810 AimThrow_131810(obj): sets the throw velocity of obj's held item block (+0x16C0, SetVec140Flags_14D290
// (0x14D290)) while the menu at 0x338B2C has an item (+0x6C). With no target (+0x1538) it is obj's facing
// (GetPart40Vec30_13C3D0 (0x13C3D0)) times 12 across with 0.5 up. With a target the flat direction to it from obj's
// point
// pushed 0.3 back along its side row (GetPart40_13C330 (0x13C330), GetPart10_13C350 (0x13C350)) is normalised, and
// the
// distance left (+0x1530 less 3 less the height gap from Call188060Ex_188460 (0x188460)) picks the throw: at 0.5 or
// under
// a lob of 2.5 across and -0.5 up; else the launch angle is half asinf(distance * 9.81 / 144) (kept to -1..1,
// Asinf26CD80_26CD80 (0x26CD80)), with 12 * cos across and 12 * sin up (Cosf26C3A0_26C3A0 (0x26C3A0),
// Sinf26C590_26C590
// (0x26C590)). Then +0x1B5C = 1 and 1 is returned (0x340000, left from a lui, with no item).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x131810, AimThrow_131810, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(g.ld32(0x338B2Cu) + 0x6C) == 0)
    {
        ret(ctx, 0x340000u); // left from the lui of the menu's address
        return;
    }
    const Frame frame(ctx, 0xA0);
    const uint32_t throwBy = frame.at(0), dir = frame.at(0x10), from = frame.at(0x20), back = frame.at(0x30);
    const uint32_t side = frame.at(0x40), push = frame.at(0x50);
    auto copy3 = [&](uint32_t to, uint32_t src) {
        g.stu64(to, g.ldu64(src));
        g.st32(to + 8, g.ld32(src + 8));
    };
    const float half = 0.5f, speed = 12.0f;
    const uint32_t target = g.ld32(obj + 0x1538);
    if (target == 0)
    {
        call(rdram, ctx, runtime, 0x13C3D0u, {obj, throwBy});
        g.stf(throwBy + 0, FPU_MUL_S(g.ldf(throwBy + 0), speed));
        g.stf(throwBy + 8, FPU_MUL_S(g.ldf(throwBy + 8), speed));
        ctx->f[0] = half;
        g.stf(throwBy + 4, ctx->f[0]);
    }
    else
    {
        copy3(dir, call(rdram, ctx, runtime, 0x13C330u, {target + 0x40}));
        copy3(from, call(rdram, ctx, runtime, 0x13C330u, {obj}));
        copy3(side, call(rdram, ctx, runtime, 0x13C350u, {obj}));
        const float pullBack = asFloat(0xBE99999Au); // -0.3
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(push + c, FPU_MUL_S(g.ldf(side + c), pullBack));
        copy3(back, push);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(from + c, FPU_ADD_S(g.ldf(from + c), g.ldf(back + c)));
        g.stf(dir + 0, FPU_SUB_S(g.ldf(dir + 0), g.ldf(from + 0)));
        g.stf(dir + 8, FPU_SUB_S(g.ldf(dir + 8), g.ldf(from + 8)));
        g.st32(dir + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
        ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
        float k = ctx->f[1];
        if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
            k = FPU_DIV_S(1.0f, ctx->f[1]);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
        float left = g.ldf(obj + 0x1530);
        call(rdram, ctx, runtime, 0x188460u, {back, g.ld32(obj + 0x1538)});
        const float rise = FPU_SUB_S(g.ldf(back + 4), g.ldf(from + 4));
        left = FPU_SUB_S(left, FPU_SUB_S(3.0f, rise));
        if (setCC(ctx, FPU_C_LE_S(left, half)))
        {
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(side + c, FPU_MUL_S(g.ldf(dir + c), 2.5f));
            copy3(back, side);
            copy3(throwBy, back);
            ctx->f[0] = -0.5f;
            g.stf(throwBy + 4, ctx->f[0]);
            setReg(ctx, 6, g.ld32(back + 8)); // a2: left from the copy
        }
        else
        {
            // asin(d g / v^2) / 2 with g = 9.81 and v = 12
            float s = FPU_MUL_S(FPU_MUL_S(left, asFloat(0x411CF5C3u)), asFloat(0x3BE38E39u));
            if (setCC(ctx, FPU_C_LT_S(1.0f, s)))
                s = 1.0f;
            if (setCC(ctx, FPU_C_LT_S(s, -1.0f)))
                s = -1.0f;
            ctx->f[12] = s;
            call(rdram, ctx, runtime, 0x26CD80u);
            const float angle = FPU_MUL_S(ctx->f[0], half);
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C3A0u);
            const float across = FPU_MUL_S(ctx->f[0], speed);
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(side + c, FPU_MUL_S(g.ldf(dir + c), across));
            copy3(back, side);
            copy3(throwBy, back);
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C590u);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], speed);
            g.stf(throwBy + 4, ctx->f[0]);
        }
    }
    call(rdram, ctx, runtime, 0x14D290u, {obj + 0x16C0, throwBy});
    g.st32(obj + 0x1B5C, 1);
    ret(ctx, 1);
}
