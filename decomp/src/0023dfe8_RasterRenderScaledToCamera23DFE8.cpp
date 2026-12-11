// 0x23DFE8 RasterRenderScaledToCamera23DFE8(raster, rect): 0x23C688 RasterRenderBlendedToCamera stretched to
// rect {x, y, w, h} (camera x / y added); 0x23C0A0 ClipBlitRects clips the target rect and cuts the source rect
// {0, 0, raster size} by the same share. Returns 0 / 1 as 0x23C688.
// - Video-memory camera (type 2): bands of up to 64 source rows (overlapping by one when more follow) are uploaded
//   as in 0x23F668 and drawn with blending from y = (band top << 16) to the next band's top, the band tops stepping
//   by (rows << 16) * target h / source h (16.16 fixed point, unsigned).
// - In-memory camera (type 0 / 4): nearest-pixel stretch with error terms: for each target pixel the error
//   starting at -target w grows by source w and every time it is above 0 it drops by target w and the source moves
//   one pixel on; rows the same with the heights (one error for the whole picture, starting at -target h). The
//   pixels themselves are blended / alpha-tested as in 0x23C688 (switch table at 0x6AB2E0); 4-bit sources count
//   source x in nibbles (low nibble first). The target pointer starts from the gp - 0x7140 word, rows step by the
//   stride of the raster at 0x6B3F30 (the same word in the game).
// The registers the lock / unlock driver hooks see (a3, t0-t3) are set as the game leaves them.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x23DFE8, RasterRenderScaledToCamera23DFE8, ps2x_decomp::Calls)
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
    const uint32_t raster = reg(ctx, 4), rect = reg(ctx, 5);
    g.st32(frame.at(0x30), raster);
    const uint32_t record = raster + g.ld32(0x6B416Cu);
    if (g.ld8(record + 0x36u) & 6u)
        return finish(0);

    // the source rect {0, 0, raster size} at sp + 0x20, the target rect at sp + 0x10
    const uint32_t src = frame.at(0x20), dst = frame.at(0x10);
    const uint32_t camera = g.ld32(0x6B3F30u);
    g.st32(src + 8, g.ld32(raster + 0xCu));
    g.st32(src + 0xC, g.ld32(raster + 0x10u));
    g.st32(src, 0);
    g.st32(src + 4, 0);
    const uint32_t x = g.ld32(rect) + static_cast<int16_t>(g.ld16(camera + 0x1Cu));
    g.st32(dst, x);
    const uint32_t y = g.ld32(rect + 4u) + static_cast<int16_t>(g.ld16(camera + 0x1Eu));
    g.st32(dst + 0xC, g.ld32(rect + 0xCu));
    g.st32(dst + 8, g.ld32(rect + 8u));
    g.st32(dst + 4, y);
    setReg(ctx, 2, x);
    setReg(ctx, 3, g.ld32(rect + 8u));
    setReg(ctx, 8, g.ld32(rect + 0xCu));
    setReg(ctx, 9, rect);
    call(rdram, ctx, runtime, 0x23C0A0u, {src, dst, y, camera});
    if (reg(ctx, 2) == 0)
        return finish(1);
    const uint8_t type = g.ld8(raster + 0x20u);
    if (static_cast<uint32_t>(type - 1u) < 2u)
        return finish(0);
    const uint32_t target = g.ld32(gp - 0x7140u);
    const uint8_t targetType = g.ld8(target + 0x20u);
    setReg(ctx, 8, target);

    if (targetType == 2)
    {
        // upload in bands of up to 64 source rows, each drawn stretched with blending
        uint32_t row = g.ld32(src + 4);
        const uint32_t srcH = g.ld32(src + 0xC), end = row + srcH;
        const uint32_t dstH = g.ld32(dst + 0xC);
        uint32_t top = g.ld32(dst + 4) << 16; // 16.16
        setReg(ctx, 2, srcH);
        setReg(ctx, 3, g.ld32(dst + 4));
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
            const uint32_t span = (step << 16) * dstH / srcH;
            row += step;
            setReg(ctx, 2, slotAt());
            setReg(ctx, 3, step);
            call(rdram, ctx, runtime, 0x246F40u, {g.ld32(slotAt())});
            const uint32_t bottom = top + span;
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x228620u, {g.ld32(slotAt()), raster, src});
            setReg(ctx, 3, slotAt());
            call(rdram, ctx, runtime, 0x23C2D0u, {g.ld32(slotAt())});
            setReg(ctx, 2, slotAt());
            call(rdram, ctx, runtime, 0x246AF8u, {g.ld32(slotAt()), 0u});
            const uint32_t x0 = g.ld32(dst);
            st<uint32_t>(rdram, frame.at(0), 1); // blending
            setReg(ctx, 2, 1);
            call(rdram, ctx, runtime, 0x23B9D0u,
                 {x0, top >> 16, x0 + g.ld32(dst + 8), bottom >> 16, 8u, 8u, (g.ld32(src + 8) << 4) - 8u,
                  (g.ld32(src + 0xC) << 4) - 8u});
            top = bottom;
            const uint32_t next = g.ld32(0x6B3F40u) ^ 1u;
            g.st32(gp - 0x7130u, next);
            setReg(ctx, 2, next);
            setReg(ctx, 4, end - row);
        }
        setReg(ctx, 4, 0);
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

    // stretch by the CPU
    if (g.ld32(target + 4u) == 0)
        return finish(0);
    const uint32_t srcPixels = g.ld32(raster + 4u);
    if (srcPixels == 0)
        return finish(0);
    const int32_t dstBytes = (ldi(target + 0x14u) + 7) >> 3;
    const int32_t dx = ldi(dst) - static_cast<int16_t>(g.ld16(target + 0x1Cu));
    g.st32(dst, static_cast<uint32_t>(dx));
    const int32_t dstW = ldi(dst + 8);
    const int32_t srcDepth = ldi(raster + 0x14u);
    const int32_t dstH = ldi(dst + 0xC);
    g.st32(frame.at(0x34), static_cast<uint32_t>(dstH));
    const int32_t srcBytes = (srcDepth + 7) >> 3;
    const int32_t dy = ldi(dst + 4) - static_cast<int16_t>(g.ld16(target + 0x1Eu));
    g.st32(dst + 4, static_cast<uint32_t>(dy));
    const int32_t srcH = ldi(src + 0xC), srcW = ldi(src + 8);
    g.st32(frame.at(0x38), static_cast<uint32_t>(srcH));
    g.st32(frame.at(0x3C), static_cast<uint32_t>(srcW));
    int32_t vErr = -dstH;
    uint32_t dstRow = g.ld32(target + 4u) + g.ld32(target + 0x18u) * static_cast<uint32_t>(dy) +
                      static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(dx);
    const uint32_t sx = g.ld32(src);
    uint32_t srcRow = srcPixels + g.ld32(raster + 0x18u) * g.ld32(src + 4);
    if (srcDepth != 4)
        srcRow += static_cast<uint32_t>(srcBytes) * sx;
    const uint32_t pair = static_cast<uint32_t>(dstBytes * 10 + srcBytes - 0x15);
    if (pair >= 24u)
        return finish(0);
    const uint32_t label = g.ld32(0x6AB2E0u + 4u * pair);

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
        const uint32_t gr = ((((s & 0xFF00u) >> 8) * a + ((d & 0x3E0u) >> 2) * ia) & 0x7C00u) >> 5;
        const uint32_t r = (((s & 0xFFu) * a + ((d & 0x1Fu) << 3) * ia) & 0x7C00u) >> 10;
        return static_cast<uint16_t>(alpha + b + gr + r);
    };

    bool out32, palettised = false;
    uint32_t inSize = 4;
    switch (label)
    {
    case 0x23E384u: out32 = true; break;                // 32 over 32
    case 0x23E514u: out32 = true; inSize = 2; break;    // 16 (alpha-tested) into 32
    case 0x23ECC4u: out32 = false; break;               // 32 over 16
    case 0x23EE84u: out32 = false; inSize = 2; break;   // 16 (alpha-tested) into 16
    case 0x23E61Cu: out32 = true; palettised = true; break;
    case 0x23EF64u: out32 = false; palettised = true; break;
    default: // 0x23E0B4: no such pair
        return finish(0);
    }
    const uint32_t outSize = out32 ? 4u : 2u;
    // one row-stepping pass; pixel(to, from, nibble) draws one target pixel from the current source position,
    // rowEnd(to, from, nibble) sees where a row's pixels ended
    auto stretch = [&](auto &&pixel, auto &&rowEnd, bool nibbles, uint32_t step) {
        for (int32_t n = dstH; n != 0; --n)
        {
            const int32_t rowErr = vErr + srcH;
            int32_t hErr = -dstW;
            uint32_t to = dstRow, from = srcRow, nibble = sx;
            for (int32_t i = dstW; i != 0; --i)
            {
                pixel(to, from, nibble);
                to += outSize;
                hErr += srcW;
                while (hErr > 0)
                {
                    hErr -= dstW;
                    if (nibbles)
                        ++nibble;
                    else
                        from += step;
                }
            }
            rowEnd(to, from, nibble);
            dstRow += g.ld32(g.ld32(0x6B3F30u) + 0x18u);
            vErr = rowErr;
            while (vErr > 0)
            {
                vErr -= dstH;
                srcRow += g.ld32(raster + 0x18u);
            }
        }
    };
    auto noRowEnd = [](uint32_t, uint32_t, uint32_t) {};
    if (!palettised)
    {
        stretch(
            [&](uint32_t to, uint32_t from, uint32_t) {
                if (inSize == 4u)
                {
                    const uint32_t c = g.ld32(from);
                    if (out32)
                        g.st32(to, over32(c, g.ld32(to)));
                    else
                        g.st16(to, over16(c, g.ld16(to)));
                }
                else if (const uint32_t c = g.ld16(from); c & 0x8000u)
                {
                    if (out32)
                        g.st32(to, opaque32(c));
                    else
                        g.st16(to, static_cast<uint16_t>(c));
                }
            },
            noRowEnd, false, inSize);
        return finish(1);
    }

    // palettised sources (8-bit, or anything else up to 8 bits read as 4-bit)
    const uint32_t keep = (g.ld8(raster + 0x22u) >> 1) & 1u; // 1: already readable, no lock
    g.st32(frame.at(out32 ? 0x40 : 0x44), keep);
    setReg(ctx, 7, 4);
    setReg(ctx, 9, srcPixels);
    setReg(ctx, 10, static_cast<uint32_t>(srcBytes));
    setReg(ctx, 11, static_cast<uint32_t>(dstBytes));
    if (keep == 0)
        call(rdram, ctx, runtime, 0x2287C8u, {raster, 0u, 2u});
    const bool eight = ldi(raster + 0x14u) == 8;
    const bool pal16 = (g.ld8(raster + 0x23u) & 0xFu) == 1u;
    const uint32_t pal = g.ld32(raster + 8u);
    if (!out32 && !pal16)
        g.st32(frame.at(eight ? 0x48 : 0x4C), pal);
    auto entry = [&](uint32_t index) { return pal16 ? g.ld16(pal + 2u * index) : g.ld32(pal + 4u * index); };
    // a3 and t0-t3 as the game leaves them (the unlock hook sees them)
    enum { A3, T0, T1, T2, T3 };
    uint64_t r[5] = {sext(4u), sext(target), sext(srcPixels), sext(static_cast<uint32_t>(srcBytes)),
                     sext(static_cast<uint32_t>(dstBytes))};
    auto set = [&](int i, uint32_t v) { r[i] = sext(v); };
    if (out32 && pal16 && eight)
        set(T0, pal);
    if (pal16 && (eight != out32)) // 4-bit into 32 bit, 8-bit into 16 bit: the palette sits in a3
        set(A3, pal);
    // into 32 bit the game keeps the target pointer in t1 (32-bit palettes) and the source pointer / nibble in t3
    // (32-bit palettes; 4-bit sources with 16-bit ones too)
    auto rowEnd = [&](uint32_t to, uint32_t from, uint32_t nibble) {
        if (out32 && pal16 && dstW != 0)
            set(eight ? A3 : T0, 0x80000000u);
        if (out32 && !pal16)
            set(T1, to);
        if (out32 && (!pal16 || !eight))
            set(T3, eight ? from : nibble);
    };
    stretch(
        [&](uint32_t to, uint32_t from, uint32_t nibble) {
            const uint32_t c = eight ? entry(swizzle(g.ld8(from)))
                                     : entry((nibble & 1u) ? g.ld8(from + (nibble >> 1)) >> 4
                                                           : g.ld8(from + (nibble >> 1)) & 0xFu);
            if (out32 && pal16)
            {
                if (c & 0x8000u)
                    g.st32(to, opaque32(c));
            }
            else if (out32)
            {
                set(A3, c);
                g.st32(to, over32(c, g.ld32(to)));
            }
            else if (pal16)
            {
                if (c & 0x8000u)
                    g.st16(to, static_cast<uint16_t>(c));
            }
            else
            {
                const uint32_t d = g.ld16(to), top = c & 0xFF000000u;
                if (top <= 0x7F000000u)
                    set(T3, ((d & 0x8000u) >> 8) * (0x80u - (top >> 24)) + 0x2000u);
                g.st16(to, over16(c, d));
            }
        },
        rowEnd, !eight, 1u);
    for (int i = 0; i < 5; ++i)
        setReg64(ctx, 7 + i, r[i]);
    if (g.ld32(frame.at(out32 ? 0x40 : 0x44)) == 0)
        call(rdram, ctx, runtime, 0x2282C0u, {raster});
    finish(1);
}
