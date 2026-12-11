// 0x1E0000 ColorFloatsToRGBA(out, color): the four 0..1 floats at color+8..+0x14 become bytes (x * 255 + 0.5, cut to
// a whole number), put together on the stack and stored as the 4 bytes at out+4 (any alignment). Returns the packed
// word; f0 = the last whole number (alpha) as bits.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E0000, ColorFloatsToRGBA, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), color = arg(ctx, 1);
    const float k255 = fbits(0x437F0000u), half = fbits(0x3F000000u);
    Frame f(ctx, 0x10);
    int32_t c[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        c[i] = cvtws(add_s(mul_s(g.ldf(color + 8u + i * 4u), k255), half));
        g.st8(f.at(i), static_cast<uint8_t>(c[i]));
    }
    const uint32_t packed = g.ld32(f.at(0));
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(out + 4u + i, static_cast<uint8_t>(packed >> (i * 8u)));
    ctx->f[0] = asFloat(static_cast<uint32_t>(c[3]));
    ret(ctx, packed);
}
