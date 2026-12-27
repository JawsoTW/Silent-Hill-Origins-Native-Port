// 0x22F778 ReservePacketSpace(size, flush): 0x22F680 with more effort. size is rounded to 64 bytes (128
// above 0x7F); the room left below the buffer end (0x6B3ED8, rounded the same way) is returned when it is above
// the minimum (0x6B3EDC), as 0x22F680 does (0x6B3ED0 = the end, gp - 0x7198 = the room). Else, unless even a
// fresh buffer could not hold it (size + the used part of the RAM buffer, 0x6B3EDC - 0x6B3EAC + 0x9F rounded to
// 128, + 0x80 above 0x6B3EC8: return 0), it sends what is queued (0x22DCE8), lets the GS drain if the frame counters
// differ (0x22E120), and asks for that many quadwords: 0x22E958 when gp - 0x717C is 0x102, else 0x22EF58(its bit 31,
// ...). Then it tries again. With flush, each try first sends the current scratchpad half to RAM as 0x22F4F8 does
// (the write pointer read through gp - 0x6F44, the game's 0x6B412C).
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>

PS2X_DECOMP(0x22F778, ReservePacketSpace, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kSave[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t kChcr = 0x1000D000u, kMadr = 0x1000D010u, kQwc = 0x1000D020u, kSadr = 0x1000D080u;
    const uint32_t kPcr = 0x1000E020u, kStat = 0x1000E010u;
    const uint32_t half = 0x6B3EA8u, ramBuffer = 0x6B3EACu, pending = 0x6B4164u;
    // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait for the DMA
    auto waitScratchDma = [&]()
    {
        if ((g.ld32(kChcr) & 0x100u) != 0)
            g.st32(kPcr, 0x100);
    };
    uint32_t size = reg(ctx, 4);
    const uint64_t flush = reg64(ctx, 5);
    setReg64(ctx, 18, reg64(ctx, 4)); // s2 / s3 as the game keeps them (callees save them)
    setReg64(ctx, 19, reg64(ctx, 5));
    uint32_t result;
    for (;;)
    {
        if (flush != 0)
        {
            const uint32_t at = g.ld32(gp - 0x6F44u);
            const uint32_t bytes = at != 0 ? at - g.ld32(half) : 0;
            if (bytes != 0)
            {
                waitScratchDma();
                g.st32(kStat, 0x100);
                const uint32_t from = g.ld32(half), to = g.ld32(ramBuffer);
                if (ps2x_pkt_12408::halvesInRam()) // port 12408: the halves are in main RAM: copied, no scratchpad DMA
                    ps2x_pkt_12408::copyHalf(g, from, to, bytes);
                else
                {
                    g.st32(kSadr, from);
                    g.st32(kMadr, to);
                    g.st32(kQwc, bytes >> 4);
                    g.st32(kChcr, 0x100);
                }
                setReg64(ctx, 7, sext(to)); // a3 (the fakes see it)
                const uint32_t p = g.ld32(pending);
                uint32_t ramBufferNow;
                if (p != 0 && !ps2x_pkt_12408::insideHalves(p))
                    ramBufferNow = g.ld32(gp - 0x71C4u); // the game's gp - 0x71C4 is 0x6B3EAC
                else
                {
                    if (p != 0)
                        g.st32(pending, (to + (p - from)) | 0x20000000u);
                    ramBufferNow = g.ld32(ramBuffer);
                }
                g.st32(ramBuffer, ramBufferNow + bytes);
                const uint32_t other = g.ld32(half) ^ 0x2000u;
                g.st32(0x6B412Cu, other);
                g.st32(half, other);
            }
            waitScratchDma();
        }
        const uint32_t align = size > 0x7Fu ? 0x7Fu : 0x3Fu;
        const uint32_t end = g.ld32(0x6B3ED8u), minimum = g.ld32(0x6B3EDCu);
        size = (size + align) & ~align;
        setReg64(ctx, 18, sext(size));
        const uint32_t room = (end & ~align) - size;
        if (minimum < room)
        {
            g.st32(0x6B3ED0u, end);
            g.st32(gp - 0x7198u, room);
            result = room;
            break;
        }
        const uint32_t used = (minimum - g.ld32(ramBuffer) + 0x9Fu) & ~0x7Fu;
        setReg64(ctx, 16, sext(used));
        if (g.ld32(0x6B3EC8u) < size + used + 0x80u)
        {
            result = 0;
            break;
        }
        const uint32_t mode = g.ld32(gp - 0x717Cu);
        setReg64(ctx, 17, sext(mode));
        setReg64(ctx, 4, ~0x7Full);
        setReg64(ctx, 5, 0);
        setReg64(ctx, 6, sext(minimum));
        call(rdram, ctx, runtime, 0x22DCE8u, {});
        const uint32_t shown = g.ld32(0x6B3EE4u);
        setReg64(ctx, 4, 0x6B3EC0u);
        setReg64(ctx, 5, sext(shown));
        if (g.ld32(0x6B3EC0u + 4u * g.ld8(0x6B3ECCu)) != shown)
            call(rdram, ctx, runtime, 0x22E120u, {});
        setReg64(ctx, 5, used >> 4);
        if (mode == 0x102u)
        {
            setReg64(ctx, 4, used >> 4);
            call(rdram, ctx, runtime, 0x22E958u, {});
        }
        else
        {
            setReg64(ctx, 4, sext(mode) & 0xFFFFFFFF80000000ull);
            call(rdram, ctx, runtime, 0x22EF58u, {});
        }
    }
    for (int i = 0; i < 4; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, sext(result));
    ctx->pc = reg(ctx, 31);
}
