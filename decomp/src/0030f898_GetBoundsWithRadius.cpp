// 0x30F898 GetBoundsWithRadius (obj, out): copies 16 bytes from obj->+0x40 + 0x50 to out (two unaligned doublewords), then
// out->+0xC += obj->+0x4C (a float); returns out, f0 = the new value
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x30F898, GetBoundsWithRadius, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t src = g.ld32(obj + 0x40) + 0x50;
    const uint64_t lo = g.ldu64(src), hi = g.ldu64(src + 8);
    g.stu64(out, lo);
    g.stu64(out + 8, hi);
    const float extra = g.ldf(obj + 0x4C);
    ctx->f[0] = add_s(g.ldf(out + 0xC), extra);
    g.stf(out + 0xC, ctx->f[0]);
    ret(ctx, out);
}
