// 0x20FCE8 QuantizeFsDither(cinfo, in, out, rows): libjpeg jquant1 quantize_fs_dither (Floyd-Steinberg dithering,
// any number of components +0x78, width +0x70, range limit table +0x144). Each output row is cleared
// (ClearBytes_212270), then each component runs along the row (backwards on odd rows, quantizer +0x1CC: +0x54),
// spreading the error 7/16, 3/16, 5/16, 1/16 through its 16-bit error row (+0x44 + ci * 4, one entry before and
// after); the row direction flips after each row. Returns the new odd-row flag, or the range limit table with no
// rows.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20FCE8, QuantizeFsDither, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1), out = arg(ctx, 2);
    const int32_t rows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0xC0);
    const int saves[9][2] = {{16, 0xB0}, {17, 0xA0}, {18, 0x90}, {19, 0x80}, {20, 0x70}, {21, 0x60}, {22, 0x50}, {23, 0x40}, {30, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    const uint32_t rangeLimit = g.ld32(cinfo + 0x144u);
    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const int32_t components = static_cast<int32_t>(g.ld32(cinfo + 0x78u));
    const uint32_t width = g.ld32(cinfo + 0x70u);
    if (rows <= 0)
    {
        ret(ctx, rangeLimit);
        return;
    }
    uint32_t odd = 0;
    for (int32_t row = 0; row < rows; ++row)
    {
        const uint32_t outRow = g.ld32(out + static_cast<uint32_t>(row) * 4u);
        call(rdram, ctx, runtime, 0x212270u, {outRow, width}); // ClearBytes_212270
        if (components > 0)
        {
            // the game multiplies (width - 1) * components once per row, so lo / hi keep it
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(width - 1u)) * components;
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        }
        for (int32_t ci = 0; ci < components; ++ci)
        {
            uint32_t src = g.ld32(in + static_cast<uint32_t>(row) * 4u) + static_cast<uint32_t>(ci);
            uint32_t dst = g.ld32(out + static_cast<uint32_t>(row) * 4u);
            uint32_t errors = g.ld32(quant + 0x44u + static_cast<uint32_t>(ci) * 4u);
            int32_t dir, dirStep;
            if (g.ld32(quant + 0x54u) != 0) // odd row: right to left
            {
                src += (width - 1u) * static_cast<uint32_t>(components);
                dst += width - 1u;
                errors += width * 2u + 2u;
                dir = -1;
                dirStep = -components;
            }
            else
            {
                dir = 1;
                dirStep = components;
            }
            const uint32_t colourIndex = g.ld32(g.ld32(quant + 0x18u) + static_cast<uint32_t>(ci) * 4u);
            const uint32_t colourMap = g.ld32(g.ld32(quant + 0x10u) + static_cast<uint32_t>(ci) * 4u);
            int32_t cur = 0, belowErr = 0, belowPrevErr = 0;
            for (uint32_t n = width; n != 0; --n)
            {
                const uint32_t next = errors + static_cast<uint32_t>(dir) * 2u;
                cur = (cur + static_cast<int16_t>(g.ld16(next)) + 8) >> 4;
                cur += g.ld8(src);
                src += static_cast<uint32_t>(dirStep);
                cur = g.ld8(rangeLimit + static_cast<uint32_t>(cur));
                const uint32_t pix = g.ld8(colourIndex + static_cast<uint32_t>(cur));
                g.st8(dst, static_cast<uint8_t>(g.ld8(dst) + pix));
                dst += static_cast<uint32_t>(dir);
                const int32_t err = cur - static_cast<int32_t>(g.ld8(colourMap + pix));
                g.st16(errors, static_cast<uint16_t>(belowErr + err * 3));
                belowErr = belowPrevErr + err * 5;
                belowPrevErr = err;
                cur = err * 7;
                errors = next;
            }
            g.st16(errors, static_cast<uint16_t>(belowErr));
        }
        odd = g.ld32(quant + 0x54u) == 0 ? 1u : 0u;
        g.st32(quant + 0x54u, odd);
    }
    ret(ctx, odd);
}
