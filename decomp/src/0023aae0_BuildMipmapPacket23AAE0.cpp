// 0x23AAE0 BuildMipmapPacket23AAE0(raster) (GS packet that makes a raster's mip levels on the GS itself: each level
// is drawn from the one above at half size). The record is raster + *(0x6B416C): +8 TEX0 low word (TBP0 in the low
// 14 bits), +0xC TEX0 high word, +0x16 level count << 2, +0x18 .. +0x24 the MIPTBP1 / MIPTBP2 words. With no levels
// nothing is written (v0 keeps the offset).
// The packet room asked for (0x22EF58(0x80000000, n)) is levels * 9 + 9 + s, s adding 4 * (w / 64 - 1) per level
// while the width (halved each level) is over 64. Then at *(0x6B412C): a GIF tag (A+D, NLOOP levels * 9 + s + 8,
// EOP, PRIM / tag bits 0x845A << 45), register 0x14 = 0x60, TEST_1 = 0x30000, ZBUF_1 *(gp - 0x7BB0) with ZMSK,
// PRMODE 5 and XYOFFSET_1 0. For each level i:
//   - TEX0_1: the record's TEX0 (high word with bits 3-4 = 1); for levels 1-5 its TBP0 / TBW (low 20 bits) come from
//     the level's MIPTBP field (+0x18 / +0x1C / +0x20 / +0x24 as a 64-bit pair, plus TBP0 in all three 20-bit
//     fields), and a constant is added that moves the PSM field to the level's format.
//   - FRAME_1: TEX0's PSM (bits 20-25) moved to bits 24-29, and FBP / FBW from the next level's address (levels
//     0-5); its low 5 bits (the block inside the page) pick the drawing offset: for 32-bit PSMs (< 2) the block's
//     x / y in an 8 x 4 grid of 8 x 8 blocks, for PSMCT16S (0xA) in a 4 x 8 grid of 16 x 8.
//   - SCISSOR_1 at that offset, half the size; then strips of 64 source pixels: UV, XYZ2, UV, XYZ2 (sprites drawing
//     the level above at half size), TEXFLUSH, and FRAME_1 = 0x10000.
// Last *(gp - 0x7B2C) = 1 and TEST_1 *(gp - 0x7BA0), ZBUF_1 *(gp - 0x7BB0) and PRMODE *(gp - 0x7B80) come back.
// Returns the packet pointer before the last quad.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x23AAE0, BuildMipmapPacket23AAE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    static const uint32_t kSave[5] = {0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s4
    for (int i = 0; i < 5; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        for (int i = 0; i < 5; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t gp = reg(ctx, 28);
    auto put = [&](uint64_t lo, uint64_t hi) // one A+D quad at the packet pointer, which moves on
    {
        const uint32_t at = g.ld32(0x6B412Cu);
        st<uint64_t>(rdram, at & ~15u, lo);
        st<uint64_t>(rdram, (at & ~15u) + 8u, hi);
        g.st32(0x6B412Cu, at + 0x10u);
    };
    const uint32_t raster = reg(ctx, 4);
    const uint32_t offset = g.ld32(0x6B416Cu);
    const uint32_t record = raster + offset;
    setReg64(ctx, 19, reg64(ctx, 4));
    setReg64(ctx, 16, sext(record));
    auto levels = [&]() { return static_cast<uint32_t>(g.ld8(record + 0x16u)) >> 2; };
    auto lwu = [&](uint32_t o) { return static_cast<uint64_t>(g.ld32(record + o)); };
    if (levels() == 0)
        return finish(sext(offset));

    // the packet size: 4 * (w / 64 - 1) more per level while the width is over 64
    uint32_t width = g.ld32(raster + 0xCu), extra = 0;
    const uint64_t tbp = g.ld32(record + 8u) & 0x3FFFu;
    const uint64_t base = tbp | (tbp << 20) | (tbp << 40); // TBP0 into each 20-bit MIPTBP field
    if (width >= 0x41u)
        for (uint32_t n = levels(); ;)
        {
            --n;
            extra += ((width >> 6) - 1u) * 4u;
            width >>= 1;
            if (n == 0 || width < 0x41u)
                break;
        }
    setReg64(ctx, 17, base);
    setReg64(ctx, 18, extra);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, levels() * 9u + extra + 9u});

    put(static_cast<uint64_t>((levels() * 9u + extra + 8u) | 0x8000u) | (0x845Aull << 45), 0xE);
    put(0x60, 0x14);
    put(0x30000, 0x47); // TEST_1
    put(ld<uint64_t>(rdram, gp - 0x7BB0u) | 0x100000000ull, 0x4E); // ZBUF_1, ZMSK
    put(5, 0x8); // PRMODE
    put(0, 0x18); // XYOFFSET_1

    uint32_t w = g.ld32(raster + 0xCu), h = g.ld32(raster + 0x10u);
    for (uint32_t i = 0; i < levels(); ++i)
    {
        const uint64_t tex0Hi = static_cast<uint64_t>((sext(g.ld32(record + 0xCu)) & 0xFFFFFFFFFFFFFFE7ull) | 8u) << 32;
        uint64_t reg64v = lwu(8) | tex0Hi;
        const uint64_t keep = reg64v & 0xFFFFFFFFFFF00000ull;
        switch (i) // TBP0 / TBW of this level, and the PSM moved on
        {
        case 1: reg64v = (keep | ((lwu(0x18) + base) & 0xFFFFFu)) + 0xFFFFFFFFBC000000ull; break;
        case 2: reg64v = (keep | ((((lwu(0x18) | (lwu(0x1C) << 32)) + base) >> 20) & 0xFFFFFu)) + 0xFFFFFFFF78000000ull; break;
        case 3: reg64v = (keep | ((((lwu(0x1C) << 32) + base) >> 40) & 0xFFFFFu)) + 0xFFFFFFFF34000000ull; break;
        case 4: reg64v = (keep | ((lwu(0x20) + base) & 0xFFFFFu)) + 0xFFFFFFFEF0000000ull; break;
        case 5: reg64v = (keep | ((((lwu(0x20) | (lwu(0x24) << 32)) + base) >> 20) & 0xFFFFFu)) + 0xFFFFFFFEAC000000ull; break;
        default: break;
        }
        put(reg64v, 0x6); // TEX0_1

        uint64_t frame1 = (reg64v & 0x3F00000u) << 4; // the PSM, moved to FRAME_1's
        uint64_t block = 0;
        if (i < 6) // FBP / FBW from the next level's address; its low 5 bits are the block inside the page
        {
            uint64_t next;
            switch (i)
            {
            case 0: next = lwu(0x18) + base; break;
            case 3: next = lwu(0x20) + base; break;
            case 1: next = ((lwu(0x18) | (lwu(0x1C) << 32)) + base) >> 20; break;
            case 4: next = ((lwu(0x20) | (lwu(0x24) << 32)) + base) >> 20; break;
            case 2: next = ((lwu(0x1C) << 32) + base) >> 40; break;
            default: next = ((lwu(0x24) << 32) + base) >> 40; break;
            }
            frame1 |= ((next << 2) & 0x3F000u) | ((next >> 5) & 0x1FFu);
            block = next & 0x1Fu;
        }
        put(frame1, 0x4C); // FRAME_1

        const uint32_t psm = static_cast<uint32_t>(frame1 >> 24) & 0x3Fu;
        const uint32_t b = static_cast<uint32_t>(block);
        uint32_t x = 0, y = 0;
        if (psm < 2) // 8 x 4 blocks of 8 x 8
        {
            const int32_t n = static_cast<int32_t>((b & 1u) | ((b & 2u) << 2) | ((b & 4u) >> 1) | ((b & 8u) << 1) | ((b & 0x10u) >> 2));
            y = static_cast<uint32_t>(n & 0x38);
            x = static_cast<uint32_t>(n - static_cast<int32_t>(y)) << 3;
        }
        else if (psm == 0xAu) // 4 x 8 blocks of 16 x 8
        {
            const int32_t n = static_cast<int32_t>(((b & 1u) << 2) | ((b & 2u) >> 1) | ((b & 4u) << 2) | (b & 8u) | ((b & 0x10u) >> 3));
            const int32_t row = (n >= 0 ? n : n + 3) >> 2;
            y = static_cast<uint32_t>(row) << 3;
            x = static_cast<uint32_t>(n - (row << 2)) << 4;
        }
        const uint32_t halfW = w >> 1, halfH = h >> 1;
        const uint32_t bottom = y + halfH;
        put(static_cast<uint64_t>(x) | (static_cast<uint64_t>(x + halfW - 1u) << 16) | (static_cast<uint64_t>(y) << 32) |
                (static_cast<uint64_t>(bottom - 1u) << 48),
            0x40); // SCISSOR_1
        setReg64(ctx, 18, i + 1u);
        setReg64(ctx, 19, halfH);
        if (w != 0) // sprites in strips of 64 source pixels
        {
            const uint32_t srcBottom = (h + 1u) << 20, dstBottom = bottom << 20, top = y << 20;
            uint32_t u = (w < 0x41u ? w : 0x40u) + 1u, v = 0x10;
            setReg64(ctx, 20, 0x100000);
            for (uint32_t done = 0; done < w; done += 0x40u, u += 0x40u, v += 0x400u)
            {
                put(v | 0x100000u, 0x3); // UV
                const uint32_t left = x + (done >> 1);
                put((left << 4) | top, 0x5); // XYZ2
                put((u << 4) | srcBottom, 0x3);
                const uint32_t right = halfW < 0x40u ? left + halfW : left + 0x20u;
                put((right << 4) | dstBottom, 0x5);
            }
        }
        put(0, 0x3F); // TEXFLUSH
        put(0x10000, 0x4C);
        w = halfW;
        h = halfH;
    }
    st<uint32_t>(rdram, gp - 0x7B2Cu, 1);
    put(ld<uint64_t>(rdram, gp - 0x7BA0u), 0x47); // TEST_1
    put(ld<uint64_t>(rdram, gp - 0x7BB0u), 0x4E); // ZBUF_1
    const uint32_t last = g.ld32(0x6B412Cu);
    put(ld<uint64_t>(rdram, gp - 0x7B80u), 0x8); // PRMODE
    finish(sext(last));
}
