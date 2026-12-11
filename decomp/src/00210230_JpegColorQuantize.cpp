// 0x210230 JpegColorQuantize(cinfo, input_buf, output_buf, num_rows): libjpeg's color_quantize (jquant1, any number
// of components): each output pixel is the sum of colorindex[ci][input sample] over the out_color_components
// (cinfo+0x78) components; output_width (cinfo+0x70) pixels per row; colorindex = cinfo->cquantize (+0x1CC) +0x18.
// v0 is left as the game's loop leaves it (num_rows * 4, or the cquantize pointer when there are no rows).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x210230, JpegColorQuantize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1), outputBuf = arg(ctx, 2);
    const int32_t numRows = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t cquantize = g.ld32(cinfo + 0x1CCu);
    const int32_t nc = static_cast<int32_t>(g.ld32(cinfo + 0x78u));
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t colorindex = g.ld32(cquantize + 0x18u);
    if (numRows <= 0)
    {
        ret(ctx, cquantize);
        return;
    }
    for (int32_t row = 0; row < numRows; ++row)
    {
        uint32_t in = g.ld32(inputBuf + static_cast<uint32_t>(row) * 4u);
        uint32_t out = g.ld32(outputBuf + static_cast<uint32_t>(row) * 4u);
        for (uint32_t col = width; col != 0; --col)
        {
            uint32_t pixcode = 0;
            for (int32_t ci = 0; ci < nc; ++ci)
                pixcode += g.ld8(g.ld32(colorindex + static_cast<uint32_t>(ci) * 4u) + g.ld8(in++));
            g.st8(out++, static_cast<uint8_t>(pixcode));
        }
    }
    ret(ctx, static_cast<uint32_t>(numRows) << 2);
}
