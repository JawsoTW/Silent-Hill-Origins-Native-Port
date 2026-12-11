// 0x23F668 RasterRenderToCamera23F668(raster, pos): draws a raster at pos {x, y} into the camera raster (the word at
// 0x6B3F30, the same word as gp - 0x7140 in the game). Returns 0 when it cannot (the raster's record byte +0x36
// has bit 1 or 2, the raster is a camera / z raster (type 1 or 2), or the camera raster's type is not 0, 2 or 4),
// 1 otherwise (also when nothing is left after 0x23BF60 ClipRect clips {pos + camera x / y, size} against
// {0, 0, size}).
// - Camera raster type 2 (in video memory): BeginClearContext(2), then for each band of up to 64 rows (bands
//   overlap by one row when more follow) the band is uploaded through one of the two upload rasters at 0x6B3F38
//   (index *(0x6B3F40), toggled into the word at gp - 0x7130 after each band): 0x246F40, 0x228620(upload, raster,
//   source rect), 0x23C2D0 SetupRasterRecord, 0x246AF8(upload, 0), then 0x23B9D0 DrawTexturedSprite(x0, y0, x1,
//   y1, 8, 8, w * 16 - 8, rows * 16 - 8) with no blending; then EndClearContext, the record's words +0 / +4 count
//   up between 0x326E90 / 0x326EE0 (interrupts off / on), and when +4 becomes 1, 0x22E5F8(record).
// - Camera raster type 0 / 4 (in memory, with pixels): the pixels are copied by the CPU, chosen by the bytes per
//   pixel of both rasters (the switch table at 0x6AB340): the same size row by row with 0x1D7F70 MemCopy; 16 to 32
//   bit (1555 to 8888) and 32 to 16 bit (alpha set above 0x3FFFFFFF); 8 or 4 bit palettised sources (palette at
//   +8, 16-bit entries when the format byte +0x23 & 0xF is 1, else 32-bit; 8-bit indexes with bits 3 and 4
//   swapped, the PS2 CSM1 order; 4-bit ones low nibble first) into 32 or 16 bit, the raster locked for reading
//   (0x2287C8(raster, 0, 2) / 0x2282C0) unless its flags byte +0x22 has bit 1. Any other pair returns 0.
// The registers the lock / unlock calls see are set as the game leaves them. Without the lock the game builds the
// target pointer from the gp - 0x7140 word, with it from 0x6B3F30 (the same word in the game).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x23F668, RasterRenderToCamera23F668, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame frame(ctx, 0xD0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40};
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[kSave[i]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[kSave[i]], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x30)));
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
    setReg(ctx, 11, target);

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
            st<uint32_t>(rdram, frame.at(0), 0); // no blending
            call(rdram, ctx, runtime, 0x23B9D0u,
                 {x0, top, x0 + g.ld32(dst + 8), bottom, 8u, 8u, (g.ld32(src + 8) << 4) - 8u, (g.ld32(src + 0xC) << 4) - 8u});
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
    if (pair >= 24u)
        return finish(0);
    const uint32_t sx = g.ld32(src), sy = g.ld32(src + 4);
    const uint32_t rowsTotal = g.ld32(dst + 0xC);
    auto swizzle = [](uint32_t b) { return (b & 0xE7u) | ((b & 0x10u) >> 1) | ((b & 8u) << 1); };
    auto to32 = [](uint32_t c) {
        return ((c & 0x8000u) << 16) | ((c & 0x7C00u) << 9) | ((c & 0x3E0u) << 6) | ((c & 0x1Fu) << 3);
    };
    auto to16 = [](uint32_t c) {
        return static_cast<uint16_t>(((c & 0xF80000u) >> 9) | ((c & 0xF800u) >> 6) | ((c & 0xF8u) >> 3) |
                                     (c > 0x3FFFFFFFu ? 0x8000u : 0u));
    };
    const uint32_t dstBase = g.ld32(cam + 4u) + g.ld32(cam + 0x18u) * static_cast<uint32_t>(dy) +
                             static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(dx);
    const uint32_t srcBase = g.ld32(raster + 4u) + srcStride * sy + static_cast<uint32_t>(srcBytes) * sx;

    switch (g.ld32(0x6AB340u + 4u * pair))
    {
    case 0x23F9DCu: // same size: row by row
    {
        const uint32_t bytes = static_cast<uint32_t>((ldi(cam + 0x14u) + 7) >> 3);
        uint32_t to = dstBase, from = srcBase;
        for (uint32_t n = rowsTotal; n != 0; --n)
        {
            call(rdram, ctx, runtime, 0x1D7F70u, {to, from, g.ld32(dst + 8) * bytes});
            from += g.ld32(raster + 0x18u);
            to += g.ld32(g.ld32(0x6B3F30u) + 0x18u);
        }
        return finish(1);
    }
    case 0x23FA84u: // 16 (1555) to 32 bit
    {
        uint32_t to = dstBase, from = srcBase;
        for (uint32_t n = rowsTotal; n != 0; --n)
        {
            for (uint32_t i = g.ld32(dst + 8); i != 0; --i, from += 2, to += 4)
                g.st32(to, to32(g.ld16(from)));
            from += srcSkip * 2u;
            to += dstSkip * 4u;
        }
        return finish(1);
    }
    case 0x240018u: // 32 to 16 bit
    {
        uint32_t to = dstBase, from = srcBase;
        for (uint32_t n = rowsTotal; n != 0; --n)
        {
            for (uint32_t i = g.ld32(dst + 8); i != 0; --i, from += 4, to += 2)
                g.st16(to, to16(g.ld32(from)));
            from += srcSkip * 4u;
            to += dstSkip * 2u;
        }
        return finish(1);
    }
    case 0x23FB68u: // palettised to 32 bit
    case 0x240110u: // palettised to 16 bit
        break;
    default: // 0x23F728: no such pair
        return finish(0);
    }

    // palettised sources (8-bit, or anything else up to 8 bits read as 4-bit)
    const bool to32bit = g.ld32(0x6AB340u + 4u * pair) == 0x23FB68u;
    const bool locked = ((g.ld8(raster + 0x22u) >> 1) & 1u) == 0;
    if (locked)
    {
        setReg(ctx, 10, srcStride);
        setReg(ctx, 11, cam);
        call(rdram, ctx, runtime, 0x2287C8u, {raster, 0u, 2u});
    }
    // the target is read again from 0x6B3F30 after the lock; without it the game keeps the gp - 0x7140 word
    const uint32_t cam2 = locked ? g.ld32(0x6B3F30u) : g.ld32(gp - 0x7140u);
    uint32_t to = g.ld32(cam2 + 4u) + g.ld32(cam2 + 0x18u) * static_cast<uint32_t>(ldi(dst + 4)) +
                  static_cast<uint32_t>(dstBytes) * static_cast<uint32_t>(ldi(dst));
    const uint32_t pal = g.ld32(raster + 8u);
    const bool pal16 = (g.ld8(raster + 0x23u) & 0xFu) == 1u;
    const uint32_t rows = ldi(dst + 0xC), cols = g.ld32(dst + 8), x = g.ld32(src);
    const uint32_t rowStart = g.ld32(raster + 0x18u) * g.ld32(src + 4);
    const uint32_t dstStep = dstSkip * (to32bit ? 4u : 2u);
    // the game's registers at the unlock call: a0-a3, t0-t3
    uint64_t r[8] = {};
    for (int i = 0; i < 8; ++i)
        r[i] = reg64(ctx, 4 + i);
    auto set = [&](int i, uint32_t v) { r[i] = sext(v); };
    enum { A0, A1, A2, A3, T0, T1, T2, T3 };
    set(A3, 8); // the destination's depth check
    auto put = [&](uint32_t c) { // one pixel from a palette entry
        if (to32bit)
        {
            g.st32(to, pal16 ? to32(c) : c);
            to += 4;
        }
        else
        {
            g.st16(to, pal16 ? static_cast<uint16_t>(c) : to16(c));
            to += 2;
        }
    };
    auto entry = [&](uint32_t index) { return pal16 ? g.ld16(pal + 2u * index) : g.ld32(pal + 4u * index); };
    // what the conversion leaves in a0 / a2 (and a1) for the last pixel
    auto leaveFor = [&](uint32_t c) {
        if (to32bit && pal16)
        {
            set(A0, (c & 0x1Fu) << 3);
            set(A1, (c & 0x3E0u) << 6);
        }
        else if (!to32bit && !pal16)
        {
            set(A0, (c & 0xF8u) >> 3);
            set(A2, (c & 0xF80000u) >> 9);
        }
    };

    if (srcDepth == 8)
    {
        uint32_t from = g.ld32(raster + 4u) + rowStart + static_cast<uint32_t>(srcBytes) * x;
        set(A1, rowStart);
        set(A0, static_cast<uint32_t>(srcBytes) * x);
        set(A2, 1);
        if (to32bit)
            set(A3, from);
        if (rows != 0)
        {
            if (to32bit && pal16)
            {
                set(T1, 0xFFFFFFFFu);
                set(T3, dstSkip << 2);
            }
            else if (to32bit)
            {
                set(A2, 0xFFFFFFFFu);
                set(T3, dstSkip << 2);
            }
            else if (pal16)
                set(A3, 0xFFFFFFFFu);
            else
                set(T3, 0xFFFFFFFFu);
        }
        if (to32bit && !pal16)
            set(T1, pal);
        else if (!to32bit && pal16)
            set(T1, pal);
        for (uint32_t n = rows; n != 0; --n)
        {
            if (cols != 0)
            {
                if (to32bit && pal16)
                    set(A2, 0xFFFFFFFFu);
                else if (to32bit)
                    set(A1, 0xFFFFFFFFu);
                else if (pal16)
                    set(A2, 0xFFFFFFFFu);
                else
                {
                    set(A3, 0x3FFFFFFFu);
                    set(T1, 0xFFFFFFFFu);
                }
            }
            for (uint32_t i = cols; i != 0; --i)
            {
                const uint32_t b = g.ld8(from++);
                const uint32_t c = entry(swizzle(b));
                put(c);
                if (!pal16)
                    set(A0, (b & 8u) << 1);
                if (pal16 && !to32bit)
                    set(A0, (b & 8u) << 1);
                leaveFor(c);
            }
            set(T2, 0xFFFFFFFFu);
            from += srcSkip;
            to += dstStep;
        }
        if (to32bit)
            set(A3, from);
        else
            set(A1, from);
    }
    else
    {
        const uint32_t base = g.ld32(raster + 4u) + rowStart;
        uint32_t from = base + static_cast<uint32_t>(static_cast<int32_t>(x) >> 1);
        set(A1, rowStart);
        set(A0, base);
        set(A2, 1);
        if (pal16)
            set(A2, pal);
        else if (to32bit)
            set(A1, pal);
        else
            set(T1, pal);
        if (rows != 0 && to32bit)
            set(T3, dstSkip << 2);
        for (uint32_t n = rows; n != 0; --n)
        {
            uint32_t left = cols;
            if (x & 1u)
            {
                const uint32_t c = entry(g.ld8(from) >> 4);
                put(c);
                leaveFor(c);
                ++from;
                --left;
            }
            if (left >= 2u)
            {
                if (!to32bit && !pal16)
                {
                    set(A3, 0x3FFFFFFFu);
                    set(T3, 0xF80000u);
                }
                do
                {
                    const uint32_t lo = entry(g.ld8(from) & 0xFu);
                    put(lo);
                    const uint32_t hi = entry(g.ld8(from) >> 4);
                    put(hi);
                    leaveFor(hi);
                    left -= 2;
                    ++from;
                } while (left >= 2u);
                if (to32bit != pal16) // 32-bit palette into 32 bit, 16-bit into 16: the loop's own "fewer than 2 left"
                    set(A0, 1);
            }
            if (left != 0)
            {
                const uint32_t c = entry(g.ld8(from) & 0xFu);
                put(c);
                leaveFor(c);
            }
            set(T2, left);
            from += srcSkip;
            to += dstStep;
        }
        if (to32bit)
            set(A3, from);
        else
            set(A1, from);
    }
    set(T0, to);
    for (int i = 0; i < 8; ++i)
        setReg64(ctx, 4 + i, r[i]);
    if (locked)
        call(rdram, ctx, runtime, 0x2282C0u, {raster});
    finish(1);
}
