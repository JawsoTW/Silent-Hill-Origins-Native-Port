// 0x23C688 RasterRenderBlendedToCamera23C688(raster, pos): 0x23F668 RasterRenderToCamera with alpha: the same checks,
// clipping and video-memory path (the sprites drawn with blending on), and on the CPU path (switch table at 0x6AB280)
// every source pixel is tested or blended into the camera raster:
// - 32-bit sources (32-bit target): a pixel above 0x7F000000 is copied, any other is blended with alpha a = its top
//   byte (0..0x7F, 0x80 = 1.0): each byte becomes ((src * a + dst * (128 - a)) >> 7) & 0xFF, alpha included.
// - into 16-bit targets: a pixel whose top byte is above 0x7F is written as 1555 with the alpha bit set, any other
//   is blended with the 1555 target the same way per 5-bit channel (alpha bit: a * a + dst alpha * (128 - a) + 0x2000
//   has bit 14).
// - 16-bit (1555) sources and 16-bit palette entries are an alpha test: only pixels with bit 15 are written (to 32
//   bit as 0x80000000 | 8888, to 16 bit as they are).
// - 8 / 4-bit palettised sources as in 0x23F668 (CSM1 index swizzle, low nibble first), each entry handled as above,
//   with the raster locked for reading unless its flags byte +0x22 has bit 1. Same-size 32 / 16-bit pairs blend or
//   test; other pairs return 0. The registers the lock / unlock driver hooks see (a3, t0-t3) are set as the game
//   leaves them.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x23C688, RasterRenderBlendedToCamera23C688, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame frame(ctx, 0xF0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60};
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[kSave[i]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[kSave[i]], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x50)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto ldi = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    const uint32_t raster = reg(ctx, 4), pos = reg(ctx, 5);
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    if (g.ld8(record + 0x36u) & 6u)
        return finish(0);

    // the source rect {0, 0, w, h} at sp + 0x20 and the target rect {pos + camera x / y, w, h} at sp + 0x10
    const uint32_t src = frame.at(0x20), dst = frame.at(0x10);
    const uint32_t w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
    g.st32(src, 0);
    g.st32(src + 4, 0);
    g.st32(src + 8, w);
    g.st32(src + 0xC, h);
    const uint32_t camera = g.ld32(0x6B3F30u);
    g.st32(dst, g.ld32(pos) + static_cast<int16_t>(g.ld16(camera + 0x1Cu)));
    g.st32(dst + 8, w);
    g.st32(dst + 0xC, h);
    const uint32_t y = g.ld32(pos + 4u) + static_cast<int16_t>(g.ld16(camera + 0x1Eu));
    g.st32(dst + 4, y);
    setReg(ctx, 2, g.ld32(dst));
    setReg(ctx, 3, y);
    setReg(ctx, 8, w);
    setReg(ctx, 9, h);
    setReg(ctx, 10, pos);
    setReg(ctx, 30, src);
    call(rdram, ctx, runtime, 0x23BF60u, {src, dst, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(camera + 0x1Eu))), camera});
    if (reg(ctx, 2) == 0)
        return finish(1);
    const uint8_t type = g.ld8(raster + 0x20u);
    if (static_cast<uint32_t>(type - 1u) < 2u)
        return finish(0);
    const uint32_t target = g.ld32(gp - 0x7140u);
    const uint8_t targetType = g.ld8(target + 0x20u);
    setReg(ctx, 9, target);

    if (targetType == 2)
    {
        // upload in bands of up to 64 rows and draw each as a textured sprite
        uint32_t row = g.ld32(src + 4);
        const uint32_t end = row + g.ld32(src + 0xC);
        uint32_t top = g.ld32(dst + 4);
        setReg(ctx, 2, g.ld32(src + 0xC));
        setReg(ctx, 3, 2);
        call(rdram, ctx, runtime, 0x23B558u, {2u});
        constexpr uint32_t kUpload = 0x6B3F38u;
        auto slotAt = [&] { return kUpload + 4u * g.ld32(0x6B3F40u); };
        while (end != row)
        {
            const uint32_t left = end - row;
            const uint32_t more = 0x40u < left ? 1u : 0u;
            const uint32_t rows = more ? 0x40u : left;
            g.st32(src + 4, row);
            g.st32(src + 0xC, rows);
            const uint32_t step = rows - more; // one row overlaps the next band
            const uint32_t bottom = top + step;
            row += step;
            setReg(ctx, 2, step);
            setReg(ctx, 3, slotAt());
            call(rdram, ctx, runtime, 0x246F40u, {g.ld32(slotAt()), more});
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x228620u, {g.ld32(slotAt()), raster, src});
            setReg(ctx, 3, slotAt());
            call(rdram, ctx, runtime, 0x23C2D0u, {g.ld32(slotAt())});
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(slotAt()), 0u});
            const uint32_t x0 = g.ld32(dst);
            st<uint32_t>(rdram, frame.at(0), 1); // blending
            call(rdram, ctx, runtime, 0x23B9D0u,
                 {x0, top, x0 + g.ld32(dst + 8), bottom, 8u, 8u, (g.ld32(src + 8) << 4) - 8u, (g.ld32(src + 0xC) << 4) - 8u});
            top = bottom;
            const uint32_t next = g.ld32(0x6B3F40u) ^ 1u;
            g.st32(gp - 0x7130u, next);
            setReg(ctx, 2, next);
            setReg(ctx, 4, end - row);
        }
        setReg(ctx, 4, 0);
        setReg(ctx, 30, 1);
        call(rdram, ctx, runtime, 0x23BB70u, {});
        call(rdram, ctx, runtime, 0x326E90u, {});
        g.st32(record, g.ld32(record) + 1u);
        call(rdram, ctx, runtime, 0x326EE0u, {});
        const uint32_t uses = g.ld32(record + 4u) + 1u;
        g.st32(record + 4u, uses);
        if (uses == 1u)
        {
            setReg(ctx, 2, 1);
            setReg(ctx, 3, uses);
            call(rdram, ctx, runtime, 0x22E5F8u, {record});
        }
        return finish(1);
    }
    if (targetType != 0 && targetType != 4)
        return finish(0);

    // copy by the CPU
    if (g.ld32(target + 4u) == 0 || g.ld32(raster + 4u) == 0)
        return finish(0);
    const int32_t dx = ldi(dst) - static_cast<int16_t>(g.ld16(target + 0x1Cu));
    g.st32(dst, static_cast<uint32_t>(dx));
    const int32_t dstBytes = (ldi(target + 0x14u) + 7) >> 3;
    const int32_t srcDepth = ldi(raster + 0x14u);
    const int32_t dy = ldi(dst + 4) - static_cast<int16_t>(g.ld16(target + 0x1Eu));
    g.st32(dst + 4, static_cast<uint32_t>(dy));
    const int32_t srcBytes = (srcDepth + 7) >> 3;
    const uint32_t srcStride = g.ld32(raster + 0x18u);
    const int32_t width = ldi(dst + 8);
    uint32_t srcSkip; // pixels (4-bit: bytes) from the end of one source row to the start of the next
    if (srcDepth == 4)
        srcSkip = srcStride - static_cast<uint32_t>(width / 2) - (g.ld32(src) & (static_cast<uint32_t>(width) & 1u));
    else
        srcSkip = srcStride / static_cast<uint32_t>(srcBytes) - static_cast<uint32_t>(width);
    const uint32_t cam = g.ld32(0x6B3F30u);
    const uint32_t pair = static_cast<uint32_t>(dstBytes * 10 + srcBytes - 0x15);
    const uint32_t dstSkip = g.ld32(cam + 0x18u) / static_cast<uint32_t>(dstBytes) - static_cast<uint32_t>(width);
    g.st32(frame.at(0x30), srcSkip);
    g.st32(frame.at(0x34), dstSkip);
    if (pair >= 24u)
        return finish(0);
    const uint32_t sx = g.ld32(src), sy = g.ld32(src + 4);
    const uint32_t rowsTotal = g.ld32(dst + 0xC);
    auto swizzle = [](uint32_t b) { return (b & 0xE7u) | ((b & 0x10u) >> 1) | ((b & 8u) << 1); };
    // a 1555 pixel with its alpha bit, as 8888 (alpha 0x80)
    auto opaque32 = [](uint32_t c) { return 0x80000000u | ((c & 0x7C00u) << 9) | ((c & 0x3E0u) << 6) | ((c & 0x1Fu) << 3); };
    // a 32-bit pixel over a 32-bit one: above 0x7F000000 it is copied, else blended by its alpha byte
    auto over32 = [](uint32_t s, uint32_t d) {
        if (s > 0x7F000000u)
            return s;
        const uint32_t a = s >> 24, ia = 0x80u - a;
        auto mix = [&](int shift) { return ((((s >> shift) & 0xFFu) * a + ((d >> shift) & 0xFFu) * ia) & 0x7F80u); };
        return (mix(24) << 17) + (mix(16) << 9) + (mix(8) << 1) + (mix(0) >> 7);
    };
    // a 32-bit pixel over a 1555 one
    auto over16 = [](uint32_t s, uint32_t d) {
        const uint32_t top = s & 0xFF000000u;
        if (top > 0x7F000000u)
            return static_cast<uint16_t>(((s & 0xF80000u) >> 9) | ((s & 0xF800u) >> 6) | 0x8000u | ((s & 0xF8u) >> 3));
        const uint32_t a = top >> 24, ia = 0x80u - a;
        const uint32_t alpha = ((a * a + ((d & 0x8000u) >> 8) * ia + 0x2000u) & 0x4000u) << 1;
        const uint32_t b = (((s & 0xFF0000u) >> 16) * a + ((d & 0x7C00u) >> 7) * ia) & 0x7C00u;
        const uint32_t g = ((((s & 0xFF00u) >> 8) * a + ((d & 0x3E0u) >> 2) * ia) & 0x7C00u) >> 5;
        const uint32_t r = (((s & 0xFFu) * a + ((d & 0x1Fu) << 3) * ia) & 0x7C00u) >> 10;
        return static_cast<uint16_t>(alpha + b + g + r);
    };
    const uint32_t dstBase = g.ld32(cam + 4u) + g.ld32(cam + 0x18u) * static_cast<uint32_t>(dy) +
                             static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(dx);
    const uint32_t srcBase = g.ld32(raster + 4u) + srcStride * sy + static_cast<uint32_t>(srcBytes) * sx;

    const uint32_t label = g.ld32(0x6AB280u + 4u * pair);
    switch (label)
    {
    case 0x23C9F8u: // 32 over 32
    case 0x23CB70u: // 16 (alpha-tested) into 32
    case 0x23D4C8u: // 32 over 16
    case 0x23D66Cu: // 16 (alpha-tested) into 16
    {
        const uint32_t inSize = label == 0x23C9F8u || label == 0x23D4C8u ? 4u : 2u;
        const uint32_t outSize = label == 0x23C9F8u || label == 0x23CB70u ? 4u : 2u;
        uint32_t to = dstBase, from = srcBase;
        for (uint32_t n = rowsTotal; n != 0; --n)
        {
            for (uint32_t i = g.ld32(dst + 8); i != 0; --i, from += inSize, to += outSize)
            {
                if (label == 0x23C9F8u)
                {
                    const uint32_t c = g.ld32(from);
                    g.st32(to, c > 0x7F000000u ? c : over32(c, g.ld32(to)));
                }
                else if (label == 0x23D4C8u)
                {
                    const uint32_t c = g.ld32(from);
                    g.st16(to, (c & 0xFF000000u) > 0x7F000000u ? over16(c, 0) : over16(c, g.ld16(to)));
                }
                else if (const uint32_t c = g.ld16(from); c & 0x8000u)
                {
                    if (outSize == 4u)
                        g.st32(to, opaque32(c));
                    else
                        g.st16(to, static_cast<uint16_t>(c));
                }
            }
            from += g.ld32(frame.at(0x30)) * inSize;
            to += g.ld32(frame.at(0x34)) * outSize;
        }
        return finish(1);
    }
    case 0x23CC58u: // palettised into 32 bit
    case 0x23D728u: // palettised into 16 bit
        break;
    default: // 0x23C744: no such pair
        return finish(0);
    }

    // palettised sources (8-bit, or anything else up to 8 bits read as 4-bit)
    const bool out32 = label == 0x23CC58u;
    const uint32_t keep = (g.ld8(raster + 0x22u) >> 1) & 1u; // 1: already readable, no lock
    g.st32(frame.at(out32 ? 0x38 : 0x3C), keep);
    setReg(ctx, 9, cam);
    setReg(ctx, 10, srcStride);
    if (keep == 0)
        call(rdram, ctx, runtime, 0x2287C8u, {raster, 0u, 2u});
    const uint32_t cam2 = g.ld32(0x6B3F30u);
    uint32_t to = g.ld32(cam2 + 4u) + g.ld32(cam2 + 0x18u) * static_cast<uint32_t>(ldi(dst + 4)) +
                  static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(ldi(dst));
    const uint32_t pal = g.ld32(raster + 8u);
    const bool pal16 = (g.ld8(raster + 0x23u) & 0xFu) == 1u;
    const uint32_t x = g.ld32(src);
    const uint32_t rowStart = g.ld32(raster + 0x18u) * g.ld32(src + 4);
    auto entry = [&](uint32_t index) { return pal16 ? g.ld16(pal + 2u * index) : g.ld32(pal + 4u * index); };
    // a3 and t0-t3 as the game leaves them (the unlock hook sees them); a3 = 8 from the depth check
    enum { A3, T0, T1, T2, T3 };
    uint64_t r[5] = {sext(8u), reg64(ctx, 8), reg64(ctx, 9), reg64(ctx, 10), reg64(ctx, 11)};
    auto set = [&](int i, uint32_t v) { r[i] = sext(v); };
    enum Where { Plain, Single, Pair }; // a pixel of an 8-bit row, a 4-bit row's odd first / last one, or a pair's
    auto put = [&](uint32_t c, Where where) { // one pixel from a palette entry, then the next target pixel
        if (out32)
        {
            if (pal16)
            {
                if (c & 0x8000u)
                    g.st32(to, opaque32(c));
            }
            else
            {
                const uint32_t d = g.ld32(to);
                if (where != Single)
                    set(A3, c);
                else if (c <= 0x7F000000u)
                {
                    const uint32_t ia = 0x80u - (c >> 24);
                    set(T0, (d & 0xFFu) * ia);
                    set(T1, (d >> 24) * ia);
                    set(T2, ((d >> 16) & 0xFFu) * ia);
                    set(T3, ia);
                    set(A3, ((d >> 8) & 0xFFu) * ia);
                }
                g.st32(to, over32(c, d));
            }
            to += 4;
        }
        else
        {
            if (pal16)
            {
                if (c & 0x8000u)
                    g.st16(to, static_cast<uint16_t>(c));
            }
            else
            {
                const uint32_t d = g.ld16(to), top = c & 0xFF000000u;
                const uint32_t a = top >> 24, ia = 0x80u - a;
                if (where == Single)
                    set(T1, top);
                if (top <= 0x7F000000u)
                {
                    if (where != Single)
                        set(T3, ((d & 0x8000u) >> 8) * ia + 0x2000u);
                    else
                    {
                        set(T1, a);
                        set(T2, ((d & 0x7C00u) >> 7) * ia);
                        set(T0, (((c & 0xFF0000u) >> 16) * a + ((d & 0x7C00u) >> 7) * ia) & 0x7C00u);
                        set(A3, ((d & 0x3E0u) >> 2) * ia);
                    }
                }
                g.st16(to, over16(c, d));
            }
            to += 2;
        }
    };
    const uint32_t rows = g.ld32(dst + 0xC);
    if (srcDepth == 8)
    {
        uint32_t from = g.ld32(raster + 4u) + rowStart + static_cast<uint32_t>(srcBytes) * x;
        for (uint32_t n = rows; n != 0; --n)
        {
            if (out32 && !pal16 && g.ld32(dst + 8) != 0)
            {
                set(T3, 0xFF000000u);
                set(T1, 0xFF0000u);
            }
            for (uint32_t i = g.ld32(dst + 8); i != 0; --i)
                put(entry(swizzle(g.ld8(from++))), Plain);
            to += g.ld32(frame.at(0x34)) * (out32 ? 4u : 2u);
            from += g.ld32(frame.at(0x30));
        }
    }
    else
    {
        uint32_t from = g.ld32(raster + 4u) + rowStart + static_cast<uint32_t>(static_cast<int32_t>(x) >> 1);
        if (out32 && pal16 && rows != 0)
            set(A3, 0x80000000u);
        for (uint32_t n = rows; n != 0; --n)
        {
            int32_t left = ldi(dst + 8);
            if (g.ld32(src) & 1u)
            {
                put(entry(g.ld8(from) >> 4), Single);
                ++from;
                --left;
            }
            if (left >= 2 && out32 && !pal16)
            {
                set(T3, 0xFF000000u);
                set(T1, 0xFF0000u);
            }
            while (left >= 2)
            {
                put(entry(g.ld8(from) & 0xFu), Pair);
                put(entry(g.ld8(from) >> 4), Pair);
                left -= 2;
                ++from;
            }
            if (left > 0)
                put(entry(g.ld8(from) & 0xFu), Single);
            to += g.ld32(frame.at(0x34)) * (out32 ? 4u : 2u);
            from += g.ld32(frame.at(0x30));
        }
    }
    for (int i = 0; i < 5; ++i)
        setReg64(ctx, 7 + i, r[i]);
    if (g.ld32(frame.at(out32 ? 0x38 : 0x3C)) == 0)
        call(rdram, ctx, runtime, 0x2282C0u, {raster});
    finish(1);
}
