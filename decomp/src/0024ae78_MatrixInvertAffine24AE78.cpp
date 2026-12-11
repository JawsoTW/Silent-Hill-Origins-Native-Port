// 0x24AE78 MatrixInvertAffine24AE78(out, m): inverts the 3x4 matrix m (rows at +0, +0x10, +0x20, position +0x30)
// into out: the 3x3 part by cofactors over the determinant (1 / det, or 1 when det's bits are 0, so -0 divides),
// the position as -(pos * inverse); out's flags (+0xC) become 0. Returns out. The reads and writes keep the game's
// order, so out == m works as it does there.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <bit>

PS2X_DECOMP(0x24AE78, MatrixInvertAffine24AE78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    auto M = [&](uint32_t o) { return g.ldf(m + o); };
    // a*b - c*d, loaded in the game's order (b, d, a, c or as listed)
    auto cross = [&](uint32_t a, uint32_t b, uint32_t c, uint32_t d) { return sub_s(mul_s(M(a), M(b)), mul_s(M(c), M(d))); };

    const float c00 = cross(0x14u, 0x28u, 0x18u, 0x24u);
    g.stf(out, c00);
    const float c01 = neg_s(cross(0x04u, 0x28u, 0x08u, 0x24u));
    g.stf(out + 4u, c01);
    const float c02 = cross(0x04u, 0x18u, 0x08u, 0x14u);
    g.stf(out + 8u, c02);
    const float det = add_s(add_s(mul_s(c00, M(0x00u)), mul_s(c01, M(0x10u))), mul_s(c02, M(0x20u)));
    const float inv = std::bit_cast<uint32_t>(det) != 0 ? div_s(1.0f, det) : 1.0f;
    const float i00 = mul_s(g.ldf(out), inv), i01 = mul_s(g.ldf(out + 4u), inv), i02 = mul_s(g.ldf(out + 8u), inv);
    g.stf(out, i00);
    g.stf(out + 4u, i01);
    g.stf(out + 8u, i02);
    const float i10 = mul_s(neg_s(cross(0x10u, 0x28u, 0x18u, 0x20u)), inv);
    g.stf(out + 0x10u, i10);
    const float i11 = mul_s(cross(0x00u, 0x28u, 0x08u, 0x20u), inv);
    g.stf(out + 0x14u, i11);
    const float i12 = mul_s(neg_s(cross(0x00u, 0x18u, 0x08u, 0x10u)), inv);
    g.stf(out + 0x18u, i12);
    const float i20 = mul_s(cross(0x10u, 0x24u, 0x14u, 0x20u), inv);
    g.stf(out + 0x20u, i20);
    const float i21 = mul_s(neg_s(cross(0x00u, 0x24u, 0x04u, 0x20u)), inv);
    g.stf(out + 0x24u, i21);
    const float i22 = mul_s(cross(0x00u, 0x14u, 0x04u, 0x10u), inv);
    g.stf(out + 0x28u, i22);

    g.stf(out + 0x30u, neg_s(add_s(add_s(mul_s(M(0x30u), i00), mul_s(M(0x34u), i10)), mul_s(M(0x38u), i20))));
    g.stf(out + 0x34u, neg_s(add_s(add_s(mul_s(M(0x30u), i01), mul_s(M(0x34u), i11)), mul_s(M(0x38u), i21))));
    const float x = mul_s(M(0x30u), i02), y = mul_s(M(0x34u), i12);
    const float zIn = M(0x38u);
    g.st32(out + 0xCu, 0);
    const float z = mul_s(zIn, i22);
    const float last = neg_s(add_s(add_s(x, y), z));
    g.stf(out + 0x38u, last);
    ctx->f[0] = z;
    ctx->f[1] = last;
    return ret(ctx, out);
}
