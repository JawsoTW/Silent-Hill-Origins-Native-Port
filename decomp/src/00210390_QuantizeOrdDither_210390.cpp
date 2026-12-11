// 0x210390 QuantizeOrdDither(cinfo, in, out, rows): libjpeg jquant1 quantize_ord_dither for any number of
// components (cinfo +0x78). Each output row is cleared (ClearBytes_212270(row, width +0x70)), then for each
// component its colour index table (quantizer +0x1CC: +0x18 list) is added in at the sample plus the row's ordered
// dither value (+0x34 + ci * 4 tables of 16 x 16 ints, row index +0x30 mod 16, column mod 16). Returns the last row
// index + 1 (before the wrap); with no rows v0 is left as it was.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x210390, QuantizeOrdDither, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1), out = arg(ctx, 2);
    const int32_t rows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {22, 0x30}, {23, 0x20}, {30, 0x10}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50}, {21, 0x40}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const int32_t components = static_cast<int32_t>(g.ld32(cinfo + 0x78u));
    if (rows <= 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t result = 0;
    for (int32_t row = 0; row < rows; ++row)
    {
        const uint32_t outRow = out + static_cast<uint32_t>(row) * 4u;
        call(rdram, ctx, runtime, 0x212270u, {g.ld32(outRow), width}); // ClearBytes_212270
        const uint32_t dither = g.ld32(quant + 0x30u);
        for (int32_t ci = 0; ci < components; ++ci)
        {
            const uint32_t index = g.ld32(g.ld32(quant + 0x18u) + static_cast<uint32_t>(ci) * 4u);
            const uint32_t table = g.ld32(quant + 0x34u + static_cast<uint32_t>(ci) * 4u) + dither * 64u;
            uint32_t src = g.ld32(in + static_cast<uint32_t>(row) * 4u) + static_cast<uint32_t>(ci);
            uint32_t dst = g.ld32(outRow);
            uint32_t col = 0;
            for (uint32_t n = width; n != 0; --n)
            {
                const uint32_t add = g.ld8(index + g.ld8(src) + g.ld32(table + col * 4u));
                g.st8(dst, static_cast<uint8_t>(g.ld8(dst) + add));
                src += static_cast<uint32_t>(components);
                ++dst;
                col = (col + 1u) & 15u;
            }
        }
        result = dither + 1u;
        g.st32(quant + 0x30u, (dither + 1u) & 15u);
    }
    ret(ctx, result);
}
