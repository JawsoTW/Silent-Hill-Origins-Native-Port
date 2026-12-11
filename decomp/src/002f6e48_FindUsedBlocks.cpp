// 0x2F6E48 FindUsedBlocks (dev, info, out): info = {page size, pages per block, pages}; for each block after the first (up to 16 found) reads
// its first pages into the buffer at 0x720CC0 (0x2F7968(dev, buf, block * pages per block, 0x800 / page size)) and lists the
// block in out when any word there is not 0xFFFFFFFF (erased); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F6E48, FindUsedBlocks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t sp = reg(ctx, 29), dev = arg(ctx, 0), info = arg(ctx, 1);
    uint32_t out = arg(ctx, 2);
    const uint32_t buf = 0x720CC0u;
    const uint32_t perBlock = g.ld32(info + 4);
    if (perBlock == 0)
        divZeroBreak(rdram, ctx, runtime);
    const int32_t blocks = static_cast<int32_t>(divLo(ctx, g.ld32(info + 8), perBlock));
    g.st32(sp, dev);
    int32_t found = 0;
    for (int32_t block = 1; block < blocks && found < 16; block++)
    {
        const uint32_t pageSize = g.ld32(info), pagesPer = g.ld32(info + 4);
        const uint32_t pages = divuLo(ctx, 0x800, pageSize);
        if (pageSize == 0)
            divZeroBreak(rdram, ctx, runtime);
        setReg(ctx, 8, 0); // t0 = 0, as the game leaves it
        jal(rdram, ctx, runtime, 0x2F7968u, {g.ld32(sp), buf, static_cast<uint32_t>(block) * pagesPer, pages});
        const uint32_t words = (g.ld32(info) * pages) >> 2;
        bool used = false;
        for (uint32_t k = 0; k < words; k++)
            if (g.ld32(buf + k * 4) != 0xFFFFFFFFu)
            {
                used = true;
                break;
            }
        if (used)
        {
            g.st32(out, static_cast<uint32_t>(block));
            out += 4;
            found++;
        }
    }
    ret(ctx, 1);
}
