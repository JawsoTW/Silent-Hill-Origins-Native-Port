// 0x224A00 BuildTexProjectionB224A00(obj): from the matrix at [obj+4]+0x50 (rows at +0, +0x10, +0x20, +0x30) and
// the scales at obj+0x70 / +0x74 and offsets at +0x78 / +0x7C builds a 4x4 matrix at obj+0x20 (the variant of
// 0x2242D0 without the 1/2 offsets): column 0 is row0 * (-sx/2) + row2 * (-(-sx/2) * ox), column 1 is
// row1 * (-sy/2) + row2 * ((-sy/2) * oy),
// column 2 is row2, and the bottom row holds 1/2 - (column . row3 + the row2 factor) and -(row2 . row3).
// Then 0x24B528(obj+0x20, 0) runs. Returns obj.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x224A00, BuildTexProjectionB224A00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t obj = arg(ctx, 0);
    const uint32_t out = obj + 0x20u;
    const uint32_t tmp = frame.at(0);
    const float half = 0.5f, minusHalf = -0.5f;

    // one column: f = scale * -1/2, then row * f + row2 * (1/2 -/+ f * offset)
    float x = 0, y = 0, z = 0, w = 0;
    uint32_t rows = 0;
    for (int col = 0; col < 2; ++col)
    {
        const float scale = g.ldf(obj + (col ? 0x74u : 0x70u));
        float f = mul_s(scale, minusHalf);
        rows = g.ld32(obj + 4u) + 0x50u;
        const uint32_t row = rows + (col ? 0x10u : 0u);
        x = mul_s(g.ldf(row), f);
        g.stf(tmp, x);
        y = mul_s(g.ldf(row + 4u), f);
        g.stf(tmp + 4u, y);
        z = mul_s(g.ldf(row + 8u), f);
        g.stf(tmp + 8u, z);
        const float fo = mul_s(f, g.ldf(obj + (col ? 0x7Cu : 0x78u)));
        f = col ? fo : neg_s(fo);
        x = add_s(x, mul_s(g.ldf(rows + 0x20u), f));
        g.stf(tmp, x);
        y = add_s(y, mul_s(g.ldf(rows + 0x24u), f));
        g.stf(tmp + 4u, y);
        z = add_s(z, mul_s(g.ldf(rows + 0x28u), f));
        g.stf(tmp + 8u, z);
        const uint32_t c = out + (col ? 4u : 0u);
        g.stf(c, x);
        g.stf(c + 0x10u, y);
        g.stf(c + 0x20u, z);
        const float px = mul_s(g.ldf(rows + 0x30u), x);
        const float py = mul_s(g.ldf(rows + 0x34u), y);
        const float pz = mul_s(g.ldf(rows + 0x38u), z);
        w = sub_s(half, add_s(f, add_s(add_s(px, py), pz)));
        g.stf(c + 0x30u, w);
    }
    // column 2 is row 2 itself
    g.stf(out + 8u, g.ldf(rows + 0x20u));
    g.stf(out + 0x18u, g.ldf(rows + 0x24u));
    g.stf(out + 0x28u, g.ldf(rows + 0x28u));
    const float r0 = g.ldf(rows + 0x20u), r1 = g.ldf(rows + 0x24u), r2 = g.ldf(rows + 0x28u);
    const float d = neg_s(add_s(add_s(mul_s(g.ldf(rows + 0x30u), r0), mul_s(g.ldf(rows + 0x34u), r1)),
                                mul_s(g.ldf(rows + 0x38u), r2)));
    g.stf(out + 0x38u, d);
    ctx->f[0] = mul_s(g.ldf(rows + 0x38u), r2);
    ctx->f[1] = d;
    ctx->f[6] = w;
    setReg(ctx, 2, rows - 0x50u);
    setReg(ctx, 3, rows);
    call(rdram, ctx, runtime, 0x24B528u, {out, 0u});
    return ret(ctx, obj);
}
