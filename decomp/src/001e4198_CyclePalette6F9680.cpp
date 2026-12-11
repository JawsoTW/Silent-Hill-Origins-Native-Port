// 0x1E4198 CyclePalette6F9680(dt in f12): the phase float at 0x33E714 goes up by dt * 47; then each of the 256 colours
// at 0x6F9680 (RGBA bytes) is copied to 0x6F9B80 with the offset from the 64-entry table at 0x6F9A80 (entry (i +
// phase) & 63) added to its R, G and B bytes (alpha left alone).
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E4198, CyclePalette6F9680, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float step = mul_s(ctx->f[12], fbits(0x423C0000u));
    const float phase = add_s(g.ldf(0x33E714u), step);
    const int32_t shift = cvtws(phase);
    g.stf(0x33E714u, phase);
    for (uint32_t i = 0; i < 0x100u; ++i)
    {
        const uint32_t src = 0x6F9680u + i * 4u, dst = 0x6F9B80u + i * 4u;
        const uint32_t r = g.ld8(src), gr = g.ld8(src + 1u), b = g.ld8(src + 2u);
        const uint32_t add = g.ld32(0x6F9A80u + ((i + static_cast<uint32_t>(shift)) & 0x3Fu) * 4u);
        g.st8(dst, static_cast<uint8_t>(r + add));
        g.st8(dst + 1u, static_cast<uint8_t>(gr + add));
        g.st8(dst + 2u, static_cast<uint8_t>(b + add));
    }
    ctx->f[0] = phase;
    ret(ctx, 0);
}
