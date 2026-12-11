// 0x2B93E0 FinishSolverBlock (solver): pads the current block's row count (solver+0xB8[solver+0xF8]) up to a multiple of 4 with empty rows
// (0x2B91D8 with the zero row at 0x6AE668), takes the padding back off the count, then moves every row array pointer
// (+4 and +0x98 by rows, +0x14..+0x8C by rows / 4) on, adds the rows to solver+0xDC[+0xE0] and +0x108, the old count to
// solver+0xD0[+0xD4], +0x100 and +0x104, and counts one more block (+0xC4[+0xD4], +0xB0, +0xF8). Returns the new block number
#include "decomp_d.h"

PS2X_DECOMP(0x2B93E0, FinishSolverBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t s = arg(ctx, 0);
    const uint32_t rows = g.ld32(g.ld32(s + 0xB8) + g.ld32(s + 0xF8) * 4);
    const uint32_t padded = (rows + 3) & ~3u;
    for (uint32_t n = rows; n != padded; ++n)
        jal(rdram, ctx, runtime, 0x2B91D8u, {s, 0x6AE668u});
    const uint32_t quads = static_cast<uint32_t>(static_cast<int32_t>(padded) >> 2);
    const uint32_t countAt = g.ld32(s + 0xB8) + g.ld32(s + 0xF8) * 4;
    const uint32_t blockRows = g.ld32(s + 0xDC), blockStarts = g.ld32(s + 0xD0);
    g.st32(countAt, g.ld32(countAt) - (padded - rows));
    static const uint32_t kByFour[] = {0x14, 0x20, 0x2C, 0x38, 0x44, 0x50, 0x5C, 0x68, 0x8C};
    uint32_t byFour[9];
    const uint32_t first = g.ld32(s + 4) + padded;
    for (int i = 0; i < 9; ++i)
        byFour[i] = g.ld32(s + kByFour[i]) + quads;
    const uint32_t last = g.ld32(s + 0x98) + padded, blocks = g.ld32(s + 0xB0) + 1;
    const uint32_t rowsAt = g.ld32(s + 0xE0) * 4 + blockRows;
    g.st32(s + 4, first);
    for (int i = 0; i < 9; ++i)
        g.st32(s + kByFour[i], byFour[i]);
    g.st32(s + 0xB0, blocks);
    g.st32(s + 0x98, last);
    g.st32(rowsAt, g.ld32(rowsAt) + padded);
    const uint32_t startAt = g.ld32(s + 0xD4) * 4 + blockStarts;
    g.st32(startAt, g.ld32(startAt) + rows);
    const uint32_t countsAt = g.ld32(s + 0xD4) * 4 + g.ld32(s + 0xC4);
    g.st32(countsAt, g.ld32(countsAt) + 1);
    const uint32_t a = g.ld32(s + 0x100) + rows, b = g.ld32(s + 0x104) + rows, c = g.ld32(s + 0x108) + padded;
    const uint32_t block = g.ld32(s + 0xF8) + 1;
    g.st32(s + 0x100, a);
    g.st32(s + 0x104, b);
    g.st32(s + 0xF8, block);
    g.st32(s + 0x108, c);
    ret(ctx, block);
}
