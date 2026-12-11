// 0x252038 RelativeKeyframe(key, base): turns key (quaternion +8..+0x14 as x, y, z, w, position +0x18..+0x20) into
// key relative to base: the quaternion becomes inverse(base) * key, with inverse(q) = (-x, -y, -z, w) / |q|^2 when
// |q|^2 is above 0 (otherwise the frame words are used as they are), and the position has base's taken off.
// Leaf; 0x20-byte frame: the inverse +0..+0xC, key's quaternion +0x10..+0x1C. f0 is base's position z.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x252038, RelativeKeyframe, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = reg(ctx, 4), base = reg(ctx, 5);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    const float bw = g.ldf(base + 0x14u), bx = g.ldf(base + 8u), by = g.ldf(base + 0xCu), bz = g.ldf(base + 0x10u);
    const float n = add_s(mul_s(bw, bw), add_s(add_s(mul_s(bx, bx), mul_s(by, by)), mul_s(bz, bz)));
    if (lt_s(0.0f, n))
    {
        const float r = div_s(1.0f, n), m = neg_s(r);
        g.stf(sp + 0xCu, mul_s(bw, r));
        g.stf(sp, mul_s(bx, m));
        g.stf(sp + 8u, mul_s(bz, m));
        g.stf(sp + 4u, mul_s(by, m));
    }
    for (uint32_t i = 0; i < 16u; ++i)
        g.st8(sp + 0x10u + i, g.ld8(key + 8u + i));
    const float iw = g.ldf(sp + 0xCu), ix = g.ldf(sp), iy = g.ldf(sp + 4u), iz = g.ldf(sp + 8u);
    const float kx = g.ldf(sp + 0x10u), ky = g.ldf(sp + 0x14u), kz = g.ldf(sp + 0x18u), kw = g.ldf(sp + 0x1Cu);
    g.stf(key + 0x14u, sub_s(mul_s(iw, kw), add_s(add_s(mul_s(ix, kx), mul_s(iy, ky)), mul_s(iz, kz))));
    const float x = add_s(add_s(sub_s(mul_s(iy, kz), mul_s(iz, ky)), mul_s(kx, iw)), mul_s(ix, kw));
    const float z = add_s(add_s(sub_s(mul_s(ix, ky), mul_s(iy, kx)), mul_s(kz, iw)), mul_s(iz, kw));
    const float y = add_s(add_s(sub_s(mul_s(iz, kx), mul_s(ix, kz)), mul_s(ky, iw)), mul_s(iy, kw));
    g.stf(key + 8u, x);
    g.stf(key + 0x10u, z);
    g.stf(key + 0xCu, y);
    const float px = g.ldf(key + 0x18u), bpx = g.ldf(base + 0x18u), py = g.ldf(key + 0x1Cu), pz = g.ldf(key + 0x20u);
    g.stf(key + 0x18u, sub_s(px, bpx));
    g.stf(key + 0x1Cu, sub_s(py, g.ldf(base + 0x1Cu)));
    const float bpz = g.ldf(base + 0x20u);
    g.stf(key + 0x20u, sub_s(pz, bpz));
    ctx->f[0] = bpz;
    retVoid(ctx);
}
