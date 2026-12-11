// 0x2FE8F0 MpegAddPredictionBlock (dec, ref, mbY, mbX, y, rows, x, yOffset, then on the stack dy, dx, half, dir)
// (libmpeg motion compensation): adds a prediction to the current picture's list (dec +0x820 picks the 0x140-byte
// picture record at +0x5A0; its count at +0x6CC): a luma entry of 0x1C bytes at +0x48 and a chroma one at +0xB8 get the
// source position inside its 16x16 (8x8) macroblock, the destination in the output buffer (+0x830), the rows to copy
// before and after a macroblock edge (field pictures count rows in halves), the source addresses (the reference picture's
// base +0 and width +0x10 in macroblocks of 0x180 bytes, or the work buffer at +0x5A0 when +0x87C is 0) and the
// interpolation routines from 0x686788 / 0x6867A8 by the half-pixel flags; returns the new count
#include "decomp_d.h"

PS2X_DECOMP(0x2FE8F0, MpegAddPredictionBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0), ref = arg(ctx, 1);
    const int32_t mbY = static_cast<int32_t>(arg(ctx, 2)), mbX = static_cast<int32_t>(arg(ctx, 3));
    const int32_t y = static_cast<int32_t>(arg(ctx, 4)), rows = static_cast<int32_t>(arg(ctx, 5));
    const int32_t x = static_cast<int32_t>(arg(ctx, 6)), yOffset = static_cast<int32_t>(arg(ctx, 7));
    const uint32_t sp = reg(ctx, 29);
    const int32_t dx = static_cast<int32_t>(g.ld32(sp + 0)), dy = static_cast<int32_t>(g.ld32(sp + 8));
    const uint32_t shift = g.ld32(sp + 0x10) & 31, dir = g.ld32(sp + 0x18);
    const uint32_t cur = g.ld32(dec + 0x820);
    const uint32_t pic = dec + cur * 0x140; // the picture record: +0x5A0 work buffer, +0x6CC count
    const uint32_t n = g.ld32(pic + 0x6CC);
    const uint32_t luma = pic + 0x5A0 + n * 0x1C + 0x48, chroma = pic + 0x5A0 + n * 0x1C + 0xB8;
    const uint32_t out = g.ld32(dec + 0x830);
    // luma: source macroblock and position inside it
    const int32_t lx = (dx >> 1) + x;
    const int32_t ly = (shift != 0 ? (dy >> 1) << 1 : dy >> 1) + yOffset + (y + mbY);
    const int32_t mbSrcX = lx >> 4, mbSrcY = ly >> 4;
    const uint32_t width = g.ld32(ref + 0x10), base = g.ld32(ref + 0);
    const uint32_t srcMb = static_cast<uint32_t>(mbSrcX) * width + static_cast<uint32_t>(mbSrcY);
    const uint32_t src = base + srcMb * 0x180, srcBelow = (srcMb + width) * 0x180 + base;
    const int32_t inX = lx - (mbSrcX << 4), inY = ly - (mbSrcY << 4);
    g.st32(luma + 4, static_cast<uint32_t>(inX));
    g.st32(pic + n * 4 + 0x5A8, src);
    g.st32(pic + n * 4 + 0x5B8, srcBelow);
    g.st32(luma + 0, out + ((static_cast<uint32_t>(mbX) + static_cast<uint32_t>(y)) << 5));
    // rows before / after the macroblock edge
    auto split = [&](uint32_t at, int32_t rows, int32_t inRow, int32_t size, bool half) {
        const int32_t reach = static_cast<int32_t>(static_cast<uint32_t>(rows) << shift) + inRow;
        if (reach < (half ? size : size + 1))
        {
            g.st32(at + 8, static_cast<uint32_t>(rows));
            g.st32(at + 0xC, 0);
            return;
        }
        const int32_t before = (size >> shift) - (inRow >> shift) - (half ? 1 : 0);
        g.st32(at + 8, static_cast<uint32_t>(before));
        g.st32(at + 0xC, static_cast<uint32_t>(rows - before));
    };
    split(luma, rows, inY, 0x10, (dy & 1) != 0);
    uint32_t work;
    if (g.ld32(dec + 0x87C) == 0)
    {
        work = g.ld32(dec + g.ld32(dec + 0x820) * 0x140 + 0x5A0) + n * 0x600;
        g.st32(luma + 0x14, work + (static_cast<uint32_t>(inY) << 4));
        g.st32(luma + 0x18, work + (static_cast<uint32_t>(inY) << 4) + 0x300);
    }
    else
    {
        work = src;
        g.st32(luma + 0x18, srcBelow + (static_cast<uint32_t>(inY) << 4));
        g.st32(luma + 0x14, src + (static_cast<uint32_t>(inY) << 4));
    }
    const uint32_t dirBits = dir << 2;
    const int32_t halfDx = (dx + static_cast<int32_t>(static_cast<uint32_t>(dx) >> 31)) >> 1; // dx / 2
    const int32_t sdy = dy + static_cast<int32_t>(static_cast<uint32_t>(dy) >> 31);
    const int32_t halfDy = sdy >> 1;
    const uint32_t lumaFilter = dirBits | ((static_cast<uint32_t>(dx) & 1) << 1) | (static_cast<uint32_t>(dy) & 1);
    g.st32(luma + 0x10, 0x10u << shift);
    // chroma: half the motion
    const int32_t cx = ((dx + static_cast<int32_t>(static_cast<uint32_t>(dx) >> 31)) >> 2) + (x >> 1);
    const int32_t cy = (shift != 0 ? (sdy >> 2) << 1 : sdy >> 2) + (yOffset >> 1) +
                       ((y >> 1) + mbY);
    const int32_t cmbX = cx >> 3, cmbY = cy >> 3;
    const int32_t cinX = cx - (cmbX << 3), cinY = cy - (cmbY << 3);
    g.st32(chroma + 4, static_cast<uint32_t>(cinX));
    g.st32(chroma + 0, out + (((static_cast<uint32_t>(mbX) + static_cast<uint32_t>(y >> 1)) << 4) + 0x200));
    split(chroma, rows >> 1, cinY, 8, (halfDy & 1) != 0);
    const uint32_t step = (static_cast<uint32_t>((cmbX - mbSrcX) * 2 + (cmbY - mbSrcY))) * 0x180;
    if (g.ld32(dec + 0x87C) == 0)
    {
        const uint32_t at = work + step;
        g.st32(chroma + 0x18, at + (static_cast<uint32_t>(cinY) << 3) + 0x400);
        g.st32(chroma + 0x14, at + (static_cast<uint32_t>(cinY) << 3) + 0x100);
    }
    else
    {
        const uint32_t row = (static_cast<uint32_t>(cinY) << 3) + 0x100;
        // the second chroma plane wraps into the macroblock below past 0x300
        const uint32_t first = step + row < 0x301 ? src + step + row : srcBelow + step + row - 0x300;
        g.st32(chroma + 0x14, first);
        g.st32(chroma + 0x18, srcBelow + step + row);
    }
    g.st32(chroma + 0x10, 8u << shift);
    const uint32_t chromaFilter = dirBits | ((static_cast<uint32_t>(halfDx) & 1) << 1) | (static_cast<uint32_t>(halfDy) & 1);
    const uint32_t lumaFn = g.ld32(0x686788u + lumaFilter * 4);
    const uint32_t rec = dec + g.ld32(dec + 0x820) * 0x140;
    const uint32_t count = g.ld32(rec + 0x6CC) + 1;
    g.st32(rec + n * 4 + 0x5C8, lumaFn);
    const uint32_t chromaFn = g.ld32(0x6867A8u + chromaFilter * 4);
    g.st32(rec + 0x6CC, count);
    g.st32(rec + n * 4 + 0x5D8, chromaFn);
    ret(ctx, count);
}
