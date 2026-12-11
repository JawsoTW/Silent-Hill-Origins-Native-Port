// 0x236BE0 RasterLock236BE0(pixelsOut, raster, flags): the PS2 driver's raster lock. flags bit 0 = read, bit 1 =
// write, bit 3 = keep swizzled (no unswizzle), bits 8-15 = the mip level. *pixelsOut gets the pixels; returns 1, or
// 0 when it cannot (error 0x8000000E for a bad mode, 0x8000000F for a bad level, reported through 0x24A120 /
// 0x24A068 with {1, message} on the stack).
// - Type 2 (camera) and type 5 (camera texture, record +0x58 set, not while byte +0x21 bit 7 is set) rasters, only
//   for level 0 and no write-only use: the image is read back from GS memory into the raster's own 16-byte aligned
//   buffer (+4), in chunks of at most 0xFFFF0 bytes (rows trimmed so that a chunk is a multiple of 16 bytes): a
//   transfer packet at 0x704080 (0x2950D8 from the frame word at gp - 0x7BA8, or the record's TEX0 for type 5) is
//   sent and the result fetched with 0x295218 (tried twice), after the DMA channels 1 / 2 are idle. Then the stride
//   (+0x18) is set and byte +0x22 bit 1 marked.
// - Type 1 rasters are an error; other types: the pixel pointer of the level asked for: for each level below it the
//   size of that level (16-byte aligned; for a record with byte +0x36 bit 0 the GS page sizes from 0x234408 and 0x50
//   more per level), the raster's width / height / stride halved to that level. Reading releases the raster's upload
//   slot (0x246F40) first. When writing, 8- and 4-bit textures that were swizzled for the GS (record byte +0x36 bits
//   1 / 2, PSMT8 0x13 / PSMT4 0x14, stride 16 or more) are unswizzled (0x2360F8 / 0x236340) unless flags bit 3.
//   Record byte +0x35 = the level; byte +0x22 marks write (bit 1), read (bit 2) and kept swizzled (bit 5).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x236BE0, RasterLock236BE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kSave[9] = {0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t sp = frame.at(0), gp = reg(ctx, 28);
    auto set = [&](int n, uint32_t v) { setReg(ctx, n, v); };
    auto mult = [&](uint32_t x, uint32_t y) { // mult rd
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    auto sra = [](uint32_t v, int k) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> k); };
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
        set(2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto fail = [&](uint32_t message) { // report the error and return 0
        g.st32(sp, 1u);
        set(4, message);
        call(rdram, ctx, runtime, 0x24A120u, {});
        g.st32(sp + 4u, reg(ctx, 2));
        set(4, sp);
        call(rdram, ctx, runtime, 0x24A068u, {});
        finish(0);
    };

    const uint32_t out = reg(ctx, 4), raster = reg(ctx, 5), flagsIn = reg(ctx, 6);
    const uint32_t flags = flagsIn & 0xFBu, level = (flagsIn & 0xFF00u) >> 8;
    set(16, flags);
    set(17, raster);
    set(18, level);
    g.st32(sp + 0x18u, out);
    const uint32_t type = g.ld8(raster + 0x20u) & 7u;
    set(3, type);
    set(2, type < 3u ? 1u : 5u);
    const uint32_t offset = g.ld32(gp - 0x6F04u);

    if (type == 1u)
        return fail(0x8000000Eu);

    if (type == 2u || type == 5u)
    {
        // read the image back from GS memory
        const uint32_t record = raster + offset;
        if (type == 5u)
        {
            set(3, offset);
            set(30, record);
            set(2, g.ld8(raster + 0x21u) & 0x80u);
            if (g.ld8(raster + 0x21u) & 0x80u)
                return finish(0);
        }
        set(2, 1);
        if ((flags & ~2u) != 0)
            return fail(0x8000000Eu);
        if (type == 5u && g.ld32(record + 0x58u) == 0)
            return fail(0x8000000Eu);
        if (level != 0)
            return fail(0x8000000Fu);
        const uint32_t pixels = g.ld32(raster + 4u);
        if (pixels == 0 || (pixels & 0xFu) != 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x22E120u, {});
        call(rdram, ctx, runtime, 0x22E120u, {});
        call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
        const uint32_t depth = g.ld32(raster + 0x14u);
        uint32_t rowsLeft = g.ld32(raster + 0x10u);
        uint32_t y = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(raster + 0x1Eu)));
        uint32_t dest = pixels;
        set(2, depth);
        set(3, 0xFFFF0u);
        set(20, rowsLeft);
        set(22, y);
        set(21, dest);
        const uint32_t rowBytes = sra(mult(g.ld32(raster + 0xCu), depth), 3);
        set(4, rowBytes);
        // rows per chunk (the game traps, break 7, on a zero row size; real rasters never have one)
        const int32_t q = rowBytes != 0 ? static_cast<int32_t>(0xFFFF0) / static_cast<int32_t>(rowBytes) : 0;
        if (rowBytes != 0)
        {
            ctx->lo = sext(static_cast<uint32_t>(q));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<int32_t>(0xFFFF0) % static_cast<int32_t>(rowBytes)));
        }
        uint32_t chunk = static_cast<uint32_t>(q);
        set(3, chunk);
        set(18, chunk);
        uint32_t bytes = mult(chunk, rowBytes); // done either way
        set(3, bytes);
        if (static_cast<int32_t>(chunk) < static_cast<int32_t>(rowsLeft))
        {
            set(2, bytes & 0xFu);
            if (bytes & 0xFu)
            {
                set(4, 0u - rowBytes);
                do
                {
                    bytes -= rowBytes;
                    --chunk;
                } while (bytes & 0xFu);
                set(3, bytes);
                set(2, 0);
                set(18, chunk);
            }
            if (chunk == 0)
                return finish(0);
        }
        else
        {
            chunk = rowsLeft;
            set(18, chunk);
        }
        {
            set(2, depth);
            set(3, g.ld32(raster + 0x10u));
            const uint32_t stride = sra(mult(g.ld32(raster + 0xCu), depth), 3);
            const uint32_t size = mult(stride, g.ld32(raster + 0x10u));
            set(2, size);
            call(rdram, ctx, runtime, 0x321B90u, {pixels, size + pixels});
        }
        set(2, 0x700000u);
        constexpr uint32_t kPacket = 0x704080u;
        while (rowsLeft != 0)
        {
            set(23, kPacket);
            uint32_t a1, a2, a3;
            if (type == 2u)
            {
                const uint64_t frameWord = g.ld64(gp - 0x7BA8u); // FRAME_1: FBP, FBW, PSM
                a1 = static_cast<uint32_t>(frameWord & 0x1FFu) << 5;
                a2 = static_cast<uint32_t>(frameWord >> 16) & 0x3Fu;
                a3 = static_cast<uint32_t>(frameWord >> 24) & 0x3Fu;
            }
            else
            {
                const uint32_t tex0 = g.ld32(record + 8u); // TEX0: TBP0, TBW, PSM
                a1 = g.ld16(record + 8u) & 0x3FFFu;
                a2 = (tex0 >> 14) & 0x3Fu;
                a3 = (tex0 >> 20) & 0x3Fu;
            }
            set(5, a1);
            set(6, a2);
            set(7, a3);
            set(8, g.ld16(raster + 0x1Cu) & 0x7FFu);
            set(9, y & 0x7FFu);
            set(10, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(raster + 0xCu))));
            set(11, static_cast<uint32_t>(static_cast<int16_t>(chunk)));
            set(4, kPacket);
            call(rdram, ctx, runtime, 0x2950D8u, {});
            call(rdram, ctx, runtime, 0x321B90u, {kPacket, kPacket + 0x70u});
            for (uint32_t channel = 1; channel <= 2; ++channel) // wait for the DMA channels to be idle
                do
                {
                    call(rdram, ctx, runtime, 0x297330u, {channel});
                    set(3, g.ld32(reg(ctx, 2)) & 0x100u);
                    if (channel == 2)
                        set(4, 0);
                } while (reg(ctx, 3) != 0);
            call(rdram, ctx, runtime, 0x294DC0u, {0u, 0u});
            set(3, 0x700000u);
            set(19, kPacket);
            call(rdram, ctx, runtime, 0x295218u, {kPacket, dest});
            const uint32_t got = reg(ctx, 2);
            set(16, got);
            set(2, 0xFFFFFFFFu);
            if (got == 0xFFFFFFFFu)
            {
                call(rdram, ctx, runtime, 0x295218u, {kPacket, dest});
                if (reg(ctx, 2) == got)
                    return finish(0);
            }
            set(3, depth);
            rowsLeft -= chunk;
            set(20, rowsLeft);
            y += chunk;
            set(22, y);
            const bool last = static_cast<int32_t>(rowsLeft) < static_cast<int32_t>(chunk);
            set(4, last ? 1u : 0u);
            const uint32_t stride = sra(mult(g.ld32(raster + 0xCu), depth), 3);
            const uint32_t step = mult(stride, chunk);
            set(2, stride);
            set(3, step);
            if (last)
                chunk = rowsLeft;
            set(18, chunk);
            dest += step;
            set(21, dest);
        }
        set(4, depth);
        set(5, g.ld32(raster + 4u));
        const uint32_t stride = sra(mult(g.ld32(raster + 0xCu), depth), 3);
        g.st32(raster + 0x18u, stride);
        g.st32(g.ld32(sp + 0x18u), g.ld32(raster + 4u));
        const uint8_t marks = g.ld8(raster + 0x22u) | 2u;
        g.st8(raster + 0x22u, marks);
        set(3, marks);
        return finish(1);
    }

    // a raster in main memory: the pixels of the level asked for
    const uint32_t record = raster + offset;
    set(3, offset);
    set(19, record);
    set(2, 1);
    if ((g.ld8(record + 0x16u) >> 2) < level)
        return fail(0x8000000Fu);
    const uint32_t reading = flags & 1u;
    set(21, reading);
    if (reading)
        call(rdram, ctx, runtime, 0x246F40u, {raster});
    const uint32_t keepSwizzled = flags & 8u, writing = flags & 2u;
    if (!(g.ld8(record + 0x36u) & 1u))
    {
        const uint32_t parent = g.ld32(raster);
        set(2, parent);
        set(20, keepSwizzled);
        set(9, 0);
        set(16, writing);
        uint32_t ph = g.ld32(parent + 0x10u), pw = g.ld32(parent + 0xCu);
        if (level != 0)
        {
            const uint32_t depth = g.ld32(raster + 0x14u);
            uint32_t pixels = g.ld32(raster + 4u), w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
            uint32_t stride = 0, i = 0;
            set(11, 0xFFFFFFF0u);
            set(12, depth);
            do
            {
                stride = sra(mult(depth, pw), 3);
                i = (i + 1u) & 0xFFu;
                w = sra(w, 1);
                h = sra(h, 1);
                pw = sra(pw, 1);
                const uint32_t size = mult(stride, ph);
                ph = sra(ph, 1);
                pixels = ((pixels + 0xFu) & 0xFFFFFFF0u) + size;
                set(2, size);
                set(3, i < level ? 1u : 0u);
            } while (i < level);
            set(9, i);
            set(8, w);
            set(7, h);
            set(5, pixels);
            g.st32(raster + 0x10u, h);
            g.st32(raster + 0xCu, w);
            g.st32(raster + 4u, pixels);
            g.st32(raster + 0x18u, stride);
        }
        set(6, pw);
        set(10, ph);
        const uint32_t stride = sra(mult(g.ld32(raster + 0x14u), pw), 3);
        const uint32_t pixels = (g.ld32(raster + 4u) + 0xFu) & 0xFFFFFFF0u;
        set(4, stride);
        set(3, 0xFFFFFFF0u);
        set(2, pixels);
        g.st32(raster + 4u, pixels);
        g.st32(raster + 0x18u, stride);
    }
    else
    {
        // a record laid out in GS pages
        const uint32_t tex0 = g.ld32(record + 8u);
        set(20, keepSwizzled);
        set(16, writing);
        call(rdram, ctx, runtime, 0x234408u, {(tex0 >> 20) & 0x3Fu, g.ld8(record + 0x36u), sp + 0x10u, sp + 0x14u});
        const uint32_t parent = g.ld32(raster);
        set(2, parent);
        set(9, 0);
        uint32_t w = g.ld32(raster + 0xCu), ph = g.ld32(parent + 0x10u), pw = g.ld32(parent + 0xCu),
                 h = g.ld32(raster + 0x10u);
        if (level != 0)
        {
            const uint32_t pageW = g.ld32(sp + 0x10u), pageH = g.ld32(sp + 0x14u), depth = g.ld32(raster + 0x14u);
            uint32_t pixels = g.ld32(raster + 4u), i = 0;
            set(10, pageW);
            set(15, 0xFFFFFFF0u);
            set(14, pageH);
            set(13, depth);
            do
            {
                const bool narrow = static_cast<int32_t>(pw) < static_cast<int32_t>(pageW);
                const bool shortRows = static_cast<int32_t>(ph) < static_cast<int32_t>(pageH);
                const uint32_t across = narrow ? pageW : pw;
                const uint32_t down = shortRows ? pageW : ph; // the page width again, as the game has it
                set(5, shortRows ? 1u : 0u);
                const uint32_t area = mult(across, down);
                (void)area;
                set(3, i + 1u);
                i = (i + 1u) & 0xFFu;
                w = sra(w, 1);
                pw = sra(pw, 1);
                h = sra(h, 1);
                ph = sra(ph, 1);
                set(2, i < level ? 1u : 0u);
                const uint32_t size = (sra(mult(area, depth), 3) + 0xFu) & 0xFFFFFFF0u;
                set(4, size);
                pixels += size + 0x50u;
            } while (i < level);
            set(9, i);
            set(6, pixels);
            g.st32(raster + 4u, pixels);
        }
        set(12, w);
        set(8, ph);
        set(7, pw);
        set(11, h);
        const uint32_t pageW = g.ld32(sp + 0x10u);
        const bool narrow = static_cast<int32_t>(pw) < static_cast<int32_t>(pageW);
        set(4, narrow ? 1u : 0u);
        g.st32(raster + 0xCu, w);
        g.st32(raster + 0x10u, h);
        const uint32_t stride = sra(mult(g.ld32(raster + 0x14u), narrow ? pageW : pw), 3);
        set(3, narrow ? pageW : pw);
        set(2, stride);
        g.st32(raster + 0x18u, stride);
    }

    // unswizzle for writing
    uint32_t pixels = 0;
    if (writing)
    {
        const uint8_t layout = g.ld8(record + 0x36u);
        set(4, layout);
        auto psm = [&] { return (g.ld32(record + 8u) >> 20) & 0x3Fu; };
        auto wide = [&] { return static_cast<int32_t>(g.ld32(raster + 0x18u)) >= 16; };
        bool done = false;
        set(3, 0x13);
        if (layout & 2u)
        {
            set(2, psm());
            if (psm() == 0x13u)
            {
                set(2, wide() ? 0u : 1u);
                if (wide() && !keepSwizzled)
                {
                    call(rdram, ctx, runtime, 0x2360F8u, {raster});
                    done = true;
                }
            }
        }
        if (!done)
        {
            set(2, layout & 4u);
            set(3, 0x14);
            if ((layout & 4u) && psm() == 0x14u && wide() && !keepSwizzled)
                call(rdram, ctx, runtime, 0x236340u, {raster});
        }
    }
    pixels = g.ld32(raster + 4u);
    set(2, pixels);
    set(3, g.ld32(sp + 0x18u));
    g.st32(g.ld32(sp + 0x18u), pixels);
    g.st8(record + 0x35u, static_cast<uint8_t>(level));
    if (writing)
        g.st8(raster + 0x22u, g.ld8(raster + 0x22u) | 2u);
    if (reading)
        g.st8(raster + 0x22u, g.ld8(raster + 0x22u) | 4u);
    if (keepSwizzled)
        g.st8(raster + 0x22u, g.ld8(raster + 0x22u) | 0x20u);
    finish(1);
}
