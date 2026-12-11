// 0x2115F0 Pass2FsDither(cinfo, inputBuf, outputBuf, numRows): libjpeg jquant2 pass2_fs_dither. Maps each RGB
// pixel to a colormap index with Floyd-Steinberg dithering, serpentine (odd rows right to left): the error carried
// from the row above and the pixel before is rounded, limited by error_limiter and added to the pixel, which is
// then clamped by sample_range_limit; the histogram cell (c0 >> 3, c1 >> 2, c2 >> 3) gives index + 1, filled by
// fill_inverse_cmap 0x211300 when 0. The new error is spread 3/5/7 sixteenths into the fserrors row.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2115F0, Pass2FsDither, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const uint32_t inputBuf = arg(ctx, 1), outputBuf = arg(ctx, 2);
    const int32_t numRows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0x170);
    const int saves[9][2] = {{16, 0x160}, {17, 0x150}, {18, 0x140}, {19, 0x130}, {20, 0x120},
                             {21, 0x110}, {22, 0x100}, {23, 0xF0}, {30, 0xE0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0xD0), reg64(ctx, 31));

    const uint32_t cquantize = g.ld32(cinfo + 0x1CCu);
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t histogram = g.ld32(cquantize + 0x18u);
    const uint32_t colormaps = g.ld32(cinfo + 0x88u);
    const uint32_t rangeLimit = g.ld32(cinfo + 0x144u);
    const uint32_t errorLimit = g.ld32(cquantize + 0x28u);
    const uint32_t colormap0 = g.ld32(colormaps), colormap1 = g.ld32(colormaps + 4u), colormap2 = g.ld32(colormaps + 8u);

    if (numRows <= 0)
        return ret(ctx, colormap1); // v0 still holds colormap[1]

    // mult: the error row's length in bytes, (width + 1) * 3 shorts
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(width + 1u)) * 6;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    const uint32_t oddErrorOffset = static_cast<uint32_t>(product);

    for (int32_t row = 0; row < numRows; ++row)
    {
        uint32_t inptr = g.ld32(inputBuf + static_cast<uint32_t>(row) * 4u);
        uint32_t outptr = g.ld32(outputBuf + static_cast<uint32_t>(row) * 4u);
        int32_t dir, dir3;
        uint32_t errorptr;
        if (g.ld32(cquantize + 0x24u) != 0) // on_odd_row: right to left
        {
            inptr += (width - 1u) * 3u;
            outptr += width - 1u;
            dir = -1;
            dir3 = -3;
            errorptr = g.ld32(cquantize + 0x20u) + oddErrorOffset;
            g.st32(cquantize + 0x24u, 0u);
        }
        else
        {
            dir = 1;
            dir3 = 3;
            errorptr = g.ld32(cquantize + 0x20u);
            g.st32(cquantize + 0x24u, 1u);
        }

        int32_t cur0 = 0, cur1 = 0, cur2 = 0;
        int32_t belowerr0 = 0, belowerr1 = 0, belowerr2 = 0;
        int32_t bpreverr0 = 0, bpreverr1 = 0, bpreverr2 = 0;
        for (uint32_t col = width; col != 0; --col)
        {
            const uint32_t next = errorptr + static_cast<uint32_t>(dir3) * 2u;
            cur0 = (cur0 + static_cast<int16_t>(g.ld16(next)) + 8) >> 4;
            cur1 = (cur1 + static_cast<int16_t>(g.ld16(next + 2u)) + 8) >> 4;
            cur2 = (cur2 + static_cast<int16_t>(g.ld16(next + 4u)) + 8) >> 4;
            cur0 = static_cast<int32_t>(g.ld32(errorLimit + static_cast<uint32_t>(cur0) * 4u)) + g.ld8(inptr);
            cur1 = static_cast<int32_t>(g.ld32(errorLimit + static_cast<uint32_t>(cur1) * 4u)) + g.ld8(inptr + 1u);
            cur2 = static_cast<int32_t>(g.ld32(errorLimit + static_cast<uint32_t>(cur2) * 4u)) + g.ld8(inptr + 2u);
            cur0 = g.ld8(rangeLimit + static_cast<uint32_t>(cur0));
            cur1 = g.ld8(rangeLimit + static_cast<uint32_t>(cur1));
            cur2 = g.ld8(rangeLimit + static_cast<uint32_t>(cur2));

            const uint32_t c0 = static_cast<uint32_t>(cur0 >> 3), c1 = static_cast<uint32_t>(cur1 >> 2),
                           c2 = static_cast<uint32_t>(cur2 >> 3);
            const uint32_t cachep = g.ld32(histogram + c0 * 4u) + (c1 << 6) + (c2 << 1);
            if (g.ld16(cachep) == 0)
            {
                setReg64(ctx, 4, cinfo64);
                setReg(ctx, 5, c0);
                setReg(ctx, 6, c1);
                setReg(ctx, 7, c2);
                setReg(ctx, 8, cquantize);
                setReg(ctx, 9, errorLimit);
                setReg(ctx, 10, rangeLimit);
                setReg64(ctx, 11, cinfo64);
                call(rdram, ctx, runtime, 0x211300u, {}); // fill_inverse_cmap(cinfo, c0, c1, c2)
            }
            const uint32_t pixcode = static_cast<uint32_t>(g.ld16(cachep)) - 1u;
            g.st8(outptr, static_cast<uint8_t>(pixcode));
            cur0 -= g.ld8(colormap0 + pixcode);
            cur1 -= g.ld8(colormap1 + pixcode);
            cur2 -= g.ld8(colormap2 + pixcode);

            // error spread: 3/16 below-left (into errorptr), 5/16 below, 7/16 to the next pixel
            int32_t bnexterr = cur0, delta = cur0 * 2;
            cur0 += delta;
            g.st16(errorptr, static_cast<uint16_t>(bpreverr0 + cur0));
            cur0 += delta;
            bpreverr0 = belowerr0 + cur0;
            belowerr0 = bnexterr;
            cur0 += delta;

            bnexterr = cur1;
            delta = cur1 * 2;
            cur1 += delta;
            g.st16(errorptr + 2u, static_cast<uint16_t>(bpreverr1 + cur1));
            cur1 += delta;
            bpreverr1 = belowerr1 + cur1;
            belowerr1 = bnexterr;
            cur1 += delta;

            bnexterr = cur2;
            delta = cur2 * 2;
            cur2 += delta;
            g.st16(errorptr + 4u, static_cast<uint16_t>(bpreverr2 + cur2));
            cur2 += delta;
            bpreverr2 = belowerr2 + cur2;
            belowerr2 = bnexterr;
            cur2 += delta;

            inptr += static_cast<uint32_t>(dir3);
            outptr += static_cast<uint32_t>(dir);
            errorptr = next;
        }
        g.st16(errorptr + 4u, static_cast<uint16_t>(bpreverr2));
        g.st16(errorptr, static_cast<uint16_t>(bpreverr0));
        g.st16(errorptr + 2u, static_cast<uint16_t>(bpreverr1));
    }
    ret(ctx, 0u); // the last row test leaves 0 in v0
}
