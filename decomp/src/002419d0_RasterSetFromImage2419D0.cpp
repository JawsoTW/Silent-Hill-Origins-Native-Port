// 0x2419D0 RasterSetFromImage2419D0(raster, image) (fills a non-palette raster from an image, row by row): the raster
// has +4 pixels, +0xC width, +0x10 height, +0x18 stride and the format in +0x23 (& 0x6F: 0 / 1 = 1555 16-bit,
// 5 = 8888 32-bit, 6 = 888 24-bit, anything else fails); the image +0xC depth, +0x10 stride, +0x14 pixels and +0x18
// palette. A 4- or 8-bit image goes through its palette (one index byte per pixel), and after each row the row's
// cache lines are written back (0x321B90(row, row + stride + 0x7F)); a 32-bit image is read directly (4 bytes a
// pixel). 16-bit pixels keep the top 5 bits of each colour and alpha bit 7; 24-bit ones are the three colour bytes;
// 32-bit ones keep the colours, with alpha * 0x808081 >> 24 (about half). Other depths return 0; done returns 1.
// The raster's width, height and format are read again as the game does (each pixel / row), so rows that overlap the
// raster's header behave the same.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2419D0, RasterSetFromImage2419D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    static const uint32_t kAt[6] = {0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 6; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ret(ctx, v0);
    };
    const uint32_t raster = reg(ctx, 4), image = reg(ctx, 5);
    auto width = [&]() { return static_cast<int32_t>(g.ld32(raster + 0xCu)); };
    auto height = [&]() { return static_cast<int32_t>(g.ld32(raster + 0x10u)); };
    auto format = [&]() { return g.ld8(raster + 0x23u) & 0x6Fu; };
    // 1555 from 8-bit r, g, b, a
    auto to16 = [](uint32_t r, uint32_t gr, uint32_t b, uint32_t a)
    {
        return static_cast<uint16_t>((r >> 3) | ((gr << 2) & 0x3E0u) | ((b << 7) & 0x7C00u) | ((a << 8) & 0x8000u));
    };
    auto to32 = [](uint32_t r, uint32_t gr, uint32_t b, uint32_t a)
    {
        return (b << 16) | (gr << 8) | r | ((a * 0x808081u) & 0xFF000000u);
    };
    const int32_t depth = static_cast<int32_t>(g.ld32(image + 0xCu));
    uint32_t dst = g.ld32(raster + 4u);
    uint32_t src = g.ld32(image + 0x14u);

    if (depth == 4 || depth == 8) // through the palette
    {
        const uint32_t palette = g.ld32(image + 0x18u);
        // what the register arguments a2-t3 hold at each write-back call
        uint64_t a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10);
        const uint64_t t3 = reg64(ctx, 11);
        if (height() <= 0)
            return finish(1);
        int32_t row = 0;
        do
        {
            const uint32_t fmt = format();
            uint32_t n = 0;
            if (fmt == 5)
            {
                t0 = sext(dst);
                if (width() > 0)
                {
                    t1 = 0x808081u;
                    t2 = 0xFFFFFFFFFF000000ull;
                    do
                    {
                        const uint32_t e = palette + 4u * g.ld8(src + n);
                        ++n;
                        a2 = g.ld8(e);
                        g.st32(static_cast<uint32_t>(t0), to32(g.ld8(e), g.ld8(e + 1u), g.ld8(e + 2u), g.ld8(e + 3u)));
                        t0 = sext(static_cast<uint32_t>(t0) + 4u);
                    } while (static_cast<int32_t>(n) < width());
                }
            }
            else if (fmt == 6)
            {
                a2 = sext(dst);
                if (width() > 0)
                {
                    t0 = 0xFFFFFFFF80000000ull;
                    do
                    {
                        const uint32_t e = palette + 4u * g.ld8(src + n);
                        ++n;
                        const uint32_t at = static_cast<uint32_t>(a2);
                        const uint8_t r = g.ld8(e), gr = g.ld8(e + 1u), b = g.ld8(e + 2u);
                        g.st8(at, r);
                        g.st8(at + 1u, gr);
                        g.st8(at + 2u, b);
                        a2 = sext(at + 3u);
                    } while (static_cast<int32_t>(n) < width());
                }
            }
            else if (fmt < 2)
            {
                t0 = sext(dst);
                if (width() > 0)
                    do
                    {
                        const uint32_t e = palette + 4u * g.ld8(src + n);
                        ++n;
                        const uint32_t a = g.ld8(e + 3u);
                        a2 = (a << 8) & 0x8000u;
                        g.st16(static_cast<uint32_t>(t0), to16(g.ld8(e), g.ld8(e + 1u), g.ld8(e + 2u), a));
                        t0 = sext(static_cast<uint32_t>(t0) + 2u);
                    } while (static_cast<int32_t>(n) < width());
            }
            else
                return finish(0);
            a3 = n;
            const uint32_t stride = g.ld32(raster + 0x18u);
            setReg64(ctx, 6, a2);
            setReg64(ctx, 7, a3);
            setReg64(ctx, 8, t0);
            setReg64(ctx, 9, t1);
            setReg64(ctx, 10, t2);
            setReg64(ctx, 11, t3);
            call(rdram, ctx, runtime, 0x321B90u, {dst, dst + stride + 0x7Fu}); // write the row back from the cache
            ++row;
            dst += g.ld32(raster + 0x18u);
            src += g.ld32(image + 0x10u);
        } while (row < height());
        return finish(1);
    }
    if (depth != 0x20)
        return finish(0);

    int32_t rows = height(); // t1: read again only after a row with pixels
    if (rows <= 0)
        return finish(1);
    int32_t row = 0;
    do
    {
        const uint32_t fmt = format();
        uint32_t at = src;
        if (fmt == 5)
        {
            if (width() > 0)
            {
                uint32_t out = dst, n = 0;
                do
                {
                    ++n;
                    g.st32(out, to32(g.ld8(at), g.ld8(at + 1u), g.ld8(at + 2u), g.ld8(at + 3u)));
                    at += 4u;
                    out += 4u;
                } while (static_cast<int32_t>(n) < width());
                rows = height();
            }
        }
        else if (fmt == 6)
        {
            if (width() > 0)
            {
                uint32_t out = dst, n = 0;
                do
                {
                    ++n;
                    const uint8_t r = g.ld8(at), gr = g.ld8(at + 1u), b = g.ld8(at + 2u);
                    g.st8(out, r);
                    g.st8(out + 1u, gr);
                    g.st8(out + 2u, b);
                    at += 4u;
                    out += 3u;
                } while (static_cast<int32_t>(n) < width());
                rows = height();
            }
        }
        else if (fmt < 2)
        {
            if (width() > 0)
            {
                uint32_t out = dst, n = 0;
                do
                {
                    ++n;
                    g.st16(out, to16(g.ld8(at), g.ld8(at + 1u), g.ld8(at + 2u), g.ld8(at + 3u)));
                    at += 4u;
                    out += 2u;
                } while (static_cast<int32_t>(n) < width());
                rows = height();
            }
        }
        else
            return finish(0);
        ++row;
        dst += g.ld32(raster + 0x18u);
        src += g.ld32(image + 0x10u);
    } while (row < rows);
    finish(1);
}
