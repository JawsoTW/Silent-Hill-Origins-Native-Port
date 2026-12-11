// 0x2E7DF0 ConvertSampleFormat (stream, data, offset, -, dst, &start): when the stream's format name (+4) is the one at 0x6AF100
// (0x2DF450 gives 0) the 16-bit samples from data + offset become floats (times 1/32768) at dst + 2 * offset; otherwise
// floats become 16-bit samples (times 32768) at dst + offset / 2; start (or a local) gets the output offset; returns the
// output size (stream->+8 doubled or halved)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2E7DF0, ConvertSampleFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t stream = arg(ctx, 0), data = arg(ctx, 1), offset = arg(ctx, 2), dst = arg(ctx, 4);
    uint32_t start = frame.at(0);
    if (reg64(ctx, 9) != 0)
        start = arg(ctx, 5);
    g.st32(frame.at(0), 0);
    setReg(ctx, 4, g.ld32(stream + 4));
    setReg(ctx, 5, 0x6AF100u);
    jal(rdram, ctx, runtime, 0x2DF450u);
    const uint32_t size = g.ld32(stream + 8);
    uint32_t total;
    if (reg64(ctx, 2) == 0)
    {
        const uint32_t at = offset * 2;
        g.st32(start, at);
        total = size * 2;
        const uint32_t n = (total - at) >> 2;
        if (dst != 0)
        {
            uint32_t from = data + offset, to = dst + at;
            for (uint32_t i = 0; i < n; i++, from += 2, to += 4)
            {
                ctx->f[0] = mul_s(cvtsw(static_cast<int16_t>(g.ld16(from))), fbits(0x38000000u));
                g.stf(to, ctx->f[0]);
            }
        }
    }
    else
    {
        const uint32_t at = offset >> 1;
        g.st32(start, at);
        total = size >> 1;
        const uint32_t n = (total - at) >> 1;
        if (dst != 0)
        {
            uint32_t from = data + offset, to = dst + at;
            for (uint32_t i = 0; i < n; i++, from += 4, to += 2)
            {
                ctx->f[0] = mul_s(g.ldf(from), fbits(0x47000000u));
                g.st16(to, static_cast<uint16_t>(cvtws(ctx->f[0])));
            }
        }
    }
    ret(ctx, total);
}
