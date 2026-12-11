// 0x2C0F60 TransformTableEntry (table, out, m, i, j t0, k t1): entry e = table->+0 + i*0x100 + j*0x40 + k*0x20. out.pos (+0..8) =
// e.pos * m->+0xC (the scale, read again for each field); out.dir (+0x10..0x18) = e.dir (+0x10) times the 3x3 part of
// m (rows at +0, +0x10, +0x20): out[4 + r] = e.x*m[r][0] + e.y*m[r][1] + e.z*m[r][2]. v0 = &e.dir.y, f0 = out.dir.z
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2C0F60, TransformTableEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 1), m = arg(ctx, 2);
    const uint32_t e = g.ld32(arg(ctx, 0)) + (arg(ctx, 3) << 8) + ((reg(ctx, 9) << 5) + (reg(ctx, 8) << 6));
    for (uint32_t f = 0; f < 3; ++f)
        g.stf(out + f * 4, mul_s(g.ldf(e + f * 4), g.ldf(m + 0xC)));
    const uint32_t dir = e + 0x10;
    float last = 0;
    for (uint32_t r = 0; r < 3; ++r)
    {
        const uint32_t row = m + r * 0x10;
        last = add_s(add_s(mul_s(g.ldf(dir), g.ldf(row)), mul_s(g.ldf(dir + 4), g.ldf(row + 4))),
                     mul_s(g.ldf(dir + 8), g.ldf(row + 8)));
        g.stf(out + 0x10 + r * 4, last);
    }
    ctx->f[0] = last;
    ret(ctx, dir + 4);
}
