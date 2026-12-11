// 0x211E78 JpegPrescanQuantize(cinfo, input_buf, output_buf, num_rows): libjpeg's prescan_quantize (jquant2):
// counts every RGB pixel of each row (output_width = cinfo+0x70 pixels) in the 5-6-5 bit histogram of
// cinfo->cquantize (+0x1CC, histogram at +0x18: 32 row pointers of 64 x 32 u16 counts), saturating at 0xFFFF.
// v0 is left as the game's loop leaves it (num_rows * 4, or the cquantize pointer when there are no rows).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x211E78, JpegPrescanQuantize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1);
    const int32_t numRows = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t cquantize = g.ld32(cinfo + 0x1CCu);
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t histogram = g.ld32(cquantize + 0x18u);
    if (numRows <= 0)
    {
        ret(ctx, cquantize);
        return;
    }
    for (int32_t row = 0; row < numRows; ++row)
    {
        uint32_t ptr = g.ld32(inputBuf + static_cast<uint32_t>(row) * 4u);
        for (uint32_t col = width; col != 0; --col, ptr += 3u)
        {
            const uint32_t red = g.ld8(ptr) >> 3, green = g.ld8(ptr + 1u) >> 2, blue = g.ld8(ptr + 2u) >> 3;
            const uint32_t cell = g.ld32(histogram + red * 4u) + (green << 6) + (blue << 1);
            const uint16_t count = g.ld16(cell);
            g.st16(cell, static_cast<uint16_t>(count + 1u));
            if (static_cast<uint16_t>(count + 1u) == 0)
                g.st16(cell, count); // already full: stays at 0xFFFF
        }
    }
    ret(ctx, static_cast<uint32_t>(numRows) << 2);
}
