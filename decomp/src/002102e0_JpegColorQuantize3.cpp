// 0x2102E0 JpegColorQuantize3(cinfo, input_buf, output_buf, num_rows): libjpeg's color_quantize3 (jquant1, three
// components): each output pixel is colorindex0[r] + colorindex1[g] + colorindex2[b] for output_width (cinfo+0x70)
// pixels per row; the colorindex rows are at cinfo->cquantize (+0x1CC) +0x18. v0 is left as the game's loop leaves
// it (num_rows * 4, or the colorindex pointer when there are no rows).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2102E0, JpegColorQuantize3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1), outputBuf = arg(ctx, 2);
    const int32_t numRows = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t colorindex = g.ld32(g.ld32(cinfo + 0x1CCu) + 0x18u);
    const uint32_t index0 = g.ld32(colorindex), index1 = g.ld32(colorindex + 4u), index2 = g.ld32(colorindex + 8u);
    if (numRows <= 0)
    {
        ret(ctx, colorindex);
        return;
    }
    for (int32_t row = 0; row < numRows; ++row)
    {
        uint32_t in = g.ld32(inputBuf + static_cast<uint32_t>(row) * 4u);
        uint32_t out = g.ld32(outputBuf + static_cast<uint32_t>(row) * 4u);
        for (uint32_t col = width; col != 0; --col, in += 3u)
            g.st8(out++, static_cast<uint8_t>(g.ld8(index0 + g.ld8(in)) + g.ld8(index1 + g.ld8(in + 1u)) +
                                              g.ld8(index2 + g.ld8(in + 2u))));
    }
    ret(ctx, static_cast<uint32_t>(numRows) << 2);
}
