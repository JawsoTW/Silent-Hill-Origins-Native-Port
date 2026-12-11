// 0x2A9550 RaycastShape (shape, xf, from, to, hit): casts the segment from-to at a shape through its type's ray function (type +0x28):
// unless the type (+0x5C, flag 2 at +0x40) or the shape (+0xC bit 0x20000) says it is already in world space, the frame
// is the shape itself or, with xf, xf combined with the shape by 0x24B670 into a stack matrix; the segment is taken into
// that frame (rows of 0x10, origin +0x30) and a hit's point (+4) and normal (+0x10) are taken back out. Returns the ray
// function's answer
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A9550, RaycastShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint32_t shape = arg(ctx, 0), hit = arg(ctx, 4);
    uint32_t xf = arg(ctx, 1), from = arg(ctx, 2), to = arg(ctx, 3);
    const uint32_t sp = frame.at(0);
    if ((g.ld32(g.ld32(shape + 0x5C) + 0x40) & 2) == 0 && (g.ld32(shape + 0xC) & 0x20000) == 0)
        xf = xf != 0 ? jal(rdram, ctx, runtime, 0x24B670u, {sp, shape, xf}) : shape;
    const auto dot3 = [&](float x, float y, float z, uint32_t a, uint32_t b, uint32_t c) {
        return add_s(add_s(mul_s(x, g.ldf(a)), mul_s(y, g.ldf(b))), mul_s(z, g.ldf(c)));
    };
    if (xf != 0)
    {
        // the segment in the frame: (p - origin) times the rows
        const uint32_t ends[2] = {from, to};
        for (int e = 0; e < 2; ++e)
        {
            const uint32_t local = sp + 0x40 + e * 0x10;
            const float dx = sub_s(g.ldf(ends[e]), g.ldf(xf + 0x30));
            const float dy = sub_s(g.ldf(ends[e] + 4), g.ldf(xf + 0x34));
            const float dz = sub_s(g.ldf(ends[e] + 8), g.ldf(xf + 0x38));
            g.stf(sp + 0x60 + e * 0x10, dx);
            g.stf(sp + 0x64 + e * 0x10, dy);
            g.stf(sp + 0x68 + e * 0x10, dz);
            for (uint32_t r = 0; r < 3; ++r)
                g.stf(local + r * 4, dot3(dx, dy, dz, xf + r * 0x10, xf + r * 0x10 + 4, xf + r * 0x10 + 8));
        }
        from = sp + 0x40;
        to = sp + 0x50;
    }
    const uint32_t answer = jal(rdram, ctx, runtime, g.ld32(g.ld32(shape + 0x5C) + 0x28), {shape, from, to, hit});
    if (answer == 0 || xf == 0)
    {
        ret(ctx, answer);
        return;
    }
    // the hit back out: the point by the columns plus the origin, the normal by the columns
    const float px = g.ldf(hit + 4), py = g.ldf(hit + 8), pz = g.ldf(hit + 0xC);
    float world[3];
    for (uint32_t c = 0; c < 3; ++c)
    {
        world[c] = dot3(px, py, pz, xf + c * 4, xf + 0x10 + c * 4, xf + 0x20 + c * 4);
        g.stf(sp + 0x80 + c * 4, world[c]);
    }
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(hit + 4 + c * 4, add_s(world[c], g.ldf(xf + 0x30 + c * 4)));
    g.stu64(sp + 0x40, g.ldu64(hit + 0x10));
    g.st32(sp + 0x48, g.ld32(hit + 0x18));
    const float nx = g.ldf(sp + 0x40), ny = g.ldf(sp + 0x44), nz = g.ldf(sp + 0x48);
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(hit + 0x10 + c * 4, dot3(nx, ny, nz, xf + c * 4, xf + 0x10 + c * 4, xf + 0x20 + c * 4));
    ctx->f[0] = g.ldf(xf + 0x28);
    ret(ctx, answer);
}
