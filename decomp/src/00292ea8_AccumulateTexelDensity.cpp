// 0x292EA8 AccumulateTexelDensity(uvs, positions, i0, i1, i2, stats): for the triangle i0 i1 i2, the texture area
// |uv cross product| / 2 * (raster width * height) (raster = *stats[+8], its +0xC * +0x10) and the world area
// |(p1 - p0) x (p2 - p0)| / 2 (0x24EAA0 = vector length). When the world area is above 0 and the texture area above
// 1, sqrt(world * stats[+0x14] / texture) is added to stats[+0xC] and stats[+0x10] counts it.
// Returns what the game leaves in v0 (the new count, or what 0x24EAA0 left).
// PS2RECOMP-QUIRK: float results round to the nearest float here, and c.lt.s follows IEEE rules (upper_fpu.h); the
// EE FPU chops (rounds toward zero) and has no NaN / Inf / denormals.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x292EA8, AccumulateTexelDensity, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the edges at +0 / +0x10, their cross product at +0x20
    const uint32_t uvs = arg(ctx, 0), positions = arg(ctx, 1);
    const uint32_t i0 = arg(ctx, 2), i1 = arg(ctx, 3), i2 = arg(ctx, 4), stats = arg(ctx, 5);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    const float half = fbits(0x3F000000u);

    // texture area: (u0 v1 - u1 v0 + u1 v2 - u2 v1 + u2 v0 - u0 v2) / 2, in texels
    const uint32_t t0 = uvs + i0 * 8u, t1 = uvs + i1 * 8u, t2 = uvs + i2 * 8u;
    const float v0 = g.ldf(t0 + 4u), u0 = g.ldf(t0), u1 = g.ldf(t1), v1 = g.ldf(t1 + 4u);
    const float u1v0 = mul_s(u1, v0);
    const float v2 = g.ldf(t2 + 4u);
    const float u0v1 = mul_s(u0, v1);
    const float u2 = g.ldf(t2);
    const float u1v2 = mul_s(u1, v2);
    const uint32_t raster = g.ld32(g.ld32(stats + 8u));
    const float u2v1 = mul_s(u2, v1);
    float sum = sub_s(u0v1, u1v0);
    const float u2v0 = mul_s(u2, v0);
    const float u0v2 = mul_s(u0, v2);
    sum = add_s(sum, u1v2);
    const int32_t texels = static_cast<int32_t>(g.ld32(raster + 0xCu) * g.ld32(raster + 0x10u));
    sum = add_s(sub_s(sum, u2v1), u2v0);
    const float texelCount = cvtsw(texels);
    const float textureArea = mul_s(abs_s(mul_s(sub_s(sum, u0v2), half)), texelCount);

    // world area: |(p1 - p0) x (p2 - p0)| / 2
    const uint32_t p0 = positions + i0 * 12u, p1 = positions + i1 * 12u, p2 = positions + i2 * 12u;
    const uint32_t e1 = stackFrame.at(0x00), e2 = stackFrame.at(0x10), cross = stackFrame.at(0x20);
    const float x0 = g.ldf(p0), y0 = g.ldf(p0 + 4u), z0 = g.ldf(p0 + 8u);
    const float ax = sub_s(g.ldf(p1), x0);
    g.stf(e1, ax);
    const float ay = sub_s(g.ldf(p1 + 4u), y0);
    g.stf(e1 + 4u, ay);
    const float az = sub_s(g.ldf(p1 + 8u), z0);
    g.stf(e1 + 8u, az);
    const float bx = sub_s(g.ldf(p2), x0);
    g.stf(e2, bx);
    const float by = sub_s(g.ldf(p2 + 4u), y0);
    g.stf(e2 + 4u, by);
    const float bz = sub_s(g.ldf(p2 + 8u), z0);
    g.stf(e2 + 8u, bz);
    const float crossX = sub_s(mul_s(ay, bz), mul_s(az, by));
    const float crossY = sub_s(mul_s(az, bx), mul_s(ax, bz));
    const float crossZ = sub_s(mul_s(ax, by), mul_s(ay, bx));
    g.stf(cross + 8u, crossZ);
    g.stf(cross + 4u, crossY);
    g.stf(cross, crossX);
    ctx->f[20] = half;
    ctx->f[21] = textureArea;
    setReg(ctx, 2, 0xCu); // what the game leaves in a2 / a3 / t0 / v0
    setReg(ctx, 6, p0);
    setReg(ctx, 7, p1);
    setReg(ctx, 8, p2);
    setReg(ctx, 4, cross);
    call(rdram, ctx, runtime, 0x24EAA0u);
    const float worldArea = mul_s(ctx->f[0], half);
    ctx->f[1] = worldArea;
    ctx->f[0] = 0.0f;
    if (lt_s(ctx->f[0], worldArea))
    {
        ctx->f[0] = fbits(0x3F800000u);
        if (lt_s(ctx->f[0], textureArea))
        {
            ctx->f[0] = sqrt_s(div_s(mul_s(worldArea, g.ldf(stats + 0x14u)), textureArea));
            ctx->f[1] = add_s(g.ldf(stats + 0xCu), ctx->f[0]);
            const uint32_t count = g.ld32(stats + 0x10u) + 1u;
            setReg(ctx, 2, count);
            g.st32(stats + 0x10u, count);
            g.stf(stats + 0xCu, ctx->f[1]);
        }
    }
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    ctx->pc = reg(ctx, 31);
}
