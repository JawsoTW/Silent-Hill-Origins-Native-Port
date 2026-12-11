// 0x1ECA40 ReserveStreamBlocks(buf, want): makes room for `want` bytes in a stream buffer (read pos +8, end +0xC,
// first block +0x20, write block +0x14). While there is less than `want` (end - pos) and end < 0x40, a block is taken
// from the free list at 0x33E7A8 (cleared at +0 and +0x20C, the in-use count 0x33E7AC and its peak 0x33E7B0 go up), end
// grows by 8 and the block is appended (the first one also becomes the write block, +0x10 into it; later ones go on
// the last block's +0 link with +0x20C = block + 0x10). With no free block left it stops. Then n = min(want, room)
// is stored at +0x1C, 0x1ECDF8(buf, pos, room, n) fills it (result at +0x18), pos += n and n is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECA40, ReserveStreamBlocks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 0);
    const int64_t want = static_cast<int64_t>(reg64(ctx, 5)); // slt compares the whole register
    Frame f(ctx, 0x20);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x10), s0[0]);
    g.st64(f.at(0x18), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg(ctx, 16, buf);
    const auto room = [&](uint32_t end) {
        return static_cast<int64_t>(static_cast<int32_t>(end - g.ld32(buf + 8u)));
    };
    uint32_t end = g.ld32(buf + 0xCu);
    int64_t avail = room(end);
    setReg(ctx, 3, avail < want ? 1u : 0u);
    uint64_t n = static_cast<uint64_t>(want);
    bool decided = false; // n already set by the loop (want fits, or no free block)
    if (avail < want)
    {
        setReg(ctx, 9, 0x340000u);
        if (static_cast<int32_t>(end) < 0x40)
        {
            setReg(ctx, 8, 0x340000u);
            uint32_t blk = g.ld32(0x33E7A8u);
            for (;;)
            {
                if (blk == 0)
                {
                    n = static_cast<uint64_t>(avail);
                    decided = true;
                    break;
                }
                g.st32(0x33E7A8u, g.ld32(blk));
                g.st32(blk, 0);
                g.st32(blk + 0x20Cu, 0);
                const uint32_t used = g.ld32(0x33E7ACu) + 1u;
                g.st32(0x33E7ACu, used);
                if (static_cast<int32_t>(g.ld32(0x33E7B0u)) < static_cast<int32_t>(used))
                    g.st32(0x33E7B0u, used);
                end = g.ld32(buf + 0xCu) + 8u;
                const uint32_t pos = g.ld32(buf + 8u);
                setReg(ctx, 3, pos);
                const uint32_t first = g.ld32(buf + 0x20u);
                avail = static_cast<int64_t>(static_cast<int32_t>(end - pos));
                g.st32(buf + 0xCu, end);
                if (first == 0)
                {
                    g.st32(buf + 0x20u, blk);
                    g.st32(buf + 0x14u, blk + 0x10u);
                }
                else
                {
                    uint32_t last = first;
                    while (g.ld32(last) != 0)
                        last = g.ld32(last);
                    setReg(ctx, 3, last);
                    g.st32(last + 0x20Cu, blk + 0x10u);
                    g.st32(last, blk);
                }
                if (!(avail < want))
                {
                    decided = true;
                    break;
                }
                if (static_cast<int32_t>(g.ld32(buf + 0xCu)) >= 0x40)
                    break;
                blk = g.ld32(0x33E7A8u);
            }
        }
    }
    const bool less = avail < want;
    setReg(ctx, 2, !decided && less ? 1u : 0u);
    if (!decided && less)
        n = static_cast<uint64_t>(avail);
    g.st32(buf + 0x1Cu, static_cast<uint32_t>(n));
    setReg64(ctx, 7, n);
    setReg64(ctx, 6, static_cast<uint64_t>(avail));
    setReg(ctx, 5, g.ld32(buf + 8u));
    setReg(ctx, 4, buf);
    call(rdram, ctx, runtime, 0x1ECDF8u);
    const uint32_t res = reg(ctx, 2);
    const uint32_t pos = g.ld32(buf + 8u), got = g.ld32(buf + 0x1Cu);
    g.st32(buf + 0x18u, res);
    setReg(ctx, 3, pos + got);
    g.st32(buf + 8u, pos + got);
    std::memcpy(&ctx->r[16], s0, 16);
    setReg64(ctx, 31, ra);
    ret(ctx, got);
}
