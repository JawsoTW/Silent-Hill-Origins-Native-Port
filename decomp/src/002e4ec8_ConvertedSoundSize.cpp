// 0x2E4EC8 ConvertedSoundSize(from, size, to): how many bytes size bytes of from's sound data become in to's format.
// The whole of from (+8 bytes) scales by the sample size (+0xC bits) and channel (+0xD) ratios and the rate (+0)
// ratio, rounded up to whole samples of to (+0xC / 8 bytes); size gets its share of that. A share that is not whole
// samples is rounded: (share - half a sample) / sample size * sample size. Unsigned words go to floats as the
// compiler does it (halved with the low bit kept, then doubled when the top bit is set); a sample size of 0 with a
// part sample stops the game (break 7); here the share is kept. Leaves f0 = the share before rounding.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E4EC8, ConvertedSoundSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), size = reg(ctx, 5), to = reg(ctx, 6);
    const auto unsignedToFloat = [](uint32_t x) {
        if (static_cast<int32_t>(x) >= 0)
            return cvtsw(static_cast<int32_t>(x));
        const float half = cvtsw(static_cast<int32_t>((x >> 1) | (x & 1u)));
        return add_s(half, half);
    };
    const uint32_t sample = g.ld8(to + 0xCu) >> 3; // a3
    const float total = unsignedToFloat(g.ld32(from + 8u));
    const float bits = div_s(cvtsw(static_cast<int32_t>(g.ld8(to + 0xCu))), cvtsw(static_cast<int32_t>(g.ld8(from + 0xCu))));
    const float channels = div_s(cvtsw(static_cast<int32_t>(g.ld8(to + 0xDu))), cvtsw(static_cast<int32_t>(g.ld8(from + 0xDu))));
    const float format = mul_s(bits, channels);
    const float rate = div_s(unsignedToFloat(g.ld32(to)), unsignedToFloat(g.ld32(from)));
    const int32_t converted = cvtws(mul_s(total, mul_s(format, rate)));
    const uint32_t whole = (static_cast<uint32_t>(converted) - 1u + sample) & ~(sample - 1u);
    const uint32_t again = static_cast<uint32_t>(cvtws(unsignedToFloat(whole)));
    const float ratio = div_s(unsignedToFloat(again), unsignedToFloat(g.ld32(from + 8u)));
    ctx->f[0] = mul_s(unsignedToFloat(size), ratio);
    uint32_t share = static_cast<uint32_t>(cvtws(ctx->f[0]));
    if ((share & (sample - 1u)) != 0)
    {
        if (sample != 0) // (with none the game stops at a break 7; this keeps the share as it is)
            share = (share - (sample >> 1)) / sample * sample;
    }
    setReg(ctx, 2, share);
    retVoid(ctx);
}
