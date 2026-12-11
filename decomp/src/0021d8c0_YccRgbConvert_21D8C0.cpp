// 0x21D8C0 YccRgbConvert(cinfo, in, row, out, rows t0): libjpeg jdcolor ycc_rgb_convert, writing 4 bytes per pixel
// (R, G, B, the fourth left alone). The converter (+0x1C8) has Cr->R (+8) and Cb->B (+0xC) int tables and Cr->G
// (+0x10) / Cb->G (+0x14) 64-bit tables (their sum >> 16); range_limit is +0x144, the width +0x70. A leaf that
// saves its s-registers on the stack. Returns what the game leaves in v0 (the last blue byte, the last row's Cr
// pointer slot with no pixels, or the converter with no rows).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21D8C0, YccRgbConvert, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1);
    uint32_t row = arg(ctx, 2), out = arg(ctx, 3);
    int32_t rows = static_cast<int32_t>(reg(ctx, 8));
    const Frame frame(ctx, 0x70);
    for (int s = 0; s <= 6; ++s)
        std::memcpy(mem(rdram, frame.at(0x60u - 0x10u * static_cast<uint32_t>(s))), &ctx->r[16 + s], 16);

    const uint32_t conv = g.ld32(cinfo + 0x1C8u);
    const uint32_t range = g.ld32(cinfo + 0x144u), width = g.ld32(cinfo + 0x70u);
    const uint32_t cbG = g.ld32(conv + 0x14u), crR = g.ld32(conv + 8u), cbB = g.ld32(conv + 0xCu), crG = g.ld32(conv + 0x10u);
    uint32_t result = conv;
    while (--rows >= 0)
    {
        const uint32_t y0 = g.ld32(g.ld32(in) + row * 4u);
        const uint32_t cb0 = g.ld32(g.ld32(in + 4u) + row * 4u);
        const uint32_t crSlot = g.ld32(in + 8u) + row * 4u;
        const uint32_t cr0 = g.ld32(crSlot);
        uint32_t dst = g.ld32(out);
        ++row;
        out += 4u;
        result = crSlot;
        for (uint32_t col = 0; col < width; ++col, dst += 4u)
        {
            const uint32_t y = g.ld8(y0 + col), cb = g.ld8(cb0 + col), cr = g.ld8(cr0 + col);
            g.st8(dst, g.ld8(range + y + g.ld32(crR + cr * 4u)));
            const uint64_t sum = g.ld64(cbG + cb * 8u) + g.ld64(crG + cr * 8u);
            const uint32_t green = static_cast<uint32_t>(sum >> 16);
            g.st8(dst + 1u, g.ld8(range + y + green));
            result = g.ld8(range + y + g.ld32(cbB + cb * 4u));
            g.st8(dst + 2u, static_cast<uint8_t>(result));
        }
    }
    ret(ctx, result);
}
