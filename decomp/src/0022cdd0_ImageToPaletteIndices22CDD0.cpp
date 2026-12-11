// 0x22CDD0 ImageToPaletteIndices22CDD0(dst, dstStride, dstDepth, one, quant, image) (RenderWare's quantiser: turns
// an image's pixels into palette indices). Each pixel's colour (0x22BD80, from the image's palette at +0x18 for an
// 8- or 4-bit image, one byte per pixel either way, or from the 32-bit pixel) is looked up in the colour tree
// (0x22CAB8(*(quant + 0x4000), colour, depth at gp - 0x7C08)). With dstDepth 4 and one == 1 the indices are packed
// two to a byte (even pixels the low nibble, odd ones the high nibble, the other nibble kept); otherwise one byte
// each. Image: +4 width, +8 height, +0xC depth, +0x10 stride, +0x14 pixels. Rows go from the image's pixels and dst,
// each moving on by its stride. A source depth other than 4 / 8 / 32 does nothing.
// v0 is what the game leaves there: -1 for no rows; after rows 0 (packed) or the last index (bytes), or a stride
// when the last row is empty; for an unknown depth 1, 4 or 0x20 (the compare left in it).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22CDD0, ImageToPaletteIndices22CDD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kSave[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7, fp
    auto saved = [](int i) { return i < 8 ? 16 + i : 30; };
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[saved(i)], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[saved(i)], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // the s registers as the game keeps them: callees save them where later stack reads can see them
    auto s = [&](int n, uint32_t v) { setReg64(ctx, 16 + n, sext(v)); };
    uint32_t dst = reg(ctx, 4);
    const uint32_t dstStride = reg(ctx, 5), dstDepth = reg(ctx, 6), one = reg(ctx, 7), quant = reg(ctx, 8);
    const uint64_t image64 = reg64(ctx, 9);
    const uint32_t image = static_cast<uint32_t>(image64);
    const uint32_t gp = reg(ctx, 28);
    setReg64(ctx, 30, image64);
    const uint32_t srcStride = g.ld32(image + 0x10u);
    g.st32(frame.at(0), dstStride);
    g.st32(frame.at(8), srcStride);
    g.st32(frame.at(4), quant);
    uint32_t src = g.ld32(image + 0x14u);

    const bool packed = dstDepth == 4u && one == 1u;
    const int32_t depth = static_cast<int32_t>(g.ld32(image + 0xCu));
    bool indexed;
    if (depth == 8)
        indexed = true;
    else if (depth < 9)
    {
        if (depth != 4)
            return finish(packed ? 1u : 4u);
        indexed = true;
    }
    else
    {
        if (depth != 0x20)
            return finish(0x20u);
        indexed = false;
    }

    const uint32_t palette = g.ld32(image + 0x18u);
    if (indexed)
        g.st32(frame.at(packed ? 0xCu : 0x10u), palette);
    uint32_t rowsLeft = g.ld32(image + 8u) - 1u;
    if (rowsLeft == 0xFFFFFFFFu)
        return finish(~0ull);
    s(7, 0xFFFFFFFFu);
    uint64_t v0 = 0;
    for (;;)
    {
        const uint32_t width = g.ld32(image + 4u);
        s(6, rowsLeft - 1u);
        s(5, src + srcStride);
        s(4, dst + dstStride);
        s(3, src);
        s(0, dst);
        v0 = indexed ? srcStride : dstStride; // what an empty row leaves in v0
        uint32_t from = src, to = dst;
        auto lookup = [&](uint32_t colourAt) // the colour, then its index
        {
            const uint64_t colour = (call(rdram, ctx, runtime, 0x22BD80u, {colourAt}), reg64(ctx, 2));
            if (!indexed)
                s(3, from);
            setReg64(ctx, 5, colour);
            setReg(ctx, 6, g.ld32(gp - 0x7C08u));
            setReg(ctx, 4, g.ld32(g.ld32(frame.at(4)) + 0x4000u));
            call(rdram, ctx, runtime, 0x22CAB8u);
            return reg64(ctx, 2);
        };
        if (packed)
        {
            s(1, width);
            s(2, 0);
            for (uint32_t n = 0; n < width; ++n)
            {
                uint32_t colourAt;
                if (indexed)
                {
                    colourAt = g.ld32(frame.at(0xC)) + 4u * g.ld8(from);
                    s(3, ++from);
                }
                else
                {
                    colourAt = from;
                    from += 4u;
                }
                const uint32_t index = static_cast<uint32_t>(lookup(colourAt));
                const uint8_t old = g.ld8(to);
                if (n & 1u)
                {
                    g.st8(to, static_cast<uint8_t>((old & 0xFu) | ((index & 0xFu) << 4)));
                    s(0, ++to);
                }
                else
                    g.st8(to, static_cast<uint8_t>((old & 0xF0u) | (index & 0xFu)));
                s(2, n + 1u);
                v0 = 0;
            }
        }
        else
        {
            uint32_t left = width - 1u;
            s(1, left);
            if (left != 0xFFFFFFFFu)
                s(2, 0xFFFFFFFFu);
            while (left != 0xFFFFFFFFu)
            {
                s(1, --left);
                uint32_t colourAt;
                if (indexed)
                {
                    colourAt = g.ld32(frame.at(0x10)) + 4u * g.ld8(from);
                    s(3, ++from);
                }
                else
                {
                    colourAt = from;
                    from += 4u;
                }
                v0 = lookup(colourAt);
                g.st8(to, static_cast<uint8_t>(v0));
                s(0, ++to);
            }
        }
        src += srcStride;
        dst += dstStride;
        if (rowsLeft-- == 0)
            break;
    }
    finish(v0);
}
