// 0x211F20 MapPixelsNoDither(cinfo, input, output, rows): libjpeg's jquant2 pass2_no_dither: each RGB pixel of the
// rows (output width +0x70) is looked up in the histogram cache (quantizer +0x1CC's +0x18: per 5-bit c0 a table of
// 64-byte rows by 6-bit c1, u16 entries by 5-bit c2); an empty entry is filled first (0x211300, fill_inverse_cmap
// (cinfo, c0, c1, c2)); the output byte is the entry's low byte - 1. Returns rows * 4 (the quantizer with no rows),
// as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x211F20, MapPixelsNoDither, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), input = arg(ctx, 1), output = arg(ctx, 2);
    const int32_t rows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0xB0);

    g.st32(frame.at(0), input);
    g.st32(frame.at(4), g.ld32(cinfo + 0x70u));
    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const uint32_t histogram = g.ld32(quant + 0x18u);
    if (rows <= 0) // PS2Recomp's blez looks at the low 32 bits (the same here)
        return ret(ctx, quant);
    for (int32_t row = 0; row < rows; ++row)
    {
        uint32_t in = g.ld32(g.ld32(frame.at(0)) + static_cast<uint32_t>(row) * 4u);
        uint32_t out = g.ld32(output + static_cast<uint32_t>(row) * 4u);
        for (uint32_t col = g.ld32(frame.at(4)); col != 0; --col)
        {
            const uint32_t c0 = g.ld8(in) >> 3, c1 = g.ld8(in + 1u) >> 2, c2 = g.ld8(in + 2u) >> 3;
            in += 3;
            const uint32_t cache = g.ld32(histogram + c0 * 4u) + c1 * 64u + c2 * 2u;
            if (g.ld16(cache) == 0)
            {
                setReg(ctx, 8, c0);
                call(rdram, ctx, runtime, 0x211300u, {cinfo, c0, c1, c2}); // fill_inverse_cmap
            }
            g.st8(out++, static_cast<uint8_t>(g.ld8(cache) - 1u));
        }
    }
    ret(ctx, static_cast<uint32_t>(rows) * 4u); // the loop's last delay slot (sll) leaves rows * 4
}
