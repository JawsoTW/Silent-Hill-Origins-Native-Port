// 0x2F68A0 CacheStreamSector (channel, data, offset): sector = channel's start (+0x34 of its 0x184-byte record at 0x686340) + offset,
// block = sector * (+0x2A) / (+0x2C); the channel's cache at 0x71CC80 + channel * 0x2010 (+0 first sector, +4 last, +8 block, +0xC
// count, +0x10 eight 1 KB slots): an empty cache (first -1), or the next sector of the same block with room, takes the 1 KB of data
// in the next slot and returns 1; anything else flushes it with 0x2F6830(channel) first, starts it again with this sector and
// returns that call's result
#include "decomp_d.h"

PS2X_DECOMP(0x2F68A0, CacheStreamSector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t channel = arg(ctx, 0), data = arg(ctx, 1);
    const uint32_t info = 0x686340u + channel * 0x184;
    const uint32_t sector = arg(ctx, 2) + g.ld32(info + 0x34);
    const int32_t scaled = static_cast<int32_t>(sector * g.ld16(info + 0x2A));
    const uint32_t per = g.ld16(info + 0x2C);
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1, and the game's break 7 goes to handleBreak and the game
    // keeps going; on the PS2 the break traps first.
    int32_t block;
    if (per == 0)
    {
        runtime->handleBreak(rdram, ctx);
        block = scaled < 0 ? 1 : -1;
    }
    else
        block = scaled / static_cast<int32_t>(per);
    const uint32_t cache = 0x71CC80u + channel * 0x2010;
    const auto copyIn = [&](uint32_t to) {
        for (uint32_t k = 0; k < 0x400; k++)
            g.st8(to + k, g.ld8(data + k));
    };
    const auto start = [&] {
        g.st32(cache, sector);
        g.st32(cache + 4, sector);
        g.st32(cache + 8, static_cast<uint32_t>(block));
        g.st32(cache + 0xC, 0);
        copyIn(cache + 0x10);
        g.st32(cache + 0xC, g.ld32(cache + 0xC) + 1);
    };
    if (g.ld32(cache) == 0xFFFFFFFFu)
    {
        start();
        ret(ctx, 1);
        return;
    }
    if (sector == g.ld32(cache + 4) + 1 && static_cast<int32_t>(g.ld32(cache + 0xC)) < 8 &&
        g.ld32(cache + 8) == static_cast<uint32_t>(block))
    {
        g.st32(cache + 4, sector);
        copyIn(cache + (g.ld32(cache + 0xC) << 10) + 0x10);
        g.st32(cache + 0xC, g.ld32(cache + 0xC) + 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t flushed = jal(rdram, ctx, runtime, 0x2F6830u, {channel});
    start();
    ret(ctx, flushed);
}
