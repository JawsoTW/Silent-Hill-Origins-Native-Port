// 0x2344A0 RasterCreate2344A0(?, raster, flags) (the sky driver's raster create): 0x232E48 checks the type / format /
// depth first (0 when it fails). Then pixels / palette = 0, the "keep pixels" flag (+0x21 bit 0x40) is cleared unless
// the format has palette bits, the driver's extension (raster + the word at 0x6B416C) is cleared (+0x17 / +0x34 /
// +0x36 bytes, +0x38..+0x58 words), the original pixels / width / height are copied (+0x24 / +0x28 / +0x2C), and a
// raster of width or height 0 is just marked "not allocated" (+0x21 = 0x80, stride / +0x30 = 0). By type:
//   0 normal: stride = depth * width / 8, extension +0x28 the bytes and +0x30 the GS pages (page sizes by depth from
//     0x6AAEA0 / 0x6AAF20) << 11; the pixels come from the allocator hook (0x7310D0, size, 0x30411) unless +0x21 has
//     0x80; error 0x80000013 when it fails.
//   1 Z buffer / 2 camera: only marked not allocated, after checking the size against the video mode (gp - 0x7BD8:
//     64-pixel columns * height, or both sides unless the byte gp - 0x7BCC is set; error 0x80000010). A camera gets
//     stride = (mode depth + 7) / 8 * (mode width + 63) / 64 * 64.
//   3, 6, 7: 0.
//   4 texture / 5 camera texture (5 first checks the size like 1, error 0x8000000D): builds the GS TEX0 words
//     (+8 / +0xC: buffer width, log2 sizes, the pixel format and the palette format / load bits; palettes are 8 x 2
//     (PAL4) or 16 x 16 (PAL8) entries of 16 or 32 bits) and the stride, then lays the levels out in GS memory:
//     - mip maps (format bit 0x80): per level (while both sides are non-zero, below the limit gp - 0x7B50, and
//       either the raster is under 8 pixels on a side or the level is at least 8 x 8) the bytes (+0x28), the buffer
//       width and the block address (a new buffer starts on a new page when the width changes; the block numbers
//       from the five tables at 0x6AAFA0.. by format), then 0x233228 places them and MIPTBP1 / MIPTBP2 (+0x18..+0x24)
//       and the palette's block (+0x10) are filled in; +0x16 = (levels - 1) << 2;
//     - one level: whole pages; the palette goes 4 blocks before the end when the image does not fill its last
//       page, else after it (+0x30 grows by the palette's pages).
//     Small textures (height * width * depth / 128 below 0x7FFF, gp - 0x7BC8 clear, +0x21 without 0x80) get a
//     ready-made upload packet: GIF / DMA tags (BITBLTBUF / TRXPOS / TRXREG / TRXDIR / image) per level and for the
//     palette, PSMT8 / PSMT4 textures with buffer width 2 sent as 32 / 16-bit (halved), the extension's +0x28 / +0x2C
//     the level and palette sizes, a TEXCLUT word for them; the packet comes from the allocator hook and is flushed
//     from the data cache (0x321B90); pixels then point past the packet's header (+0x50). The others allocate the
//     bytes (+0x28 + +0x2C) the same way and build their upload packets with 0x244FC8 (depth 8 marks +0x36 bit 2).
//     A big texture (that size check failing) gets +0x21 = 0 (the game uses the compare result as the flags).
// Returns 1 (0 on errors), after clearing the two extension words +0 / +4 (the first through the word at gp - 0x6F04
// when the raster has no packet or is not allocated: the same word in the game).
// The leftovers in the argument registers the faked allocator / cache flush see in the test are set as the game
// leaves them.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2344A0, RasterCreate2344A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame frame(ctx, 0x220);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0x210, 0x200, 0x1F0, 0x1E0, 0x1D0, 0x1C0, 0x1B0, 0x1A0, 0x190};
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[kSave[i]], 16);
    st<uint64_t>(rdram, frame.at(0x180), reg64(ctx, 31));
    auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
            std::memcpy(&ctx->r[kSave[i]], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x180)));
        setReg(ctx, 2, result);
        ctx->pc = reg(ctx, 31);
    };
    auto ldi = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) {
        g.st64(a & ~0xFu, lo);
        g.st64((a & ~0xFu) + 8u, hi);
    };
    auto sra = [](uint32_t v, int n) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> n); };
    // the frame's tables (0x233228 and the packet builder use them in place)
    const uint32_t sp = frame.at(0);
    const uint32_t tbpAt = sp + 0x10u, tbwAt = sp + 0x50u, offsetAt = sp + 0x90u; // 7 u64 / 7 u64 / u32 per level
    const uint32_t sizeAt = sp + 0xB0u, clutAt = sp + 0xB4u, minWAt = sp + 0xB8u, minHAt = sp + 0xBCu;
    const uint32_t palBpeAt = sp + 0xC0u, palHAt = sp + 0xD0u, palWAt = sp + 0xE0u, totalAt = sp + 0xF0u;
    const uint32_t texclutAt = sp + 0xF8u;
    const uint32_t mallocHook = 0x7310D0u;
    // a faked callee sees a0-t3: set a2-t3 to what the game has in them there
    auto argRegs = [&](uint64_t a2, uint64_t a3, uint64_t t0, uint64_t t1, uint64_t t2, uint64_t t3) {
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
    };
    // a register the game keeps on the stack (sq: all 128 bits; the upper half is whatever the register holds)
    auto spill = [&](uint32_t offset, uint64_t low, int r) {
        uint8_t q[16];
        std::memcpy(q, &ctx->r[r], 16);
        std::memcpy(q, &low, 8);
        std::memcpy(&rdram[frame.at(offset)], q, 16);
    };
    auto fail = [&](uint32_t code) {
        g.st32(sp, 1);
        g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        finish(0);
    };
    const uint32_t raster = reg(ctx, 5);
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    // the end: the extension's first two words cleared (the first through offsetWord's offset)
    auto succeed = [&](uint32_t offsetWord) {
        g.st32(raster + g.ld32(offsetWord), 0);
        g.st32(raster + g.ld32(0x6B416Cu) + 4u, 0);
        finish(1);
    };

    if (call(rdram, ctx, runtime, 0x232E48u, {}) == 0) // a0, the raster and the flags go on as they came
        return finish(0);
    const uint64_t leftT0 = reg64(ctx, 8), leftT1 = reg64(ctx, 9), leftT2 = reg64(ctx, 10), leftT3 = reg64(ctx, 11);

    if ((g.ld8(raster + 0x23u) & 0x60u) == 0)
        g.st8(raster + 0x21u, g.ld8(raster + 0x21u) & 0xBFu);
    g.st32(raster + 4u, 0);
    g.st32(raster + 8u, 0);
    g.st8(ext + 0x17u, 0);
    g.st8(ext + 0x34u, 0);
    for (uint32_t o = 0x38u; o <= 0x58u; o += 4u)
        g.st32(ext + o, 0);
    g.st8(ext + 0x36u, 0);
    const int32_t width = ldi(raster + 0xCu), height = ldi(raster + 0x10u);
    const uint32_t uw = static_cast<uint32_t>(width), uh = static_cast<uint32_t>(height);
    g.st32(raster + 0x28u, uw);
    g.st32(raster + 0x24u, g.ld32(raster + 4u));
    g.st32(raster + 0x2Cu, uh);
    if (width == 0 || height == 0)
    {
        g.st32(raster + 0x18u, 0);
        g.st8(raster + 0x21u, 0x80u);
        g.st32(raster + 0x30u, 0);
        return succeed(0x6B416Cu);
    }
    const uint8_t type = g.ld8(raster + 0x20u);
    // the video mode's size in 64-pixel columns * height against the raster's
    auto tooBigForMode = [&]() {
        const uint32_t mode = g.ld32(gp - 0x7BD8u);
        const int32_t have = static_cast<int32_t>(sra(g.ld32(mode) + 0x3Fu, 6) * g.ld32(mode + 4u));
        const int32_t want = static_cast<int32_t>(sra(uw + 0x3Fu, 6) * uh);
        return have < want;
    };
    if (type >= 6u || type == 3u)
        return finish(0);
    if (type == 1u) // Z buffer
    {
        if (tooBigForMode())
            return fail(0x80000010u);
        g.st32(raster + 0x18u, 0);
        g.st8(raster + 0x21u, 0x80u);
        g.st32(raster + 4u, 0);
        g.st32(raster + 0x24u, 0);
        g.st32(raster + 0x30u, 0);
        return succeed(0x6B416Cu);
    }
    if (type == 2u) // camera
    {
        const uint32_t mode = g.ld32(gp - 0x7BD8u);
        if ((ldi(mode) < width || ldi(mode + 4u) < height) && g.ld8(gp - 0x7BCCu) == 0)
            return fail(0x80000010u);
        g.st8(raster + 0x21u, 0x80u);
        g.st32(raster + 4u, 0);
        g.st32(raster + 0x24u, 0);
        const uint32_t stride = (sra(g.ld32(mode + 8u) + 7u, 3) * sra(g.ld32(mode) + 0x3Fu, 6)) << 6;
        g.st32(raster + 0x30u, stride);
        g.st32(raster + 0x18u, stride);
        return succeed(0x6B416Cu);
    }
    if (type == 0u) // normal
    {
        const uint32_t depth = g.ld32(raster + 0x14u);
        const uint32_t stride = sra(depth * uw, 3);
        const uint32_t pageW = g.ld32(0x6AAEA0u + (depth - 1u) * 4u), pageH = g.ld32(0x6AAF20u + (depth - 1u) * 4u);
        const uint32_t bytes = uh * stride;
        g.st32(raster + 0x18u, stride);
        g.st32(ext + 0x28u, bytes);
        g.st32(ext + 0x30u, ((uw - 1u + pageW) / pageW * ((uh - 1u + pageH) / pageH)) << 11);
        if (g.ld8(raster + 0x21u) & 0x80u)
            g.st32(raster + 4u, 0);
        else
        {
            argRegs(sext(pageW), sext(bytes), leftT0, leftT1, leftT2, leftT3);
            const uint32_t pixels = call(rdram, ctx, runtime, g.ld32(mallocHook), {bytes, 0x30411u});
            g.st32(raster + 4u, pixels);
            if (pixels == 0)
                return fail(0x80000013u);
        }
        g.st32(raster + 0x24u, g.ld32(raster + 4u));
        g.st32(raster + 0x30u, g.ld32(raster + 0x18u));
        return succeed(0x6B416Cu);
    }

    // texture (4) / camera texture (5)
    if (type == 5u && tooBigForMode())
        return fail(0x8000000Du);
    const uint32_t depthIndex = g.ld32(raster + 0x14u) - 1u;
    const uint32_t pageH = g.ld32(0x6AAF20u + depthIndex * 4u), pageW = g.ld32(0x6AAEA0u + depthIndex * 4u);
    spill(0x170, sext(pageH), 14); // t6 / t1 kept around the two calls below
    spill(0x120, sext(pageW), 9);
    auto log2Up = [&](uint32_t side) {
        const uint32_t l = call(rdram, ctx, runtime, 0x230310u, {side});
        return static_cast<int32_t>(1u << (l & 31u)) < static_cast<int32_t>(side) ? l + 1u : l;
    };
    const uint32_t wLog = log2Up(g.ld32(raster + 0xCu));
    const uint32_t hLog = log2Up(g.ld32(raster + 0x10u));
    const uint32_t texWidth = g.ld32(raster + 0xCu);
    uint32_t tex0Lo = ((pageW < texWidth ? texWidth : pageW) >> 6) << 14 | (wLog & 0xFu) << 26 | hLog << 30;
    uint32_t tex0Hi = (hLog & 0xFu) >> 2;
    g.st32(ext + 8u, tex0Lo);
    g.st32(ext + 0xCu, tex0Hi);
    g.st8(ext + 0x34u, 1);
    g.st16(ext + 0x14u, g.ld16(gp - 0x7B38u));
    // the palette: entries wide / high, bytes per entry, and its GS page size (t5 / t3 in the game)
    uint32_t palPageW = 0, palPageH = 0;
    const uint8_t palBits = g.ld8(raster + 0x23u) & 0x60u;
    if (palBits == 0)
    {
        g.st32(palHAt, 0);
        g.st32(palWAt, 0);
        g.st32(palBpeAt, 0);
        switch (g.ld8(raster + 0x23u) & 0xFu)
        {
        case 5: // 8888: PSMCT32 with alpha
            g.st32(ext + 0xCu, tex0Hi | 4u);
            break;
        case 1: // 1555: PSMCT16S with alpha
            g.st32(ext + 0xCu, tex0Hi | 4u);
            g.st32(ext + 8u, tex0Lo | 0xA00000u);
            break;
        case 6: // 888: PSMCT24
            g.st32(ext + 8u, tex0Lo | 0x100000u);
            break;
        default:
            return fail(0x8000000Du);
        }
    }
    else if (palBits == 0x40u || palBits == 0x20u) // PAL4 (PSMT4, 8 x 2) / PAL8 (PSMT8, 16 x 16), CLUT load on
    {
        const bool pal4 = palBits == 0x40u;
        tex0Lo |= pal4 ? 0x1400000u : 0x1300000u;
        tex0Hi |= 0x20000004u;
        g.st32(ext + 8u, tex0Lo);
        g.st32(ext + 0xCu, tex0Hi);
        g.st32(palHAt, pal4 ? 2u : 0x10u);
        g.st32(palWAt, pal4 ? 8u : 0x10u);
        switch (g.ld8(raster + 0x23u) & 0xFu)
        {
        case 1: // 1555 entries (PSMCT16S)
            g.st32(palBpeAt, 2);
            g.st32(ext + 0xCu, tex0Hi | 0x500000u);
            palPageW = 0x40;
            palPageH = 0x40;
            break;
        case 5: // 8888 entries
            g.st32(palBpeAt, 4);
            palPageW = 0x40;
            palPageH = 0x20;
            break;
        default:
            return fail(0x8000000Du);
        }
    }
    else
        return fail(0x8000000Du);
    const uint32_t depth = g.ld32(raster + 0x14u);
    const uint32_t stride = sra(depth * g.ld32(raster + 0xCu), 3);
    g.st32(raster + 0x18u, stride);

    // the argument registers as the layout leaves them (seen by the faked allocator / packet builder)
    uint64_t leftA3, leftLayoutT0, leftLayoutT1, leftLayoutT2 = leftT2, leftLayoutT3;
    if (g.ld8(raster + 0x23u) & 0x80u)
    {
        // mip levels
        for (uint32_t i = 0; i < 7u; ++i)
        {
            g.st64(tbpAt + 8u * i, 0);
            g.st64(tbwAt + 8u * i, 1);
        }
        g.st32(totalAt, 0);
        g.st32(sizeAt, 0);
        uint32_t levelW = g.ld32(raster + 0xCu), levelH = g.ld32(raster + 0x10u);
        uint32_t level = 0, blockEnd = 0;
        uint64_t prevWidth = (pageW < levelW ? levelW : pageW) >> 6;
        const uint32_t maxLevels = g.ld32(gp - 0x7B50u);
        auto more = [&]() {
            return levelW != 0 && levelH != 0 && level < maxLevels &&
                   (ldi(raster + 0xCu) < 8 || ldi(raster + 0x10u) < 8 || (levelW >= 8u && levelH >= 8u));
        };
        while (more())
        {
            const uint32_t d = g.ld32(raster + 0x14u);
            g.st32(totalAt, g.ld32(totalAt) + ((((d * levelW * levelH) >> 3) + 0xFu) & ~0xFu));
            const uint64_t bufWidth = (pageW < levelW ? levelW : pageW) >> 6;
            g.st64(tbwAt + 8u * level, bufWidth);
            // a3, t0-t6 are kept on the stack around the call (the packet code below can read that far when the
            // level count comes out 64)
            spill(0x100, sext(levelH), 7);
            spill(0x110, prevWidth, 8);
            spill(0x120, sext(pageW), 9);
            spill(0x130, sizeAt, 10);
            spill(0x140, clutAt, 11);
            spill(0x150, sext(blockEnd), 12);
            spill(0x160, level, 13);
            spill(0x170, sext(pageH), 14);
            setReg64(ctx, 5, bufWidth << 6);
            call(rdram, ctx, runtime, 0x1F9390u, {d}); // 64-bit product depth * buffer width in pixels
            const uint32_t rowBytes = static_cast<uint32_t>(reg64(ctx, 2) >> 3);
            if (bufWidth != prevWidth)
            {
                // another width: a new buffer after the pages the previous level's buffer used
                const uint32_t shift = (level - 1u) & 31u;
                const uint32_t pagesW = (static_cast<uint32_t>(width >> shift) - 1u + pageW) / pageW;
                const uint32_t pagesH = (static_cast<uint32_t>(height >> shift) - 1u + pageH) / pageH;
                g.st32(sizeAt, (blockEnd + ((pagesW * pagesH) << 11)) & ~0x7FFu);
            }
            const uint32_t end = g.ld32(sizeAt) + 0x3Fu;
            prevWidth = g.ld64(tbwAt + 8u * level);
            g.st32(sizeAt, end & ~0x3Fu);
            uint32_t table = 0;
            switch ((g.ld32(ext + 8u) >> 20) & 0x3Fu)
            {
            case 0x00: case 0x01: table = 0x6AAFA0u; break;
            case 0x02: table = 0x6AAFC0u; break;
            case 0x0A: table = 0x6AAFE0u; break;
            case 0x13: table = 0x6AB000u; break;
            case 0x14: table = 0x6AB020u; break;
            default: break;
            }
            if (table != 0)
                g.st64(tbpAt + 8u * level,
                       static_cast<uint32_t>(((g.ld32(sizeAt) >> 11) << 5) + g.ld32(table + ((end & 0x7C0u) >> 8) * 4u)));
            const uint32_t levelBytes = (levelH * rowBytes) >> 2;
            blockEnd = g.ld32(sizeAt);
            ++level;
            levelW >>= 1;
            levelH >>= 1;
            g.st32(sizeAt, (blockEnd + levelBytes + 0x3Fu) & ~0x3Fu);
        }
        // the level count (t5) kept around the call; with no level at all the count below comes out 64 and the
        // packet code reads that far into the frame
        spill(0x160, level, 13);
        call(rdram, ctx, runtime, 0x233228u,
             {g.ld32(raster + 0xCu), g.ld32(raster + 0x10u), (g.ld32(ext + 8u) >> 20) & 0x3Fu, tbpAt, tbwAt, offsetAt, sizeAt,
              clutAt});
        const uint32_t palBytes = g.ld32(palWAt) * g.ld32(palHAt) * g.ld32(palBpeAt);
        auto tbp = [&](uint32_t i) { return g.ld64(tbpAt + 8u * i) & 0x3FFFu; };
        auto tbw = [&](uint32_t i) { return g.ld64(tbwAt + 8u * i); };
        const uint64_t mip1 = tbp(1) | tbw(1) << 14 | tbp(2) << 20 | tbw(2) << 34 | tbp(3) << 40 | tbw(3) << 54;
        const uint64_t mip2 = tbp(4) | tbw(4) << 14 | tbp(5) << 20 | tbw(5) << 34 | tbp(6) << 40 | tbw(6) << 54;
        leftA3 = mip2;
        leftLayoutT0 = tbw(4) << 14;
        leftLayoutT1 = tbw(3) << 54;
        leftLayoutT2 = tbw(5) << 34;
        leftLayoutT3 = tbw(2) << 34;
        const uint32_t size = g.ld32(sizeAt);
        g.st32(ext + 0x28u, g.ld32(totalAt));
        g.st8(ext + 0x16u, static_cast<uint8_t>((level - 1u) << 2));
        g.st32(ext + 0x18u, static_cast<uint32_t>(mip1));
        g.st32(ext + 0x1Cu, static_cast<uint32_t>(mip1 >> 32));
        g.st32(ext + 0x20u, static_cast<uint32_t>(mip2));
        g.st32(ext + 0x24u, static_cast<uint32_t>(mip2 >> 32));
        g.st32(ext + 0x2Cu, palBytes);
        g.st32(ext + 0x30u, size);
        if (palBytes == 0)
            g.st32(ext + 0x10u, 0);
        else
        {
            const uint32_t clut = g.ld32(clutAt);
            g.st32(ext + 0x10u, clut);
            if ((clut << 6) == size) // the palette right at the end: one more page
                g.st32(ext + 0x30u, (clut << 6) + 0x800u);
        }
    }
    else
    {
        // one level in whole pages; MIPTBP1 / 2 fixed
        g.st32(ext + 0x24u, 0x400004u);
        g.st32(ext + 0x1Cu, 0x400004u);
        g.st32(ext + 0x20u, 0x4000u);
        g.st32(ext + 0x18u, 0x4000u);
        g.st32(ext + 0x28u, (g.ld32(raster + 0x10u) * stride + 0xFu) & ~0xFu);
        const uint32_t palW = g.ld32(palWAt), palH = g.ld32(palHAt);
        g.st8(ext + 0x16u, 0);
        g.st64(tbpAt, 0);
        const uint32_t palBytes = palW * palH * g.ld32(palBpeAt);
        g.st32(offsetAt, 0);
        const uint32_t pagesW = (g.ld32(raster + 0xCu) + pageW - 1u) / pageW;
        g.st64(tbwAt, static_cast<uint32_t>(pagesW * (pageW >> 6)));
        g.st32(ext + 0x2Cu, palBytes);
        const uint32_t pagesH = (g.ld32(raster + 0x10u) - 1u + pageH) / pageH;
        const uint32_t size = (pagesW * pagesH) << 11;
        g.st32(ext + 0x30u, size);
        if (palBytes == 0)
            g.st32(ext + 0x10u, 0);
        else if (ldi(raster + 0xCu) < static_cast<int32_t>(pagesW * pageW) ||
                 ldi(raster + 0x10u) < static_cast<int32_t>(pagesH * pageH))
            g.st32(ext + 0x10u, (size >> 6) - 4u); // in the unused corner of the last page
        else
        {
            const uint32_t pw = g.ld32(palWAt), ph = g.ld32(palHAt);
            const uint32_t palPages = (pw - 1u + palPageW) / palPageW * ((ph - 1u + palPageH) / palPageH);
            g.st32(ext + 0x10u, size >> 6);
            g.st32(ext + 0x30u, (size + (palPages << 11)) & ~0x7FFu);
        }
        leftA3 = sext(palBytes);
        leftLayoutT0 = sext(0xFFFFF800u);
        leftLayoutT1 = sext(pageW);
        leftLayoutT3 = palPageH;
    }
    g.st32(ext + 0x28u, (g.ld32(ext + 0x28u) + 0xFu) & ~0xFu);

    // the end for a raster with pixels set: originals copied; a raster with a packet points past its header
    auto pixelsDone = [&]() {
        g.st32(raster + 0x24u, g.ld32(raster + 4u));
        g.st32(raster + 0x30u, g.ld32(raster + 0x18u));
        if ((g.ld8(ext + 0x36u) & 1u) == 0 || (g.ld8(raster + 0x21u) & 0x80u))
            return succeed(gp - 0x6F04u);
        g.st32(raster + 4u, g.ld32(g.ld32(raster + 4u) + 4u) + 0x50u);
        return succeed(0x6B416Cu);
    };
    // no packet: allocate the pixels (and palette) and build the upload packets
    auto allocate = [&](uint8_t flags) {
        flags &= 0xBFu;
        g.st8(raster + 0x21u, flags);
        if (flags & 0x80u)
        {
            g.st32(raster + 4u, 0);
            g.st32(raster + 8u, 0);
            g.st32(raster + 0x18u, 0);
            return pixelsDone();
        }
        const uint32_t bytes = g.ld32(ext + 0x28u);
        argRegs(sext(bytes), leftA3, leftLayoutT0, leftLayoutT1, leftLayoutT2, leftLayoutT3);
        const uint32_t pixels = call(rdram, ctx, runtime, g.ld32(mallocHook), {bytes + g.ld32(ext + 0x2Cu), 0x30411u});
        g.st32(raster + 4u, pixels);
        if (pixels == 0)
            return fail(0x80000013u);
        if (g.ld32(ext + 0x2Cu) != 0)
            g.st32(raster + 8u, pixels + g.ld32(ext + 0x28u));
        if (g.ld32(raster + 0x14u) == 8u)
            g.st8(ext + 0x36u, g.ld8(ext + 0x36u) | 2u);
        call(rdram, ctx, runtime, 0x244FC8u, {raster}); // a1-t3 as the allocator call left them
        return pixelsDone();
    };
    if (g.ld32(gp - 0x7BC8u) != 0 || (g.ld8(raster + 0x21u) & 0x80u))
        return allocate(g.ld8(raster + 0x21u));
    if (!(static_cast<int32_t>(g.ld32(raster + 0x10u) * g.ld32(raster + 0xCu) * g.ld32(raster + 0x14u)) >> 7 < 0x7FFF))
        return allocate(0); // the game passes the compare result (0) as the flags byte

    // a small texture: one packet with everything
    g.st64(texclutAt, 0);
    auto psmNow = [&]() { return (g.ld32(ext + 8u) >> 20) & 0x3Fu; };
    auto cpsmNow = [&]() { return (g.ld32(ext + 0xCu) >> 19) & 0xFu; };
    uint64_t leftPacketT3 = leftLayoutT3;
    uint8_t f36 = g.ld8(ext + 0x36u) | 1u;
    g.st8(ext + 0x36u, f36);
    if (psmNow() == 0x13u)
    {
        // PSMT8 with a 32-bit palette: sent as PSMCT32 when the last level's buffer is 2 wide
        g.st8(ext + 0x36u, f36 | 2u);
        const uint32_t last = g.ld8(ext + 0x16u) >> 2;
        if (cpsmNow() == 0 && g.ld64(tbwAt + 8u * last) == 2u)
        {
            const uint64_t b = g.ld64(tbpAt + 8u * last);
            const uint32_t block = static_cast<uint32_t>((b & ~0x1Eull) | (b & 2u) << 2 | (b & 4u) >> 1 | (b & 8u) << 1 |
                                                         (b & 0x10u) >> 2);
            const uint32_t c = g.ld32(ext + 0x10u);
            const uint32_t clut = (c & 0xFFFFFFE1u) | (c & 2u) << 2 | (c & 4u) >> 1 | (c & 8u) << 1 | (c & 0x10u) >> 2;
            const uint32_t off = g.ld32(offsetAt + 4u * last);
            const uint32_t diff = clut - (block - ((off & 0x7FFu) >> 4) - ((off >> 17) & 0x3F8u));
            const uint32_t row = diff >> 3, col = (diff << 3) & 0x3Fu;
            if ((row << 3) < 0x800u)
                g.st64(texclutAt, static_cast<uint64_t>(row << 19 | col) << 32);
        }
    }
    if (psmNow() == 0x14u)
    {
        // PSMT4 with a 16-bit palette: sent as PSMCT16 when the last level's buffer is 2 wide
        g.st8(ext + 0x36u, g.ld8(ext + 0x36u) | 4u);
        if (cpsmNow() == 2u)
        {
            const uint32_t last = g.ld8(ext + 0x16u) >> 2;
            if (g.ld64(tbwAt + 8u * last) != 2u)
                g.st64(texclutAt, 0);
            else
            {
                const uint64_t b = g.ld64(tbpAt + 8u * last);
                const uint32_t c = g.ld32(ext + 0x10u);
                const uint32_t block = static_cast<uint32_t>((b & ~0x1Full) | (b & 1u) << 2 | (b & 2u) >> 1 | (b & 4u) << 1 |
                                                             (b & 8u) >> 2 | (b & 0x10u));
                const uint32_t clut = (c & 0xFFFFFFE0u) | (c & 1u) << 2 | (c & 2u) >> 1 | (c & 4u) << 1 | (c & 8u) >> 2 |
                                      (c & 0x10u);
                const uint32_t off = g.ld32(offsetAt + 4u * last);
                leftPacketT3 = sp + last * 4u;
                const uint32_t diff = clut - (block - ((off & 0x7FFu) >> 5) - ((off >> 18) & 0x1FCu));
                const uint32_t row = diff >> 2, col = (diff << 4) & 0x3Fu;
                g.st64(texclutAt, (row << 3) < 0x800u ? static_cast<uint64_t>(row << 19 | col) << 32 : 0u);
            }
        }
    }
    // the levels' GS sizes (at least the format's minimum transfer size)
    const uint32_t levels = (g.ld8(ext + 0x16u) >> 2) + 1u;
    const uint32_t psm = psmNow(), flags36 = g.ld8(ext + 0x36u);
    g.st32(ext + 0x28u, levels * 0x50u);
    call(rdram, ctx, runtime, 0x234408u, {psm, flags36, minWAt, minHAt});
    const uint64_t leftPacketT2 = reg64(ctx, 10); // 0x234408 leaves its second number there
    {
        int32_t lw = ldi(raster + 0xCu), lh = ldi(raster + 0x10u);
        const int32_t minW = ldi(minWAt), minH = ldi(minHAt);
        for (uint32_t n = levels; n != 0; --n)
        {
            const int32_t w = lw < minW ? minW : lw;
            const int32_t h = lh < minH ? minW : lh; // the game takes the minimum width here
            const uint32_t bytes = sra(static_cast<uint32_t>(w) * static_cast<uint32_t>(h) * g.ld32(raster + 0x14u), 3);
            g.st32(ext + 0x28u, g.ld32(ext + 0x28u) + ((bytes + 0xFu) & ~0xFu));
            lw >>= 1;
            lh >>= 1;
        }
    }
    if (g.ld32(ext + 0x2Cu) != 0)
    {
        uint32_t palH = g.ld32(palHAt);
        if (palH == 2u)
            palH = 3;
        g.st32(palHAt, palH);
        g.st32(ext + 0x2Cu, g.ld32(palWAt) * palH * g.ld32(palBpeAt) + 0x50u);
    }
    // DMA list room: 0x10 + 0x40 per buffer (each level at offset 0 starts one; the palette another)
    uint32_t listBytes = 0x10, buffers = 0;
    {
        const uint32_t n = (g.ld8(ext + 0x16u) >> 2) + 1u;
        for (uint32_t i = 0; i < n; ++i)
            if (g.ld32(offsetAt + 4u * i) == 0)
            {
                listBytes += 0x40u;
                ++buffers;
            }
    }
    const uint32_t dataBytes = g.ld32(ext + 0x28u), palBytes = g.ld32(ext + 0x2Cu);
    const uint64_t texclut = g.ld64(texclutAt);
    if (palBytes != 0)
    {
        listBytes += 0x40u;
        ++buffers;
    }
    uint32_t packetBytes;
    uint64_t leftA2;
    if (palBytes != 0 && texclut == 0)
    {
        packetBytes = listBytes + ((dataBytes + 0x7Fu) & ~0x7Fu) + 0x70u + ((palBytes + 0x3Fu) & ~0x3Fu);
        leftA2 = 0x730FC8u;
    }
    else
    {
        packetBytes = ((dataBytes + palBytes + 0x3Fu) & ~0x3Fu) + 0x70u + listBytes;
        leftA2 = texclut;
    }
    argRegs(leftA2, sext(g.ld32(minHAt)), sext(0xFFFFFFF0u), 0x730000u, leftPacketT2, leftPacketT3);
    g.st32(raster + 4u, call(rdram, ctx, runtime, g.ld32(mallocHook), {packetBytes, 0x30411u}));
    if (g.ld32(raster + 4u) == 0)
        return fail(0x80000013u);
    // header: buffer count, the data start (after 64 bytes per buffer, 128-aligned), the count again
    g.st32(g.ld32(raster + 4u), buffers);
    {
        const uint32_t p = g.ld32(raster + 4u);
        g.st32(p + 4u, (p + (buffers << 6) + 0x10u + 0x7Fu) & ~0x7Fu);
        g.st32(g.ld32(raster + 4u) + 8u, buffers);
    }
    if (g.ld32(ext + 0x2Cu) != 0 && g.ld64(texclutAt) == 0)
        g.st32(raster + 8u, ((g.ld32(raster + 4u) + listBytes + 0x70u) & ~0x7Fu) + ((g.ld32(ext + 0x28u) + 0x7Fu) & ~0x7Fu) + 0x50u);

    // per level: GIF tag (3 x A+D), TRXPOS / TRXREG / TRXDIR, an image GIF tag and room for the pixels in the data;
    // a DMA cnt tag (+ GIF tag, BITBLTBUF) and a ref tag to that data in the list for each new buffer, else the
    // previous ref tag grows by this level
    const uint64_t kGifAD3 = 0x1000000000000003ull, kGifAD1 = 0x1000000000000001ull, kAD = 0xE;
    const uint64_t kCntTag = 0x10000002u, kCntTagHi = 0x5000000200000000ull, kImage = 0x0800000000000000ull;
    uint32_t list = g.ld32(raster + 4u) + 0x10u, data = g.ld32(g.ld32(raster + 4u) + 4u);
    int32_t lw = ldi(raster + 0xCu), lh = ldi(raster + 0x10u);
    uint64_t r_a2 = 0, r_a3 = 0, r_t0 = 0, r_t1 = 0; // what the last level leaves in a2 / a3 / t0 / t1
    auto halved = [&]() {
        const uint8_t f = g.ld8(ext + 0x36u);
        return ((f & 2u) && psmNow() == 0x13u) || ((f & 4u) && psmNow() == 0x14u);
    };
    for (uint32_t level = 0;; )
    {
        const int32_t minW = ldi(minWAt), minH = ldi(minHAt);
        sq(data, kGifAD3, kAD);
        data += 0x10u;
        const int32_t w = lw < minW ? minW : lw, h = lh < minH ? minH : lh;
        const uint32_t offsetWord = offsetAt + 4u * level;
        const uint64_t trxpos = halved() ? static_cast<uint64_t>(g.ld32(offsetWord) & 0xFFFEFFFEu) << 31
                                         : static_cast<uint64_t>(g.ld32(offsetWord)) << 32;
        sq(data, trxpos, 0x51);
        data += 0x10u;
        const uint64_t trxreg = halved() ? sext(static_cast<uint32_t>(w >> 1)) | static_cast<uint64_t>(static_cast<uint32_t>(h >> 1)) << 32
                                         : sext(static_cast<uint32_t>(w)) | static_cast<uint64_t>(static_cast<uint32_t>(h)) << 32;
        sq(data, trxreg, 0x52);
        data += 0x10u;
        sq(data, 0, 0x53);
        data += 0x10u;
        const uint32_t qwords = sra(sra(static_cast<uint32_t>(w) * static_cast<uint32_t>(h) * g.ld32(raster + 0x14u), 3) + 0xFu, 4);
        const uint64_t imageTag = sext(qwords) | kImage;
        sq(data, imageTag, 0);
        const uint32_t qwc = qwords & 0x7FFFu;
        data += 0x10u;
        const uint32_t tagQwc = qwc + 5u;
        if (g.ld32(offsetWord) == 0)
        {
            sq(list, kCntTag, kCntTagHi);
            list += 0x10u;
            sq(list, kGifAD1, kAD);
            list += 0x10u;
            const uint64_t tbp = g.ld64(tbpAt + 8u * level), tbw = g.ld64(tbwAt + 8u * level);
            uint64_t bitblt;
            if ((g.ld8(ext + 0x36u) & 2u) && psmNow() == 0x13u) // PSMT8 as PSMCT32, half the width
                bitblt = (tbw & 0x3Eu) << 15 | tbp << 32 | (tbw & 0x3Eu) << 47;
            else if ((g.ld8(ext + 0x36u) & 4u) && psmNow() == 0x14u) // PSMT4 as PSMCT16
                bitblt = (tbw & 0x3Eu) << 15 | tbp << 32 | 0x2000000u | (tbw & 0x3Eu) << 47 | 0x0200000000000000ull;
            else
            {
                const uint64_t p = psmNow();
                bitblt = tbw << 16 | p << 24 | tbp << 32 | tbw << 48 | p << 56;
            }
            sq(list, bitblt, 0x50);
            list += 0x10u;
            const uint64_t ref = (tagQwc | 0x30000000u) | static_cast<uint64_t>(data - 0x50u) << 32;
            const uint64_t direct = static_cast<uint64_t>(tagQwc | 0x50000000u) << 32;
            sq(list, ref, direct);
            list += 0x10u;
            r_a2 = 0x30000000u;
            r_a3 = ref;
            r_t0 = ref;
            r_t1 = direct;
        }
        else
        {
            const uint32_t refQwc = g.ld16(list - 0x10u) + tagQwc, directQwc = g.ld16(list - 4u) + tagQwc;
            g.st32(list - 0x10u, refQwc | 0x30000000u);
            g.st32(list - 4u, directQwc | 0x50000000u);
            r_a2 = 0x50000000u;
            r_a3 = imageTag;
            r_t0 = directQwc | 0x50000000u;
            r_t1 = 0x53;
        }
        data += qwc << 4;
        ++level;
        const int32_t last = g.ld8(ext + 0x16u) >> 2;
        lw >>= 1;
        lh >>= 1;
        if (last < static_cast<int32_t>(level))
            break;
    }
    uint32_t cacheEnd;
    if (g.ld32(ext + 0x2Cu) != 0)
    {
        // the palette: its transfer in front of it, then sent with the last level's buffer (texclut set) or alone
        if (g.ld64(texclutAt) != 0)
            g.st32(raster + 8u, data + 0x50u);
        const uint32_t palW = g.ld32(palWAt), palH = g.ld32(palHAt);
        const uint32_t pal = g.ld32(raster + 8u);
        sq(pal - 0x40u, g.ld64(texclutAt), 0x51);
        sq(pal - 0x30u, sext(palW) | static_cast<uint64_t>(palH) << 32, 0x52);
        sq(pal - 0x20u, 0, 0x53);
        sq(pal - 0x50u, kGifAD3, kAD);
        const uint32_t qwords = sra(palW * palH * g.ld32(palBpeAt), 4);
        sq(pal - 0x10u, sext(qwords) | kImage, 0);
        const uint32_t tagQwc = (qwords & 0x7FFFu) + 5u;
        sq(list, kCntTag, kCntTagHi);
        list += 0x10u;
        sq(list, kGifAD1, kAD);
        list += 0x10u;
        r_a2 = sext(palW);
        if (g.ld64(texclutAt) != 0)
        {
            const uint64_t lo = g.ld64((list - 0x40u) & ~0xFu), hi = g.ld64(((list - 0x40u) & ~0xFu) + 8u);
            sq(list, lo, hi); // the last level's BITBLTBUF again
            list += 0x10u;
            if ((g.ld8(raster + 0x21u) & 0x40u) == 0)
            {
                // into the last level's ref tag: one buffer less
                const uint32_t p = g.ld32(raster + 4u);
                g.st32(p, g.ld32(p) - 1u);
                const uint32_t refQwc = g.ld16(list - 0x40u) + tagQwc, directQwc = g.ld16(list - 0x34u) + tagQwc;
                g.st32(list - 0x40u, refQwc | 0x30000000u);
                g.st32(list - 0x34u, directQwc | 0x50000000u);
                r_a2 = 0x30000000u;
            }
        }
        else
        {
            const uint64_t cpsm = cpsmNow();
            const uint64_t bitblt = cpsm << 24 | static_cast<uint64_t>(g.ld32(ext + 0x10u)) << 32 | 0x10000u | cpsm << 56 |
                                    0x0001000000000000ull;
            sq(list, bitblt, 0x50);
            list += 0x10u;
            r_a2 = 0x0001000000000000ull;
        }
        const uint64_t id = (g.ld8(raster + 0x21u) & 0x40u) ? 0x10000000u : 0x30000000u; // cnt / ref
        const uint64_t tag = (tagQwc | id) | static_cast<uint64_t>(pal - 0x50u) << 32;
        const uint64_t direct = static_cast<uint64_t>(tagQwc | 0x50000000u) << 32;
        sq(list, tag, direct);
        r_a3 = tag;
        r_t0 = tag;
        r_t1 = direct;
        data = pal;
    }
    if (g.ld32(raster + 8u) != 0)
    {
        cacheEnd = g.ld32(ext + 0x2Cu) + g.ld32(raster + 8u) + 0x2Fu;
        argRegs(r_a2, r_a3, r_t0, r_t1, sext(data), sext(list));
    }
    else
    {
        cacheEnd = ((g.ld32(raster + 4u) + listBytes + 0x70u) & ~0x7Fu) + ((g.ld32(ext + 0x28u) + 0x7Fu) & ~0x7Fu);
        argRegs(sext(0xFFFFFF80u), r_a3, r_t0, r_t1, sext(data), sext(list));
    }
    call(rdram, ctx, runtime, 0x321B90u, {g.ld32(raster + 4u), cacheEnd}); // flush the packet from the data cache
    return pixelsDone();
}
