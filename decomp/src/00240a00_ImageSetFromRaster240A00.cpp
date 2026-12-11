// 0x240A00 ImageSetFromRaster240A00(image, raster): RwImageSetFromRaster for the PS2 driver: copies the raster's
// pixels into the image, converting them. The raster is locked for reading (0x2287C8(raster, 0, 2)) unless byte +0x22
// bit 1 says it already is, and a palettized raster's palette too (0x2284C0(raster, 2)) unless bit 3; both are
// unlocked again at the end (0x228340 / 0x2282C0). Returns 1, or 0 for a combination it cannot convert.
// - 4-bit image: a PAL4 raster (format byte +0x23 bit 0x40): the 16 palette colours converted to RGBA (palette format
//   +0x23 & 0xF: 1 = 1555, 5 = 8888, else left), the pixels unpacked to one index per byte (low nibble first, the
//   raster's x +0x1C giving the starting nibble).
// - 8-bit image: the same for a PAL4 raster; a PAL8 raster (bit 0x20): its 256 colours converted in the GS's CSM1
//   order (index bits 3 / 4 swapped through the table at 0x6AB3A0), the rows copied (0x1D7F70).
// - 32-bit image: by format (+0x23 & 0x6F, the game's switch table at 0x6AB3D0): PAL4 / PAL8 with 1555 or 8888
//   palettes looked up per pixel, 1555, 888 and 8888 pixels converted.
// 1555 -> RGBA: +2 = (c >> 7) & 0xF8, +1 = (c >> 2) & 0xF8, +0 = (c << 3) & 0xF8, +3 = 0xFF if bit 15 else 0;
// 8888 -> RGBA: bytes 2, 1, 0 kept, alpha = (c & 0xFF000000) / 0x808080 (the PS2's 0-0x80 alpha doubled).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x240A00, ImageSetFromRaster240A00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    for (int i = 0; i < 7; ++i) // s0 at 0x70 ... s6 at 0x10
        std::memcpy(&rdram[frame.at(0x10u * (7 - i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto R = [&](int n, uint32_t v) { setReg(ctx, n, v); };
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 7; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(0x10u * (7 - i))], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        R(2, result);
        ctx->pc = reg(ctx, 31);
    };
    constexpr uint32_t kCsm1 = 0x6AB3A0u; // index bits 3 / 4 swapped: (i & 0xE7) | kCsm1[(i >> 3) & 3]
    // a 1555 colour into RGBA at dst; the registers named as the game's loop leaves them
    auto put1555 = [&](uint32_t c, uint32_t dst, int rR, int rG, int rB, int rA, uint32_t alphaOn) {
        const uint32_t r = (c >> 7) & 0xF8u, gr = (c >> 2) & 0xF8u, b = (c << 3) & 0xFFFFFFF8u;
        g.st8(dst + 2u, static_cast<uint8_t>(r));
        g.st8(dst + 1u, static_cast<uint8_t>(gr));
        g.st8(dst + 0u, static_cast<uint8_t>(b));
        g.st8(dst + 3u, (c & 0x8000u) ? static_cast<uint8_t>(alphaOn) : 0u);
        R(rR, r);
        R(rG, gr);
        R(rB, b);
        R(rA, c & 0x8000u);
    };
    // an 8888 colour into RGBA at dst
    auto put8888 = [&](uint32_t c, uint32_t dst, int rHi, int rMid, int rQ) {
        const uint32_t q = (c & 0xFF000000u) / 0x808080u;
        ctx->lo = sext(q);
        ctx->hi = sext((c & 0xFF000000u) % 0x808080u);
        g.st8(dst + 2u, static_cast<uint8_t>(c >> 16));
        g.st8(dst + 1u, static_cast<uint8_t>(c >> 8));
        g.st8(dst + 0u, static_cast<uint8_t>(c));
        g.st8(dst + 3u, static_cast<uint8_t>(q));
        R(rHi, c >> 16);
        R(rMid, c >> 8);
        R(rQ, q);
    };
    auto csm1 = [&](uint32_t i) { return (i & 0xE7u) | g.ld32(kCsm1 + ((i >> 1) & 0xCu)); };

    const uint32_t image = reg(ctx, 4), raster = reg(ctx, 5);
    setReg64(ctx, 17, reg64(ctx, 5));
    setReg64(ctx, 20, reg64(ctx, 4));
    const uint32_t wasLocked = (g.ld8(raster + 0x22u) & 2u) != 0 ? 1u : 0u;
    R(21, wasLocked);
    R(22, 0);
    uint32_t paletteWasLocked = 0;
    if (!wasLocked)
    {
        call(rdram, ctx, runtime, 0x2287C8u, {raster, 0u, 2u});
        if (reg(ctx, 2) == 0)
            return finish(0);
    }
    if (g.ld8(raster + 0x23u) & 0x60u)
    {
        paletteWasLocked = (g.ld8(raster + 0x22u) & 8u) != 0 ? 1u : 0u;
        R(22, paletteWasLocked);
        if (!paletteWasLocked)
        {
            call(rdram, ctx, runtime, 0x2284C0u, {raster, 2u});
            if (reg(ctx, 2) == 0)
                return finish(0);
        }
    }
    auto cleanup = [&](uint32_t result) { // unlock what this locked
        R(2, g.ld8(raster + 0x23u) & 0x60u);
        if ((g.ld8(raster + 0x23u) & 0x60u) && !paletteWasLocked)
            call(rdram, ctx, runtime, 0x228340u, {raster});
        if (!wasLocked)
            call(rdram, ctx, runtime, 0x2282C0u, {raster});
        finish(result);
    };

    const uint32_t depth = g.ld32(image + 0xCu);
    R(3, depth);
    R(2, 8);
    uint32_t src = g.ld32(raster + 4u), dst = g.ld32(image + 0x14u);
    const uint32_t imagePalette = g.ld32(image + 0x18u);
    R(18, src);
    R(19, dst);
    R(7, imagePalette);
    auto nextRow = [&](uint32_t row) { // the row pointers stepped by the strides
        R(4, g.ld32(image + 0x10u));
        R(16, row);
        R(3, g.ld32(raster + 0x18u));
        R(2, static_cast<int32_t>(row) < static_cast<int32_t>(g.ld32(raster + 0x10u)) ? 1u : 0u);
        dst += g.ld32(image + 0x10u);
        R(19, dst);
        src += g.ld32(raster + 0x18u);
        R(18, src);
    };
    // the 16 colours of a PAL4 palette, for 4- and 8-bit images
    auto palette16 = [&](uint32_t format) {
        R(2, 1);
        R(3, format);
        if (format == 1u)
        {
            uint32_t from = g.ld32(raster + 8u), to = imagePalette;
            R(10, 0xFFFFFFF8u);
            R(9, 0xFF);
            for (int32_t i = 15; i >= 0; --i)
            {
                put1555(g.ld16(from), to, 2, 4, 5, 3, 0xFFu);
                to += 4u;
                from += 2u;
            }
            R(8, 0xFFFFFFFFu);
            R(6, from);
            R(7, to);
            return;
        }
        R(2, 5);
        R(6, 0x800000u);
        if (format == 5u)
        {
            uint32_t from = g.ld32(raster + 8u), to = imagePalette;
            R(11, 0xFF000000u);
            R(6, 0x808080u);
            R(10, 0);
            for (int32_t i = 15; i >= 0; --i)
            {
                const uint32_t c = g.ld32(from);
                R(4, c);
                from += 4u;
                put8888(c, to, 5, 2, 3);
                to += 4u;
            }
            R(8, 0xFFFFFFFFu);
            R(9, from);
            R(7, to);
        }
    };
    // index rows: one 4-bit index per byte
    auto unpackRows = [&] {
        const uint32_t height = g.ld32(raster + 0x10u);
        R(2, height);
        R(16, 0);
        if (static_cast<int32_t>(height) <= 0)
            return;
        for (uint32_t row = 0; static_cast<int32_t>(row) < static_cast<int32_t>(g.ld32(raster + 0x10u));)
        {
            R(11, row + 1u);
            uint32_t from = src, to = dst, x = 0;
            R(4, from);
            R(3, to);
            R(8, 0);
            R(2, g.ld32(raster + 0xCu));
            while (static_cast<int32_t>(x) < static_cast<int32_t>(g.ld32(raster + 0xCu)))
            {
                uint32_t v;
                if (((x + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(raster + 0x1Cu)))) & 1u) == 0)
                    v = g.ld8(from) & 0xFu;
                else
                    v = g.ld8(from++) >> 4;
                g.st8(to, static_cast<uint8_t>(v));
                ++x;
                ++to;
                R(8, x);
                R(4, from);
                R(3, to);
                R(2, static_cast<int32_t>(x) < static_cast<int32_t>(g.ld32(raster + 0xCu)) ? 1u : 0u);
            }
            row = row + 1u;
            nextRow(row);
        }
    };

    if (depth == 4u || depth == 8u)
    {
        const uint32_t format = g.ld8(raster + 0x23u);
        if (depth == 8u)
            R(4, format);
        R(3, depth == 8u ? format & 0x60u : format);
        if (depth == 8u && (format & 0x60u) == 0x20u)
        {
            // PAL8: 256 colours in CSM1 order, then the rows as they are
            const uint32_t pf = format & 0xFu;
            R(3, pf);
            R(2, 1);
            if (pf == 1u)
            {
                const uint32_t from = g.ld32(raster + 8u);
                uint32_t to = imagePalette;
                R(6, from);
                R(11, kCsm1);
                R(10, 0xFFFFFFF8u);
                R(9, 0xFF);
                for (uint32_t i = 0; i < 0x100u; ++i)
                {
                    put1555(g.ld16(csm1(i) * 2u + from), to, 3, 2, 5, 4, 0xFFu);
                    to += 4u;
                }
                R(8, 0x100);
                R(2, 0);
                R(7, to);
            }
            else if (pf == 5u)
            {
                const uint32_t from = g.ld32(raster + 8u);
                uint32_t to = imagePalette;
                R(9, 0x808080u);
                R(10, from);
                R(13, kCsm1);
                R(12, 0xFF000000u);
                R(11, 0);
                for (uint32_t i = 0; i < 0x100u; ++i)
                {
                    const uint32_t c = g.ld32(csm1(i) * 4u + from);
                    R(2, c);
                    put8888(c, to, 5, 3, 4);
                    to += 4u;
                }
                R(8, 0x100);
                R(6, 0);
                R(7, to);
            }
            else
                R(2, 0x6B0000u);
            const uint32_t height = g.ld32(raster + 0x10u);
            R(2, height);
            R(16, 0);
            for (uint32_t row = 0; static_cast<int32_t>(row) < static_cast<int32_t>(row == 0 ? height : g.ld32(raster + 0x10u));)
            {
                ++row;
                R(16, row);
                call(rdram, ctx, runtime, 0x1D7F70u, {dst, src, g.ld32(raster + 0xCu)});
                R(3, g.ld32(image + 0x10u));
                R(4, g.ld32(raster + 0x18u));
                R(2, static_cast<int32_t>(row) < static_cast<int32_t>(g.ld32(raster + 0x10u)) ? 1u : 0u);
                dst += g.ld32(image + 0x10u);
                R(19, dst);
                src += g.ld32(raster + 0x18u);
                R(18, src);
            }
            return cleanup(1);
        }
        if (depth == 4u ? (format & 0x40u) == 0 : (format & 0x60u) != 0x40u)
        {
            R(2, 1);
            return cleanup(0);
        }
        // PAL4
        palette16(format & 0xFu);
        unpackRows();
        return cleanup(1);
    }
    if (depth != 32u)
        return cleanup(0);

    // a 32-bit image
    const uint32_t height = g.ld32(raster + 0x10u);
    R(2, height);
    R(16, 0);
    uint32_t format = g.ld8(raster + 0x23u);
    R(10, format);
    R(5, height);
    for (uint32_t row = 0; static_cast<int32_t>(row) < static_cast<int32_t>(height);)
    {
        const uint32_t kind = format & 0x6Fu;
        R(3, kind);
        R(2, kind < 0x46u ? 1u : 0u);
        R(6, dst);
        const uint32_t width = g.ld32(raster + 0xCu);
        auto pixels = [&] { return static_cast<int32_t>(g.ld32(raster + 0xCu)); };
        const int32_t x0 = static_cast<int16_t>(g.ld16(raster + 0x1Cu));
        uint32_t to = dst, x = 0;
        bool known = true;
        auto endPixel = [&] {
            ++x;
            to += 4u;
            R(8, x);
            R(6, to);
            R(2, static_cast<int32_t>(x) < pixels() ? 1u : 0u);
        };
        switch (kind)
        {
        case 0x40: // PAL4, 1555 palette
        case 0x41:
        {
            const uint32_t palette = g.ld32(raster + 8u);
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(9, palette);
            R(7, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(12, 0xFFFFFFF8u);
            R(10, 0xFF);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t index = ((x + static_cast<uint32_t>(x0)) & 1u) == 0 ? g.ld8(from) & 0xFu : g.ld8(from++) >> 4;
                R(7, from);
                put1555(g.ld16(index * 2u + palette), to, 3, 2, 4, 5, 0xFFu);
                endPixel();
            }
            break;
        }
        case 0x45: // PAL4, 8888 palette
        {
            const uint32_t palette = g.ld32(raster + 8u);
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(12, palette);
            R(9, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(7, 0x808080u);
            R(13, 0xFF000000u);
            R(10, 0);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t index = ((x + static_cast<uint32_t>(x0)) & 1u) == 0 ? g.ld8(from) & 0xFu : g.ld8(from++) >> 4;
                R(9, from);
                const uint32_t c = g.ld32(index * 4u + palette);
                R(5, c);
                put8888(c, to, 4, 2, 3);
                endPixel();
            }
            break;
        }
        case 0x20: // PAL8, 1555 palette
        case 0x21:
        {
            const uint32_t palette = g.ld32(raster + 8u);
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(9, palette);
            R(7, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(13, 0xFFFFFFF8u);
            R(12, kCsm1);
            R(10, 0xFF);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t index = g.ld8(from++);
                R(7, from);
                put1555(g.ld16(csm1(index) * 2u + palette), to, 4, 3, 5, 2, 0xFFu);
                endPixel();
            }
            break;
        }
        case 0x25: // PAL8, 8888 palette
        {
            const uint32_t palette = g.ld32(raster + 8u);
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(12, palette);
            R(9, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(7, 0x808080u);
            R(14, kCsm1);
            R(13, 0xFF000000u);
            R(10, 0);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t index = g.ld8(from++);
                R(9, from);
                const uint32_t c = g.ld32(csm1(index) * 4u + palette);
                R(5, c);
                put8888(c, to, 3, 2, 4);
                endPixel();
            }
            break;
        }
        case 0x00: // 1555
        case 0x01:
        {
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(7, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(10, 0xFFFFFFF8u);
            R(9, 0xFF);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t c = g.ld16(from);
                from += 2u;
                R(7, from);
                put1555(c, to, 3, 4, 5, 2, 0xFFu);
                endPixel();
            }
            break;
        }
        case 0x06: // 888
        {
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(7, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(9, 0xFF);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t c = g.ld8(from) | (g.ld8(from + 1u) << 8) | (g.ld8(from + 2u) << 16);
                g.st8(to + 3u, 0xFFu);
                R(4, g.ld8(from + 2u) << 16);
                from += 3u;
                R(7, from);
                g.st8(to + 1u, static_cast<uint8_t>(c >> 8));
                g.st8(to + 2u, static_cast<uint8_t>(c >> 16));
                g.st8(to + 0u, static_cast<uint8_t>(c));
                R(3, c);
                R(5, c >> 16);
                endPixel();
            }
            break;
        }
        case 0x05: // 8888
        {
            uint32_t from = src;
            R(2, width);
            R(11, row + 1u);
            R(9, from);
            R(8, 0);
            if (static_cast<int32_t>(width) <= 0)
                break;
            R(7, 0x808080u);
            R(12, 0xFF000000u);
            R(10, 0);
            while (static_cast<int32_t>(x) < pixels())
            {
                const uint32_t c = g.ld32(from);
                from += 4u;
                R(9, from);
                R(4, c);
                put8888(c, to, 5, 2, 3);
                endPixel();
            }
            break;
        }
        default:
            if (kind < 0x46u) // through the table to its default label
            {
                R(2, 0x6AB3D0u);
                R(3, 0x6AB3D0u + 4u * kind);
                R(4, 0x24138Cu);
            }
            known = false;
            break;
        }
        if (!known)
            return cleanup(0);
        if (static_cast<int32_t>(width) > 0)
        {
            format = g.ld8(raster + 0x23u);
            R(10, format);
            R(5, g.ld32(raster + 0x10u));
        }
        row = row + 1u;
        R(2, g.ld32(image + 0x10u));
        R(16, row);
        R(3, g.ld32(raster + 0x18u));
        R(4, static_cast<int32_t>(row) < static_cast<int32_t>(reg(ctx, 5)) ? 1u : 0u);
        dst += g.ld32(image + 0x10u);
        R(19, dst);
        src += g.ld32(raster + 0x18u);
        R(18, src);
        if (static_cast<int32_t>(row) >= static_cast<int32_t>(reg(ctx, 5)))
            break;
    }
    cleanup(1);
}
