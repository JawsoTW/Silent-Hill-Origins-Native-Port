// 0x20D830 H2V2Upsample(cinfo, comp, input_data, &output_data): libjpeg's h2v2_upsample (jdsample.c): each input row
// is doubled horizontally into every other output row (output_width at cinfo+0x70 bytes), which is then copied to
// the row below (0x2121D0 = jcopy_sample_rows(out, row, out, row + 1, 1, width)), for max_v_samp_factor (+0x138)
// output rows. v0 is what the game leaves: 0 after the loop, else the row count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D830, H2V2Upsample, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 2);
    const uint32_t output = g.ld32(arg(ctx, 3));
    const int32_t rows = static_cast<int32_t>(g.ld32(cinfo + 0x138u));
    if (rows <= 0)
    {
        ret(ctx, static_cast<uint32_t>(rows));
        return;
    }
    for (uint32_t inRow = 0, outRow = 0; static_cast<int32_t>(outRow) < static_cast<int32_t>(g.ld32(cinfo + 0x138u));
         ++inRow, outRow += 2u)
    {
        uint32_t in = g.ld32(input + 4u * inRow);
        uint32_t out = g.ld32(output + 4u * outRow);
        const uint32_t end = out + g.ld32(cinfo + 0x70u);
        while (out < end)
        {
            const uint8_t sample = g.ld8(in++);
            g.st8(out++, sample);
            g.st8(out++, sample);
        }
        call(rdram, ctx, runtime, 0x2121D0u, {output, outRow, output, outRow + 1u, 1u, g.ld32(cinfo + 0x70u)});
    }
    ret(ctx, 0);
}
