// 0x20B490 H2v2MergedUpsample(cinfo, inputBuf, inRowGroup, outputBuf): libjpeg jdmerge h2v2_merged_upsample. One
// row of Cb / Cr per two rows of two Y samples, converted straight to two rows of 4-byte RGB pixels through the
// upsampler's (+0x1C4) tables: Cr -> red (+0x10), Cb -> blue (+0x14), and green from the 64-bit Cr (+0x18) and Cb
// (+0x1C) terms summed and shifted down 16, all through range_limit (+0x144). An odd last column takes one pixel
// in each row. A leaf that saves its s-registers on the stack. Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20B490, H2v2MergedUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1), group = arg(ctx, 2), outputBuf = arg(ctx, 3);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}, {20, 0x00}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);

    const uint32_t ups = g.ld32(cinfo + 0x1C4u);
    const uint32_t rangeLimit = g.ld32(cinfo + 0x144u);
    const uint32_t crrTab = g.ld32(ups + 0x10u), cbbTab = g.ld32(ups + 0x14u);
    const uint32_t crgTab = g.ld32(ups + 0x18u), cbgTab = g.ld32(ups + 0x1Cu);
    const uint32_t yRows = g.ld32(inputBuf) + group * 8u;
    uint32_t y0 = g.ld32(yRows), y1 = g.ld32(yRows + 4u);
    uint32_t cb = g.ld32(g.ld32(inputBuf + 4u) + group * 4u);
    uint32_t cr = g.ld32(g.ld32(inputBuf + 8u) + group * 4u);
    uint32_t out0 = g.ld32(outputBuf), out1 = g.ld32(outputBuf + 4u);
    const uint32_t width = g.ld32(cinfo + 0x70u);

    uint32_t red = 0, green = 0, blue = 0;
    const auto chroma = [&]() {
        const uint32_t vcb = g.ld8(cb++), vcr = g.ld8(cr++);
        red = g.ld32(crrTab + vcr * 4u);
        const uint64_t sum = g.ld64(cbgTab + vcb * 8u) + g.ld64(crgTab + vcr * 8u);
        green = static_cast<uint32_t>(sum >> 16); // dsll 16 / dsra32
        blue = g.ld32(cbbTab + vcb * 4u);
    };
    uint8_t lastGreen = 0;
    const auto pixel = [&](uint32_t &y, uint32_t &out) {
        const uint32_t vy = g.ld8(y++);
        g.st8(out, g.ld8(rangeLimit + (vy + red)));
        lastGreen = g.ld8(rangeLimit + (vy + green));
        g.st8(out + 1u, lastGreen);
        g.st8(out + 2u, g.ld8(rangeLimit + (vy + blue)));
        out += 4u;
    };
    for (uint32_t col = width >> 1; col != 0; --col)
    {
        chroma();
        pixel(y0, out0);
        pixel(y0, out0);
        pixel(y1, out1);
        pixel(y1, out1);
    }
    if ((g.ld32(cinfo + 0x70u) & 1u) == 0)
        return ret(ctx, 0u);
    chroma();
    pixel(y0, out0);
    pixel(y1, out1);
    ret(ctx, lastGreen);
}
