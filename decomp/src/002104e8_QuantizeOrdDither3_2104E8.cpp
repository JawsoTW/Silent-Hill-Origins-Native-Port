// 0x2104E8 QuantizeOrdDither3(cinfo, in, out, rows): libjpeg jquant1 quantize3_ord_dither. For each row, each
// pixel's three samples get the row's ordered-dither values (the quantizer +0x34 / +0x38 / +0x3C tables of 16 x 16
// ints, the row index at +0x30 counting mod 16, the column mod 16) and index the three colour index tables
// (+0x18's list), whose entries are added into the output byte. Width is cinfo +0x70. A leaf: it saves its
// s-registers on the stack all the same. Returns the last row index + 1 (before the wrap), or with no rows
// the colour index list.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2104E8, QuantizeOrdDither3, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1), out = arg(ctx, 2);
    const int32_t rows = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0x70);
    const int saves[7][2] = {{19, 0x30}, {20, 0x20}, {22, 0x00}, {16, 0x60}, {17, 0x50}, {18, 0x40}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);

    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const uint32_t index = g.ld32(quant + 0x18u);
    const uint32_t index0 = g.ld32(index), index1 = g.ld32(index + 4u), index2 = g.ld32(index + 8u);
    uint32_t result = index;
    for (int32_t row = 0; row < rows; ++row)
    {
        const uint32_t dither = g.ld32(quant + 0x30u);
        const uint32_t d0 = g.ld32(quant + 0x34u) + dither * 64u;
        const uint32_t d1 = g.ld32(quant + 0x38u) + dither * 64u;
        const uint32_t d2 = g.ld32(quant + 0x3Cu) + dither * 64u;
        uint32_t src = g.ld32(in + static_cast<uint32_t>(row) * 4u);
        uint32_t dst = g.ld32(out + static_cast<uint32_t>(row) * 4u);
        uint32_t col = 0;
        for (uint32_t n = width; n != 0; --n)
        {
            const uint32_t c0 = g.ld8(index0 + g.ld8(src) + g.ld32(d0 + col * 4u));
            const uint32_t c1 = g.ld8(index1 + g.ld8(src + 1u) + g.ld32(d1 + col * 4u));
            const uint32_t c2 = g.ld8(index2 + g.ld8(src + 2u) + g.ld32(d2 + col * 4u));
            g.st8(dst, static_cast<uint8_t>(c0 + c1 + c2));
            src += 3u;
            ++dst;
            col = (col + 1u) & 15u;
        }
        result = dither + 1u;
        g.st32(quant + 0x30u, (dither + 1u) & 15u);
    }
    ret(ctx, result);
}
