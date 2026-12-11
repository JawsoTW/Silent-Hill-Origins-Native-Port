// 0x28F098 SetupColorRamps28F098(out, startB, endB, endA, startA): two colour ramps as floats (0..255 per channel):
// ramp A at +0 (start, startA's RGBA bytes) and +0x18 (end - start, endA), ramp B at +0x30 / +0x48 (startB, endB);
// the start colour A's four bytes are also kept as they are at +0x60. Gives out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

namespace
{
// one ramp: base colour at out+0, end - base at out+0x18 (the game stores the end's R, G, B raw first, then the
// differences); leaves f0-f7 as the game does
void ramp(const ps2x_decomp::Guest& g, R5900Context* ctx, uint32_t out, uint32_t base, uint32_t end)
{
    using namespace ps2x_decomp_fpu;
    float b[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        b[i] = cvtsw(g.ld8(base + i));
        g.stf(out + 4u * i, b[i]);
    }
    float e[4];
    for (uint32_t i = 0; i < 3; ++i)
    {
        e[i] = cvtsw(g.ld8(end + i));
        g.stf(out + 0x18u + 4u * i, e[i]);
    }
    e[3] = cvtsw(g.ld8(end + 3u));
    float d[4];
    for (uint32_t i = 0; i < 4; ++i)
        d[i] = sub_s(e[i], b[i]);
    for (uint32_t i = 0; i < 4; ++i)
        g.stf(out + 0x18u + 4u * i, d[i]);
    ctx->f[7] = b[0];
    ctx->f[6] = b[1];
    ctx->f[5] = b[2];
    ctx->f[4] = b[3];
    ctx->f[2] = d[0];
    ctx->f[3] = d[1];
    ctx->f[0] = d[2];
    ctx->f[1] = d[3];
}
} // namespace

PS2X_DECOMP(0x28F098, SetupColorRamps28F098, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), startB = arg(ctx, 1), endB = arg(ctx, 2), endA = arg(ctx, 3), startA = arg(ctx, 4);
    ramp(g, ctx, out, startA, endA);
    ramp(g, ctx, out + 0x30u, startB, endB);
    for (uint32_t i = 0; i < 4; ++i) // lwl / lwr, swl / swr: four bytes, no alignment needed
        g.st8(out + 0x60u + i, g.ld8(startA + i));
    return ret(ctx, out);
}
