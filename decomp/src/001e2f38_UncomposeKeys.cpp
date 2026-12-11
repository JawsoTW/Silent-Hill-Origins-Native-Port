// 0x1E2F38 UncomposeKeys(key, by): undoes ComposeKeys (0x1E30E0) in place: key's quaternion at +8..+0x14 becomes
// inverse(by) * key (the inverse = (-x, -y, -z, w) / |q|^2, written to sp+0..+0xC only when |q|^2 > 0; otherwise
// the old stack words there are used, as in the original), then by's six floats at +0x18..+0x2C are subtracted
// from key's. key's old quaternion is copied to sp+0x10 first (ldl/ldr: it may be unaligned; v0 and v1 keep
// it). f0 = by+0x2C.
// 0x20 bytes of stack, sp itself unchanged.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E2F38, UncomposeKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 0), by = arg(ctx, 1);
    const uint32_t sp = reg(ctx, 29) - 0x20u;
    uint8_t old[16];
    for (uint32_t i = 0; i < 16; ++i)
        old[i] = g.ld8(key + 8u + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(sp + 0x10u + i, old[i]);
    uint64_t lo = 0, hi = 0;
    std::memcpy(&lo, old, 8);
    std::memcpy(&hi, old + 8, 8);
    setReg64(ctx, 2, lo); // v0 / v1 keep the copied doublewords
    setReg64(ctx, 3, hi);

    const float w = g.ldf(by + 0x14u), x = g.ldf(by + 8u), y = g.ldf(by + 0xCu), z = g.ldf(by + 0x10u);
    const float n = add_s(mul_s(w, w), add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    if (lt_s(0.0f, n))
    {
        float r = div_s(fbits(0x3F800000u), n);
        g.stf(sp + 0xCu, mul_s(w, r));
        r = neg_s(r);
        g.stf(sp + 0u, mul_s(x, r));
        g.stf(sp + 8u, mul_s(z, r));
        g.stf(sp + 4u, mul_s(y, r));
    }
    const float ix = g.ldf(sp + 0u), iy = g.ldf(sp + 4u), iz = g.ldf(sp + 8u), iw = g.ldf(sp + 0xCu);
    const float kx = g.ldf(sp + 0x10u), ky = g.ldf(sp + 0x14u), kz = g.ldf(sp + 0x18u), kw = g.ldf(sp + 0x1Cu);
    const float dot = add_s(add_s(mul_s(ix, kx), mul_s(iy, ky)), mul_s(iz, kz));
    g.stf(key + 0x14u, sub_s(mul_s(iw, kw), dot));
    float rx = sub_s(mul_s(iy, kz), mul_s(iz, ky));
    float rz = sub_s(mul_s(ix, ky), mul_s(iy, kx));
    float ry = sub_s(mul_s(iz, kx), mul_s(ix, kz));
    rx = add_s(rx, mul_s(kx, iw));
    rz = add_s(rz, mul_s(kz, iw));
    ry = add_s(ry, mul_s(ky, iw));
    rx = add_s(rx, mul_s(ix, kw));
    rz = add_s(rz, mul_s(iz, kw));
    ry = add_s(ry, mul_s(iy, kw));
    g.stf(key + 8u, rx);
    g.stf(key + 0x10u, rz);
    g.stf(key + 0xCu, ry);

    // two groups of three, each loading key's three words up front as the original does
    float last = 0.0f;
    for (uint32_t o = 0x18u; o <= 0x24u; o += 0xCu)
    {
        const float k0 = g.ldf(key + o), b0 = g.ldf(by + o), k1 = g.ldf(key + o + 4u);
        const float d0 = sub_s(k0, b0);
        const float k2 = g.ldf(key + o + 8u);
        g.stf(key + o, d0);
        const float b1 = g.ldf(by + o + 4u);
        g.stf(key + o + 4u, sub_s(k1, b1));
        const float b2 = g.ldf(by + o + 8u);
        g.stf(key + o + 8u, sub_s(k2, b2));
        last = b2;
    }
    ctx->f[0] = last;
    retVoid(ctx);
}
