// 0x29C830 IoSaveForBackup29C830(fp) (C library, save_for_backup): keeps the bytes the stream's markers still need.
// least = 0x29C650(fp) (the lowest marker offset, negative when it reaches into the old backup area); needed =
// (egptr +8 - eback +0xC) - least. A backup area (+0x24 base, +0x2C end) too small is replaced by a new one of
// needed + 100 bytes (malloc 0x3151C8, -1 when it fails; the old one freed by 0x315218) holding the old backup tail
// and the get area; else the bytes are moved inside it (0x3123F8 memmove / 0x1D7F70 memcpy). +0x28 = base + the free
// room in front, and each marker (+0x30 list, +0 next) has its offset (+8) moved down by the get area's size.
// Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C830, IoSaveForBackup29C830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t fp = arg(ctx, 0);
    const int32_t least = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29C650u, {fp}));
    const uint32_t eback = g.ld32(fp + 0xCu), backupEnd = g.ld32(fp + 0x2Cu), backupBase = g.ld32(fp + 0x24u);
    const int32_t needed = static_cast<int32_t>(g.ld32(fp + 8u) - eback) - least;
    const int32_t have = static_cast<int32_t>(backupEnd - backupBase);
    uint32_t base, room;
    if (have < needed)
    {
        room = 100;
        // a1-t0 as the game's loads leave them (the malloc call sees them)
        const uint32_t area = call(rdram, ctx, runtime, 0x3151C8u,
                                   {static_cast<uint32_t>(needed) + 100u, eback, static_cast<uint32_t>(have),
                                    g.ld32(fp + 8u), backupEnd});
        if (area == 0)
            return ret(ctx, 0xFFFFFFFFu);
        const uint32_t start = area + 100u;
        if (least < 0)
        {
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {start, g.ld32(fp + 0x2Cu) + static_cast<uint32_t>(least), static_cast<uint32_t>(-least)});
            const uint32_t from = g.ld32(fp + 0xCu);
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {start - static_cast<uint32_t>(least), from, g.ld32(fp + 8u) - from});
        }
        else
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {start, g.ld32(fp + 0xCu) + static_cast<uint32_t>(least), static_cast<uint32_t>(needed)});
        const uint32_t old = g.ld32(fp + 0x24u);
        if (old != 0)
            call(rdram, ctx, runtime, 0x315218u, {old});
        g.st32(fp + 0x2Cu, start + static_cast<uint32_t>(needed));
        g.st32(fp + 0x24u, area);
        base = area;
    }
    else
    {
        room = static_cast<uint32_t>(have - needed);
        if (least < 0)
        {
            call(rdram, ctx, runtime, 0x3123F8u,
                 {backupBase + room, backupEnd + static_cast<uint32_t>(least), static_cast<uint32_t>(-least)});
            const uint32_t from = g.ld32(fp + 0xCu);
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {g.ld32(fp + 0x24u) + room - static_cast<uint32_t>(least), from, g.ld32(fp + 8u) - from});
        }
        else if (needed > 0)
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {backupBase + room, eback + static_cast<uint32_t>(least), static_cast<uint32_t>(needed)});
        else
            setReg(ctx, 6, static_cast<uint32_t>(needed));
        base = g.ld32(fp + 0x24u);
    }
    const uint32_t shift = g.ld32(fp + 8u) - g.ld32(fp + 0xCu);
    setReg(ctx, 7, g.ld32(fp + 8u));
    setReg(ctx, 5, g.ld32(fp + 0xCu));
    setReg(ctx, 4, base);
    setReg(ctx, 3, shift);
    g.st32(fp + 0x28u, base + room);
    uint32_t marker = g.ld32(fp + 0x30u);
    while (marker != 0)
    {
        g.st32(marker + 8u, g.ld32(marker + 8u) - shift);
        marker = g.ld32(marker);
    }
    setReg(ctx, 6, 0);
    return ret(ctx, 0);
}
