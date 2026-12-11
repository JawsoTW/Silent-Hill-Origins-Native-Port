// 0x1A5940 CentreDistance_1A5940(unused, a, b): the distance between the centres of two triangles, each given as
// three points at +4, +0x10 and +0x1C: ((p0 + p1) + p2) * 0.33333 (0x3EAAAA3B) for each, then sqrt of the squared
// length of centreA - centreB, in f0. The game passes every step through 12-byte stack copies, which leave the bits
// of some values in v0 / a0 / a1 / a3; those are set the same way here.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1A5940, CentreDistance_1A5940, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 1);
    const uint32_t b = arg(ctx, 2);
    float *const f = ctx->f;
    const auto bitsOf = [](float x) { return std::bit_cast<uint32_t>(x); };
    const auto pack = [&](float x, float y) { return static_cast<uint64_t>(bitsOf(x)) | static_cast<uint64_t>(bitsOf(y)) << 32; };
    const float third = fbits(0x3EAAAA3Bu);
    // PS2RECOMP-QUIRK: add.s, mul.s, sub.s and sqrt.s go through the PS2 float helpers

    // centre of a: (p0 + p1) + p2, times a third
    float sum[3];
    sum[0] = add_s(g.ldf(a + 4u), g.ldf(a + 0x10u));
    sum[1] = add_s(g.ldf(a + 8u), g.ldf(a + 0x14u));
    sum[2] = add_s(g.ldf(a + 0xCu), g.ldf(a + 0x18u));
    f[1] = add_s(sum[0], g.ldf(a + 0x1Cu));
    f[2] = add_s(sum[1], g.ldf(a + 0x20u));
    f[3] = add_s(sum[2], g.ldf(a + 0x24u));
    float centreA[3];
    centreA[0] = mul_s(f[1], third);
    centreA[1] = mul_s(f[2], third);
    centreA[2] = mul_s(f[3], third);

    // the same for b
    sum[0] = add_s(g.ldf(b + 4u), g.ldf(b + 0x10u));
    sum[1] = add_s(g.ldf(b + 8u), g.ldf(b + 0x14u));
    sum[2] = add_s(g.ldf(b + 0xCu), g.ldf(b + 0x18u));
    setReg(ctx, 7, bitsOf(sum[2]));
    f[1] = add_s(sum[0], g.ldf(b + 0x1Cu));
    f[2] = add_s(sum[1], g.ldf(b + 0x20u));
    f[3] = add_s(sum[2], g.ldf(b + 0x24u));
    setReg(ctx, 5, bitsOf(f[3]));
    float centreB[3];
    centreB[0] = mul_s(f[1], third);
    centreB[1] = mul_s(f[2], third);
    centreB[2] = mul_s(f[3], third);
    setReg(ctx, 4, bitsOf(centreB[2]));

    // the offset between them and its length
    f[1] = sub_s(centreA[0], centreB[0]);
    f[2] = sub_s(centreA[1], centreB[1]);
    f[4] = centreB[1];
    f[3] = centreB[2];
    const float dz = sub_s(centreA[2], centreB[2]);
    setReg64(ctx, 2, pack(f[1], f[2]));
    f[0] = mul_s(f[1], f[1]);
    f[2] = mul_s(f[2], f[2]);
    f[1] = mul_s(dz, dz);
    f[0] = add_s(f[0], f[2]);
    f[0] = add_s(f[0], f[1]);
    f[0] = sqrt_s(f[0]);
    retVoid(ctx);
}
