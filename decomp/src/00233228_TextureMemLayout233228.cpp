// 0x233228 TextureMemLayout233228(width, height, psm, tbp, tbw, offsets, size, clut) (lays out a texture's mip levels
// in GS memory). psm is the GS pixel format; it picks the block and page size in pixels (32-bit formats 8 x 8 blocks in
// 64 x 32 pages, PSMT8 16 x 16 in 128 x 64, PSMT4 32 x 16 in 128 x 128, the rest 16 x 8 in 64 x 64; psm >= 0x3B also
// takes the last). The level count starts at 1 and grows while the smaller side, halved each time (signed), is still
// >= 9 and the count is below the limit at gp - 0x7B50. Per level it fills tbp[] (u64 block address), tbw[] (u64
// buffer width in 64-pixel units) and four stack tables: pages high, a u32 copy of the base block, and up to eight
// "free corner" slots (x, height, width, block). Level 0 is at block 0. Each next level (from the previous one's w, h)
//   - both sides >= a page: after the previous level's blocks, with its own width and page count;
//   - narrower than a page but tall: keeps the previous width / pages; if it fits on the row (row x + w < page width)
//     it is placed there (see below), else into the last free slot (then marks the row used), or with no slot, below;
//   - wide but shorter than a page: next to it down the page while it fits, else across;
//   - smaller both ways: placed on the row while x + w < the buffer width, else below once (while it fits and no
//     level went below before), else into the last free slot - with none left, slot -1, the word under the table.
// Placing on the row remembers the corner under it as a free slot. The second pass gives each level its position
// inside the current buffer (offsets[], y << 16 | x, 0 when a new buffer starts: another width or y >= 0x800), turns
// the block address of a buffer two or more pages wide into the GS page order, then swizzles its low five bits for the
// format (and sign-extends the word). For PSMT8 / PSMT4 a CLUT block goes to *clut (right after the image when the
// last level fills its buffer exactly, else at the buffer's end: 2 / 1 blocks before the next page row), with the same
// page and swizzle steps; *size gets the end of the last level in 64-byte words. Returns the size pointer.
// The 64-bit divisions and products go through the game's __udivdi3 / __muldi3 / __umoddi3.
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
// The five low block-number bits reordered for the GS block layout (kind 1-3); kinds 4-6 also flip bits 3 and 4.
uint32_t SwizzleBlock(uint32_t kind, uint32_t x)
{
    uint32_t v;
    switch (kind)
    {
    case 1: case 4:
        v = (x & ~0x1Fu) | ((x & 1u) << 1) | ((x & 2u) << 3) | ((x & 4u) >> 2) | (x & 8u) | ((x & 0x10u) >> 2);
        break;
    case 2: case 5:
        v = (x & ~0x1Eu) | ((x & 2u) << 1) | ((x & 4u) << 2) | ((x & 8u) >> 2) | ((x & 0x10u) >> 1);
        break;
    case 3: case 6:
        v = (x & ~0x1Fu) | ((x & 1u) << 1) | ((x & 2u) << 2) | ((x & 4u) >> 2) | ((x & 8u) >> 1) | (x & 0x10u);
        break;
    default:
        return x;
    }
    return kind >= 4 ? v ^ 0x18u : v;
}

uint32_t SwizzleKind(uint32_t psm)
{
    switch (psm)
    {
    case 0x00: case 0x01: case 0x13: case 0x1B: case 0x24: case 0x2C: return 2; // CT32 / CT24 / T8 / T8H / T4HL / T4HH
    case 0x02: case 0x14: return 3;                                            // CT16 / T4
    case 0x0A: return 1;                                                       // CT16S
    case 0x30: case 0x31: return 5;                                            // Z32 / Z24
    case 0x32: return 6;                                                       // Z16
    case 0x3A: return 4;                                                       // Z16S
    default: return 0;
    }
}
} // namespace

PS2X_DECOMP(0x233228, TextureMemLayout233228, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t ra = reg64(ctx, 31);
    Frame frame(ctx, 0x240);
    static const uint32_t kSave[9] = {0x230, 0x220, 0x210, 0x200, 0x1F0, 0x1E0, 0x1D0, 0x1C0, 0x1B0}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x1A0), ra);

    auto udiv = [&](uint64_t a, uint64_t b) { setReg64(ctx, 4, a); setReg64(ctx, 5, b); call(rdram, ctx, runtime, 0x1F6C28u); return reg64(ctx, 2); };
    auto umul = [&](uint64_t a, uint64_t b) { setReg64(ctx, 4, a); setReg64(ctx, 5, b); call(rdram, ctx, runtime, 0x1F9390u); return reg64(ctx, 2); };
    auto umod = [&](uint64_t a, uint64_t b) { setReg64(ctx, 4, a); setReg64(ctx, 5, b); call(rdram, ctx, runtime, 0x3299C8u); return reg64(ctx, 2); };
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    auto atLeast = [](uint32_t v, uint32_t min) { return min < v ? v : min; };
    auto ceilDiv = [](uint32_t v, uint32_t d) { return (v + d - 1u) / d; };

    uint32_t w = reg(ctx, 4), h = reg(ctx, 5);
    const uint32_t psm = reg(ctx, 6);
    const uint32_t tbpOut = reg(ctx, 7), tbwOut = reg(ctx, 8), offOut = reg(ctx, 9);
    const uint32_t sizeOut = reg(ctx, 10), clutOut = reg(ctx, 11);
    // the stack tables (u32 each, 8 entries); slot -1 of one table is the last word of the one before it
    const uint32_t pagesHigh = frame.at(0x00), baseTbp = frame.at(0x20), freeX = frame.at(0x40);
    const uint32_t freeH = frame.at(0x60), freeW = frame.at(0x80), freePos = frame.at(0xA0);
    auto slot = [](uint32_t table, int32_t i) { return table + static_cast<uint32_t>(i) * 4u; };
    auto tbp = [&](int32_t i) { return tbpOut + static_cast<uint32_t>(i) * 8u; };
    auto tbw = [&](int32_t i) { return tbwOut + static_cast<uint32_t>(i) * 8u; };

    uint32_t blockW = 0x10, blockH = 8, pageW = 0x40, pageH = 0x40;
    switch (psm < 0x3Bu ? psm : 0xFFu)
    {
    case 0x00: case 0x01: case 0x1B: case 0x24: case 0x2C: case 0x30: case 0x31:
        blockW = 8; blockH = 8; pageW = 0x40; pageH = 0x20;
        break;
    case 0x13:
        blockW = 0x10; blockH = 0x10; pageW = 0x80; pageH = 0x40;
        break;
    case 0x14:
        blockW = 0x20; blockH = 0x10; pageW = 0x80; pageH = 0x80;
        break;
    default:
        break;
    }
    const bool knownPsm = psm < 0x3Bu;
    const uint32_t pageWords = pageW >> 6, blocksPerPageRow = pageW / blockW;

    int32_t size = static_cast<int32_t>(w < h ? w : h), levels = 1;
    const int32_t maxLevels = static_cast<int32_t>(g.ld32(reg(ctx, 28) - 0x7B50u));
    while (size >= 9 && levels < maxLevels)
    {
        size >>= 1;
        ++levels;
    }

    st<uint64_t>(rdram, tbp(0), 0);
    st<uint64_t>(rdram, tbw(0), static_cast<uint32_t>(ceilDiv(w, pageW) * pageWords));
    g.st32(slot(pagesHigh, 0), ceilDiv(h, pageH));
    g.st32(slot(baseTbp, 0), 0);

    // pass 1: where each level goes
    uint32_t rowX = 0, rowY = 0, wentBelow = 0;
    int32_t used = 0; // free slots in use
    for (int32_t i = 1; i < levels; ++i)
    {
        const uint32_t nw = w >> 1, nh = h >> 1;
        const uint32_t cw = atLeast(w, blockW), ch = atLeast(h, blockH);
        // the last free slot takes the level if it is wider than it, or taller (moving its block down); else drop it
        auto intoFreeSlot = [&]()
        {
            const int32_t k = used - 1;
            const uint32_t needW = atLeast(nw, blockW);
            const uint32_t haveW = g.ld32(slot(freeW, k));
            const uint32_t pos = g.ld32(slot(freePos, k));
            st<uint64_t>(rdram, tbp(i), pos);
            if (needW < haveW)
            {
                g.st32(slot(freePos, k), pos + ceilDiv(nw, blockW));
                g.st32(slot(freeW, k), g.ld32(slot(freeW, k)) - needW);
                return;
            }
            const uint32_t needH = atLeast(nh, blockH);
            if (needH < g.ld32(slot(freeH, k)))
            {
                g.st32(slot(freePos, k), pos + ceilDiv(nh, blockH) * blocksPerPageRow);
                g.st32(slot(freeH, k), g.ld32(slot(freeH, k)) - needH);
                return;
            }
            used = k;
        };
        // next to the previous level on its row; the corner under it becomes a free slot
        auto onTheRow = [&](uint32_t x2)
        {
            g.st32(slot(freeX, used), rowX);
            g.st32(slot(freeH, used), ch);
            g.st32(slot(freeW, used), cw);
            rowX = x2;
            g.st32(slot(freePos, used), g.ld32(tbp(i - 1)) + ceilDiv(h, blockH) * blocksPerPageRow);
            st<uint64_t>(rdram, tbp(i), ld<uint64_t>(rdram, tbp(i - 1)) + ceilDiv(w, blockW));
            ++used;
        };

        if (w >= pageW && h >= pageH) // whole pages: straight after the previous level
        {
            const uint64_t prev = ld<uint64_t>(rdram, tbp(i - 1));
            st<uint64_t>(rdram, tbp(i), prev + static_cast<uint32_t>((w / blockW) * (h / blockH)));
            st<uint64_t>(rdram, tbw(i), static_cast<uint32_t>(ceilDiv(nw, pageW) * pageWords));
            const uint32_t low = g.ld32(tbp(i));
            g.st32(slot(pagesHigh, i), ceilDiv(nh, pageH));
            g.st32(slot(baseTbp, i), low);
        }
        else if (w < pageW && h >= pageH) // narrow and tall
        {
            g.st32(slot(baseTbp, i), g.ld32(slot(baseTbp, i - 1)));
            const uint64_t prevTbw = ld<uint64_t>(rdram, tbw(i - 1));
            const uint32_t prevPages = g.ld32(slot(pagesHigh, i - 1));
            st<uint64_t>(rdram, tbw(i), prevTbw);
            g.st32(slot(pagesHigh, i), prevPages);
            const uint32_t x2 = rowX + cw;
            if (x2 < pageW)
                onTheRow(x2);
            else if (used != 0)
            {
                intoFreeSlot();
                wentBelow = 1;
            }
            else // below the previous level
            {
                const uint64_t prev = ld<uint64_t>(rdram, tbp(i - 1));
                rowY += ch;
                st<uint64_t>(rdram, tbp(i), prev + static_cast<uint32_t>(ceilDiv(h, blockH) * blocksPerPageRow));
            }
        }
        else if (w >= pageW) // wide and short
        {
            g.st32(slot(baseTbp, i), g.ld32(slot(baseTbp, i - 1)));
            const uint32_t y2 = rowY + ch;
            const uint64_t prevTbw = ld<uint64_t>(rdram, tbw(i - 1));
            const uint32_t prevPages = g.ld32(slot(pagesHigh, i - 1));
            st<uint64_t>(rdram, tbw(i), prevTbw);
            g.st32(slot(pagesHigh, i), prevPages);
            if (y2 < pageH) // down the page: one block row per page across the buffer
            {
                rowY = y2;
                const uint64_t rows = static_cast<uint32_t>(ceilDiv(h, blockH) * blocksPerPageRow);
                const uint64_t step = umul(rows, udiv(prevTbw, pageWords));
                st<uint64_t>(rdram, tbp(i), ld<uint64_t>(rdram, tbp(i - 1)) + step);
            }
            else // across
            {
                const uint64_t prev = ld<uint64_t>(rdram, tbp(i - 1));
                rowX += cw;
                st<uint64_t>(rdram, tbp(i), prev + ceilDiv(w, blockW));
            }
        }
        else // smaller than a page both ways
        {
            g.st32(slot(baseTbp, i), g.ld32(slot(baseTbp, i - 1)));
            const uint32_t x2 = rowX + cw;
            const uint64_t prevTbw = ld<uint64_t>(rdram, tbw(i - 1));
            const uint32_t prevPages = g.ld32(slot(pagesHigh, i - 1));
            g.st32(slot(pagesHigh, i), prevPages);
            st<uint64_t>(rdram, tbw(i), prevTbw);
            if (static_cast<uint64_t>(x2) < (prevTbw << 6))
                onTheRow(x2);
            else if (rowY + ch < prevPages * pageH && wentBelow == 0) // below, once
            {
                const uint64_t prev = ld<uint64_t>(rdram, tbp(i - 1));
                rowY += h; // the level's own height, not rounded up to a block
                wentBelow = static_cast<uint32_t>(i);
                st<uint64_t>(rdram, tbp(i), prev + static_cast<uint32_t>(ceilDiv(h, blockH) * blocksPerPageRow));
            }
            else
                intoFreeSlot();
        }
        w = nw;
        h = nh;
    }

    // the CLUT's block
    const int32_t last = levels - 1;
    uint64_t clut = 0;
    const uint64_t lastBufW = ld<uint64_t>(rdram, tbw(last)) << 6;
    const bool exact = lastBufW == w && g.ld32(slot(pagesHigh, last)) * pageH == h;
    if (exact && psm - 0x13u < 2u) // right after the last level
    {
        uint64_t blocks = udiv(lastBufW, blockW);
        blocks = umul(blocks, h);
        blocks = udiv(blocks, blockH);
        clut = sx(g.ld32(slot(baseTbp, last)) + static_cast<uint32_t>(blocks));
    }
    else if (!exact && psm == 0x13u) // PSMT8: two blocks before the end of the buffer's page row
    {
        const uint64_t bufW = ld<uint64_t>(rdram, tbw(last)) << 6;
        const uint64_t base = sx(g.ld32(slot(baseTbp, last)));
        uint64_t end = base + (umul(udiv(bufW, pageW), sx(g.ld32(slot(pagesHigh, last)))) << 5);
        end -= umul(udiv(bufW, pageW), blocksPerPageRow);
        clut = sx(static_cast<uint32_t>(end - 2u));
    }
    else if (!exact && psm == 0x14u) // PSMT4: the block before the end
    {
        const uint64_t bufW = ld<uint64_t>(rdram, tbw(last)) << 6;
        const uint64_t base = sx(g.ld32(slot(baseTbp, last)));
        const uint64_t end = base + (umul(udiv(bufW, pageW), sx(g.ld32(slot(pagesHigh, last)))) << 5);
        clut = sx(static_cast<uint32_t>(end - 1u));
    }

    // a buffer two or more pages wide holds its blocks in GS page order
    auto pageOrder = [&](uint64_t block, uint32_t bufTbw, bool wide64) -> uint64_t
    {
        const uint32_t rowBlocks = (bufTbw << 6) / blockW;
        const uint32_t pageBlocks = pageW / blockW;
        const uint32_t span = (bufTbw << 11) / pageW;
        if (wide64)
        {
            const uint64_t across = block & static_cast<uint32_t>(rowBlocks - pageBlocks);
            const uint64_t high = block & static_cast<uint32_t>(~(span - pageBlocks));
            uint64_t v = high | umul(across, static_cast<uint32_t>(span / rowBlocks));
            return v | udiv(block & static_cast<uint32_t>(span - rowBlocks), static_cast<uint32_t>(rowBlocks / pageBlocks));
        }
        const uint32_t b = static_cast<uint32_t>(block);
        return (b & ~(span - pageBlocks)) | ((b & (rowBlocks - pageBlocks)) * (span / rowBlocks)) |
               ((b & (span - rowBlocks)) / (rowBlocks / pageBlocks));
    };

    // pass 2: each level's place in its buffer, then the block order
    uint32_t curTbw = static_cast<uint32_t>(ld<uint64_t>(rdram, tbw(0)));
    uint32_t bufBase = g.ld32(slot(baseTbp, 0));
    for (int32_t j = 0; j < levels; ++j)
    {
        const uint64_t levelTbw = ld<uint64_t>(rdram, tbw(j));
        bool fresh = static_cast<uint64_t>(curTbw) != levelTbw;
        if (!fresh)
        {
            const uint64_t rel = ld<uint64_t>(rdram, tbp(j)) - bufBase;
            const uint64_t bufW = static_cast<uint32_t>(curTbw << 6);
            const uint64_t y = umul(udiv(umul(rel, blockW), bufW), blockH);
            if (y < 0x800u)
            {
                const uint32_t x = static_cast<uint32_t>(umod(umul(rel, blockW), bufW));
                const uint32_t y2 = static_cast<uint32_t>(umul(udiv(umul(rel, blockW), bufW), blockH));
                g.st32(offOut + static_cast<uint32_t>(j) * 4u, (y2 << 16) | x);
            }
            else
                fresh = true;
        }
        if (fresh) // a new buffer starts here
        {
            curTbw = static_cast<uint32_t>(levelTbw);
            bufBase = g.ld32(slot(baseTbp, j));
            g.st32(offOut + static_cast<uint32_t>(j) * 4u, 0);
        }
        if ((curTbw << 6) / pageW >= 2u)
            st<uint64_t>(rdram, tbp(j), pageOrder(ld<uint64_t>(rdram, tbp(j)), curTbw, true));
        const uint32_t low = g.ld32(tbp(j));
        st<uint64_t>(rdram, tbp(j), sx(knownPsm ? SwizzleBlock(SwizzleKind(psm), low) : low));
    }

    uint32_t clutBlock = static_cast<uint32_t>(clut);
    if ((curTbw << 6) / pageW >= 2u)
        clutBlock = static_cast<uint32_t>(pageOrder(clutBlock, curTbw, false));
    if (knownPsm)
        clutBlock = SwizzleBlock(SwizzleKind(psm), clutBlock);
    g.st32(clutOut, clutBlock);

    // the end of the last level, in 64-byte words
    const uint64_t perRow = udiv(ld<uint64_t>(rdram, tbw(last)) << 6, blockW);
    const uint32_t base = g.ld32(slot(baseTbp, last));
    const uint32_t blockRows = (g.ld32(slot(pagesHigh, last)) * pageH) / blockH;
    const uint64_t blocks = umul(perRow, blockRows);
    g.st32(sizeOut, (base + static_cast<uint32_t>(blocks)) << 6);

    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x1A0)));
    setReg64(ctx, 3, sx(frame.at(static_cast<uint32_t>(last) * 4u)));
    setReg64(ctx, 2, sx(sizeOut));
    ctx->pc = reg(ctx, 31);
}
