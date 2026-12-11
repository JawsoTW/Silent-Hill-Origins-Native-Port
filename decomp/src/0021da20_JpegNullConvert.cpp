// 0x21DA20 JpegNullConvert(cinfo, input_buf, input_row, output_buf, num_rows): libjpeg's null_convert: for each
// row, interleaves the num_components (cinfo+0x24) planes into the output row, output_width (cinfo+0x70) samples
// each. v0 is left as the last value the game's loop put there (num_components * 4, or untouched).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21DA20, JpegNullConvert, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1);
    uint32_t inputRow = arg(ctx, 2), outputBuf = arg(ctx, 3);
    int32_t numRows = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t numCols = g.ld32(cinfo + 0x70u);
    const int32_t numComponents = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    while (--numRows >= 0)
    {
        if (numComponents > 0)
        {
            for (int32_t ci = 0; ci < numComponents; ++ci)
            {
                uint32_t in = g.ld32(g.ld32(inputBuf + static_cast<uint32_t>(ci) * 4u) + inputRow * 4u);
                uint32_t out = g.ld32(outputBuf) + static_cast<uint32_t>(ci);
                for (uint32_t count = numCols; count != 0; --count)
                {
                    g.st8(out, g.ld8(in++));
                    out += static_cast<uint32_t>(numComponents);
                }
            }
            setReg(ctx, 2, static_cast<uint32_t>(numComponents) << 2);
        }
        ++inputRow;
        outputBuf += 4u;
    }
    retVoid(ctx);
}
