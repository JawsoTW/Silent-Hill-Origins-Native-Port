// 0x140A28 GatherLights_140A28(obj, pos): sums the point lights (the list at 0x338468, linked by +0xB4, on when +0xD0
// is
// set) that reach pos: inside a light's reach (+0x48, squared) its weight is (1 - distance / +0x44) * +0xB0, which
// scales its colour (+0xA0..+0xA8) into the sum and, times +0xAC, the direction from the light into the summed
// direction. With no light (or no direction) obj's light (+0x44) is turned off (+2 = 0). Otherwise the colour, each
// part
// up to 1, goes to it (SetRangeAllSame_257128 (0x257128)) with its +2 = 1 << +4, and obj's frame +0x4C is aimed down
// the direction (rows made from up (0, 1, 0), Vec3Normalize_24EA20 (0x24EA20)) and marked changed
// (LinkIntoList731084_2264B8 (0x2264B8)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x140A28, GatherLights_140A28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t colour = frame.at(0), dir = frame.at(0x10), d = frame.at(0x20);
    const float one = 1.0f, zero = 0.0f;
    uint32_t light = g.ld32(0x338468u);
    uint32_t count = 0;
    g.st32(colour + 0xC, 0);
    for (uint32_t k = 0; k < 0xC; k += 4)
    {
        g.st32(colour + k, 0);
        g.st32(dir + k, 0);
    }
    for (; light != 0; light = g.ld32(light + 0xB4))
    {
        if (g.ld32(light + 0xD0) == 0)
            continue;
        const float dx = FPU_SUB_S(g.ldf(pos + 0), g.ldf(light + 0x4C));
        g.stf(d + 0, dx);
        const float dy = FPU_SUB_S(g.ldf(pos + 4), g.ldf(light + 0x50));
        g.stf(d + 4, dy);
        const float dz = FPU_SUB_S(g.ldf(pos + 8), g.ldf(light + 0x54));
        g.stf(d + 8, dz);
        ctx->f[12] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
        ctx->f[0] = g.ldf(light + 0x48);
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[12], ctx->f[0])))
            continue;
        float dist = FPU_SQRT_S(ctx->f[12]);
        if (!setCC(ctx, FPU_C_EQ_S(dist, dist)))
        {
            call(rdram, ctx, runtime, 0x26D4B8u); // sqrtf, for what sqrt.s gave as NaN
            dist = ctx->f[0];
        }
        const float weight = FPU_MUL_S(FPU_SUB_S(one, FPU_DIV_S(dist, g.ldf(light + 0x44))), g.ldf(light + 0xB0));
        const float pull = FPU_MUL_S(weight, g.ldf(light + 0xAC));
        for (uint32_t k = 0; k < 0xC; k += 4)
            g.stf(dir + k, FPU_ADD_S(g.ldf(dir + k), FPU_MUL_S(g.ldf(d + k), pull)));
        ++count;
        for (uint32_t k = 0; k < 0xC; k += 4)
        {
            ctx->f[0] = FPU_MUL_S(g.ldf(light + 0xA0 + k), weight);
            g.stf(colour + k, FPU_ADD_S(g.ldf(colour + k), ctx->f[0]));
        }
    }
    bool off = count == 0;
    if (!off)
    {
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        off = setCC(ctx, FPU_C_EQ_S(ctx->f[0], zero));
        ctx->f[0] = g.ldf(colour);
    }
    if (off)
    {
        const uint32_t lamp = g.ld32(obj + 0x44);
        g.st8(lamp + 2, 0);
        ret(ctx, lamp);
        return;
    }
    for (uint32_t k = 0; k < 0xC; k += 4)
    {
        ctx->f[0] = g.ldf(colour + k);
        if (setCC(ctx, FPU_C_LT_S(one, ctx->f[0])))
            g.stf(colour + k, one);
    }
    g.st8(g.ld32(obj + 0x44) + 2, static_cast<uint8_t>(1u << (g.ld32(obj + 4) & 31)));
    call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x44), colour});
    uint32_t m = g.ld32(obj + 0x4C);
    g.stf(m + 0x10, zero);
    g.stf(g.ld32(obj + 0x4C) + 0x14, one);
    g.stf(g.ld32(obj + 0x4C) + 0x18, zero);
    m = g.ld32(obj + 0x4C);
    g.stu64(m + 0x20, g.ldu64(dir));
    g.st32(m + 0x28, g.ld32(dir + 8));
    // row 0 = up x at, then up = at x row 0, each part as the game works it out
    auto cross = [&](uint32_t out, uint32_t a, uint32_t b) {
        m = g.ld32(obj + 0x4C);
        const float ax = g.ldf(m + a), ay = g.ldf(m + a + 4), az = g.ldf(m + a + 8);
        const float bx = g.ldf(m + b), by = g.ldf(m + b + 4), bz = g.ldf(m + b + 8);
        g.stf(m + out + 0, FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by)));
        g.stf(m + out + 4, FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz)));
        g.stf(m + out + 8, FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx)));
    };
    cross(0, 0x10, 0x20);
    call(rdram, ctx, runtime, 0x24EA20u, {g.ld32(obj + 0x4C), g.ld32(obj + 0x4C)});
    cross(0x10, 0x20, 0);
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x48)});
    retVoid(ctx);
}
