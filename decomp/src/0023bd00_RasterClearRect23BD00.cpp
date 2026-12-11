// 0x23BD00 RasterClearRect23BD00(unused, rect, colour) (fills a rectangle of the current raster, *(0x6B3F30),
// with one colour). rect: +0 x, +4 y, +8 w, +0xC h.
//   - Camera-like types 1 and 2 (+0x20): 0x23B558 sets the draw context up, then 0x23B848 draws a flat sprite
//     from (x, y) to (x + w, y + h) with the colour split into r, g, b, a (a 16-bit frame, +0x23 & 0xF = 1, takes
//     5:5:5:1 and scales each to 8 bits), z 0; 0x23BB70 puts the context back. Returns 1.
//   - Textures (types 0 and 4) with pixels: a 16-bit or 32-bit raster ((+0x14 depth + 7) >> 3 is 2 or 4) has the
//     colour written to w pixels of h rows from (x, y), the stride at +0x18. Returns 0 even then.
//   - Anything else returns 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x23BD00, RasterClearRect23BD00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };

    const uint32_t rect = reg(ctx, 5), colour = reg(ctx, 6);
    setReg64(ctx, 16, reg64(ctx, 5));
    setReg64(ctx, 17, reg64(ctx, 6));
    const uint32_t raster = g.ld32(0x6B3F30u);
    const uint32_t type = g.ld8(raster + 0x20u);
    setReg(ctx, 4, type);
    setReg(ctx, 5, raster);

    if (type == 1u || type == 2u)
    {
        call(rdram, ctx, runtime, 0x23B558u);
        const uint32_t now = g.ld32(0x6B3F30u);
        const uint32_t frameFormat = (static_cast<uint32_t>(g.ld8(now + 0x23u)) << 8) & 0xF00u;
        const uint32_t x = g.ld32(rect), y = g.ld32(rect + 4u);
        uint32_t r, gr, b, a;
        if (frameFormat == 0x100u) // 5:5:5:1
        {
            r = (colour & 0x1Fu) << 3;
            gr = (colour & 0x3E0u) >> 2;
            b = (colour & 0x7C00u) >> 7;
            a = (colour & 0x8000u) >> 8;
        }
        else
        {
            r = colour & 0xFFu;
            gr = (colour >> 8) & 0xFFu;
            b = (colour >> 16) & 0xFFu;
            a = colour >> 24;
        }
        g.st32(frame.at(0), colour); // z (only its use as a word on the stack) and blend 0
        g.st32(frame.at(8), 0);
        setReg64(ctx, 2, sext(now));
        setReg64(ctx, 3, frameFormat);
        setReg(ctx, 8, r);
        setReg(ctx, 9, gr);
        setReg(ctx, 10, b);
        setReg(ctx, 11, a);
        call(rdram, ctx, runtime, 0x23B848u, {x, y, x + g.ld32(rect + 8u), y + g.ld32(rect + 0xCu)});
        call(rdram, ctx, runtime, 0x23BB70u);
        return finish(1);
    }
    if (type != 0u && type != 4u)
        return finish(0);

    const uint32_t pixels = g.ld32(raster + 4u);
    if (pixels == 0)
        return finish(0);
    const int32_t bytes = static_cast<int32_t>(g.ld32(raster + 0x14u) + 7u) >> 3;
    if (bytes != 2 && bytes != 4)
        return finish(0);
    const uint32_t stride = g.ld32(raster + 0x18u);
    const uint32_t x = g.ld32(rect), y = g.ld32(rect + 4u), w = g.ld32(rect + 8u), h = g.ld32(rect + 0xCu);
    const uint32_t shift = bytes == 4 ? 2u : 1u;
    const uint32_t skip = ((stride >> shift) - w) << shift; // from a row's end to the next row's start
    uint32_t p = stride * y + pixels + (x << shift);
    for (uint32_t row = h; row != 0; --row)
    {
        for (uint32_t n = w; n != 0; --n)
        {
            if (bytes == 4)
                g.st32(p, colour);
            else
                g.st16(p, static_cast<uint16_t>(colour));
            p += 1u << shift;
        }
        p += skip;
    }
    finish(0);
}
