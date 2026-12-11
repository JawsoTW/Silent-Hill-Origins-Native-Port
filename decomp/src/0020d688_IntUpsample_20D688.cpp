// 0x20D688 IntUpsample(cinfo, component, input, &output): libjpeg's int_upsample: each input pixel of the
// component's rows is repeated h times across (the upsampler +0x1C4's per-component bytes +0x8C / +0x96 hold h / v),
// over the output width (+0x70), and each output row is copied v - 1 more times below (Call1D7F70ForPairs =
// jcopy_sample_rows), for as many output rows as the largest vertical factor (+0x138). Returns 0 (or, with no
// rows, the factors' address, as the game leaves it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D688, IntUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), component = arg(ctx, 1), input = arg(ctx, 2), outputAt = arg(ctx, 3);
    const Frame frame(ctx, 0x90);

    const uint32_t factors = g.ld32(cinfo + 0x1C4u) + g.ld32(component + 4u);
    const uint32_t output = g.ld32(outputAt);
    const int32_t v = g.ld8(factors + 0x96u);
    const int32_t h = g.ld8(factors + 0x8Cu);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x138u)) <= 0)
        return ret(ctx, factors);
    uint32_t inRow = 0;
    for (int32_t outRow = 0; outRow < static_cast<int32_t>(g.ld32(cinfo + 0x138u)); outRow += v, ++inRow)
    {
        uint32_t out = g.ld32(output + static_cast<uint32_t>(outRow) * 4u);
        uint32_t in = g.ld32(input + inRow * 4u);
        const uint32_t end = out + g.ld32(cinfo + 0x70u);
        while (out < end)
        {
            const uint8_t value = g.ld8(in++);
            for (int32_t k = h; k > 0; --k)
                g.st8(out++, value);
        }
        if (v >= 2)
        {
            setReg(ctx, 8, static_cast<uint32_t>(v - 1));
            setReg(ctx, 9, g.ld32(cinfo + 0x70u));
            call(rdram, ctx, runtime, 0x2121D0u, {output, static_cast<uint32_t>(outRow), output,
                                                  static_cast<uint32_t>(outRow) + 1u}); // jcopy_sample_rows
        }
    }
    ret(ctx, 0);
}
