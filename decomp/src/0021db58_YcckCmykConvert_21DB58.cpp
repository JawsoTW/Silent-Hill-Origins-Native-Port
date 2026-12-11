// 0x21DB58 YcckCmykConvert(cinfo, in, row, out, rows t0): libjpeg jdcolor ycck_cmyk_convert. Like
// YccRgbConvert_21D8C0, but each of C, M, Y is 255 minus the converted R, G, B (range_limit read backwards from
// +0xFF) and K is copied from the fourth input. range_limit (+0x144) is kept on the stack. A leaf that saves its
// s-registers on the stack. Returns what the game leaves in v0 (the last Y byte, the last row's K pointer slot with
// no pixels, or the converter with no rows).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21DB58, YcckCmykConvert, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1);
    uint32_t row = arg(ctx, 2), out = arg(ctx, 3);
    int32_t rows = static_cast<int32_t>(reg(ctx, 8));
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {18, 0x70}, {17, 0x80}, {19, 0x60}, {20, 0x50}, {21, 0x40}, {22, 0x30}, {23, 0x20}, {30, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);

    g.st32(frame.at(0), g.ld32(cinfo + 0x144u));
    const uint32_t conv = g.ld32(cinfo + 0x1C8u);
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t cbG = g.ld32(conv + 0x14u), crR = g.ld32(conv + 8u), cbB = g.ld32(conv + 0xCu), crG = g.ld32(conv + 0x10u);
    uint32_t result = conv;
    while (--rows >= 0)
    {
        const uint32_t y0 = g.ld32(g.ld32(in) + row * 4u);
        const uint32_t cb0 = g.ld32(g.ld32(in + 4u) + row * 4u);
        const uint32_t cr0 = g.ld32(g.ld32(in + 8u) + row * 4u);
        const uint32_t kSlot = g.ld32(in + 0xCu) + row * 4u;
        const uint32_t k0 = g.ld32(kSlot);
        uint32_t dst = g.ld32(out);
        ++row;
        out += 4u;
        result = kSlot;
        if (width == 0)
            continue;
        const uint32_t top = g.ld32(frame.at(0)) + 0xFFu; // range_limit + MAXJSAMPLE
        for (uint32_t col = 0; col < width; ++col, dst += 4u)
        {
            const uint32_t y = g.ld8(y0 + col), cb = g.ld8(cb0 + col), cr = g.ld8(cr0 + col);
            g.st8(dst, g.ld8(top - (y + g.ld32(crR + cr * 4u))));
            const uint64_t sum = g.ld64(cbG + cb * 8u) + g.ld64(crG + cr * 8u);
            g.st8(dst + 1u, g.ld8(top - (y + static_cast<uint32_t>(sum >> 16))));
            result = g.ld8(top - (y + g.ld32(cbB + cb * 4u)));
            g.st8(dst + 2u, static_cast<uint8_t>(result));
            g.st8(dst + 3u, g.ld8(k0 + col));
        }
    }
    ret(ctx, result);
}
