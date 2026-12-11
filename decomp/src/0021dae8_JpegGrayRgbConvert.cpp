// 0x21DAE8 JpegGrayRgbConvert(cinfo, input_buf, input_row, output_buf, num_rows): libjpeg's gray_rgb_convert (this
// build writes 4-byte pixels): for num_rows rows from input_row, each grey sample of input_buf[0][row] (width =
// output_width, cinfo+0x70) becomes one pixel of output_buf[i] with that byte in bytes 0, 1 and 2 (byte 3 kept).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21DAE8, JpegGrayRgbConvert, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), rowsPtr = arg(ctx, 1);
    uint32_t row = arg(ctx, 2), dstList = arg(ctx, 3);
    int32_t left = static_cast<int32_t>(arg(ctx, 4)) - 1;
    const uint32_t width = ld32(rdram, obj + 0x70u);
    while (left >= 0)
    {
        const uint32_t rows = ld32(rdram, rowsPtr);
        const uint32_t slot = (row << 2) + rows;
        uint32_t out = ld32(rdram, dstList);
        --left;
        ++row;
        const uint32_t src = ld32(rdram, slot);
        dstList += 4u;
        setReg(ctx, 2, slot);
        for (uint32_t x = 0; x < width;)
        {
            const uint8_t grey = ld8(rdram, src + x);
            ++x;
            st8(rdram, out + 0u, grey);
            st8(rdram, out + 2u, grey);
            st8(rdram, out + 1u, grey);
            out += 4u;
            setReg(ctx, 2, x < width ? 1u : 0u);
        }
    }
    retVoid(ctx);
}
