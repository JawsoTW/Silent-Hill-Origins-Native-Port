// 0x20D908 H2V1FancyUpsample(cinfo, comp, input_data, &output_data): libjpeg's h2v1_fancy_upsample (jdsample.c):
// triangle-filtered 2:1 horizontal upsampling of max_v_samp_factor (cinfo+0x138) rows of downsampled_width
// (comp+0x28) samples; the inner loop counts width - 2 down to 0 (do-while style, as the game). v0 is what the game
// leaves: 4 * the rows done (a delay slot), else the row count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D908, H2V1FancyUpsample, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), comp = arg(ctx, 1), input = arg(ctx, 2);
    const uint32_t output = g.ld32(arg(ctx, 3));
    if (static_cast<int32_t>(g.ld32(cinfo + 0x138u)) <= 0)
    {
        ret(ctx, g.ld32(cinfo + 0x138u));
        return;
    }
    int32_t row = 0;
    for (; row < static_cast<int32_t>(g.ld32(cinfo + 0x138u)); ++row)
    {
        uint32_t in = g.ld32(input + 4u * static_cast<uint32_t>(row));
        uint32_t out = g.ld32(output + 4u * static_cast<uint32_t>(row));
        int32_t value = g.ld8(in++);
        g.st8(out++, static_cast<uint8_t>(value));
        g.st8(out++, static_cast<uint8_t>((value * 3 + g.ld8(in) + 2) >> 2));
        uint32_t left = g.ld32(comp + 0x28u) - 2u;
        while (left != 0)
        {
            value = g.ld8(in++) * 3;
            --left;
            g.st8(out++, static_cast<uint8_t>((value + g.ld8(in - 2u) + 1) >> 2));
            g.st8(out++, static_cast<uint8_t>((value + g.ld8(in) + 2) >> 2));
        }
        value = g.ld8(in);
        g.st8(out + 1u, static_cast<uint8_t>(value));
        g.st8(out, static_cast<uint8_t>((value * 3 + g.ld8(in - 1u) + 1) >> 2));
    }
    ret(ctx, static_cast<uint32_t>(row) << 2);
}
