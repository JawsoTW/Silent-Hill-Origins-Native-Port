// 0x22E120 SwapPacketBuffers22E120(): the PS2 driver's frame turn ("let the GS drain"). Sends what is queued
// (0x22DCE8), closes an open DMA chain (as 0x22FD98), then waits for the GS to finish the other buffer: until the
// DMA list it was given (0x6B3F00) is the one it reached (0x6B3F04) and no handler runs (0x6B3EF8), calling the wait
// hook (gp - 0x7C00, if set) each turn with (still waiting, end - minimum of the packet buffer).
//   - With interrupts off it hands the GS this frame's list: 0x6B3F04 = the list end (0x6B3EE4), 0x6B3F00 = the
//     current buffer (0x6B3EC0[*(0x6B3ECC)]).
//   - It switches to the other buffer (0x6B3ECC ^= 1): the list starts there (0x6B3EE4, limit + 0x78 at 0x6B3EE0),
//     the block area after 0x80 bytes (0x6B3EDC), the end at buffer + size (0x6B3EC8, to 0x6B3ED0 / 0x6B3ED8), and
//     no packet open (0x6B412C, 0x6B4160).
//   - Writes the new buffer back from the data cache (0x321CC0 SyncDCache) and, interrupts off, starts the DMA
//     (0x22D460(-1)).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22E120, SwapPacketBuffers22E120, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    call(rdram, ctx, runtime, 0x22DCE8u, {});

    const uint32_t chainAddr = 0x6B3EB0u, chainAddr2 = 0x6B3EB4u, chainFirst = 0x6B3EB8u, lastTag = 0x6B3EBCu;
    if (g.ld32(chainFirst) != 0) // close the open chain
    {
        if ((g.ld32(0x1000D000u) & 0x100u) != 0) // a running scratchpad-to-RAM DMA: CPCOND0 follows it
            g.st32(0x1000E020u, 0x100);
        // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
        const uint32_t tagAt = g.ld32(gp - 0x71B4u); // the game's gp - 0x71B4 is 0x6B3EBC
        if (g.ld32(chainAddr2) != 0)
        {
            g.st32(tagAt, 0x1121);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
            const uint32_t last = g.ld32(lastTag);
            g.st32(lastTag, last + 8u);
            g.st32(last + 8u, 0x122);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr2));
        }
        else
        {
            g.st32(g.ld32(lastTag), g.ld32(chainFirst));
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
        }
        g.st32(chainAddr, 0);
        g.st32(chainAddr2, 0);
        g.st32(chainFirst, 0);
        g.st32(lastTag, 0);
    }

    const uint32_t buffers = 0x6B3EC0u, current = 0x6B3ECCu, size = 0x6B3EC8u;
    const uint32_t given = 0x6B3F00u, reached = 0x6B3F04u, handlerBusy = 0x6B3EF8u;
    const uint32_t spare = g.ld32(0x6B3ED8u) - g.ld32(0x6B3EDCu);
    setReg64(ctx, 17, buffers); // s1 / s2 (callees save them)
    setReg64(ctx, 18, sext(spare));
    for (;;) // wait for the GS
    {
        const uint32_t waiting = (g.ld32(given) != g.ld32(reached) || g.ld8(handlerBusy) != 0) ? 1u : 0u;
        setReg64(ctx, 16, waiting);
        setReg64(ctx, 4, waiting);
        if (const uint32_t hook = g.ld32(gp - 0x7C00u); hook != 0)
            call(rdram, ctx, runtime, hook, {waiting, spare});
        else if (waiting != 0)
            pollStop(rdram, ctx, runtime); // port 5507: the DMA-end handler gets its turn (the stall at start without it)
        setReg64(ctx, 16, 0x10000);
        if (waiting == 0)
            break;
    }
    ctx->cop0_status &= ~0x10000u; // di (it waits until Status shows interrupts off)
    g.st32(reached, g.ld32(0x6B3EE4u));
    g.st32(given, g.ld32(buffers + 4u * g.ld8(current)));
    ctx->cop0_status |= 0x10000u; // ei

    const uint8_t next = static_cast<uint8_t>(g.ld8(current) ^ 1u);
    g.st8(current, next);
    const uint32_t buffer = g.ld32(buffers + 4u * next), bufferSize = g.ld32(size);
    g.st32(0x6B3EDCu, buffer + 0x80u);
    g.st32(0x6B3EE0u, buffer + 0x78u);
    g.st32(0x6B3ED0u, buffer + bufferSize);
    g.st32(0x6B3EE4u, buffer);
    g.st32(0x6B3ED8u, buffer + bufferSize);
    g.st32(0x6B412Cu, 0);
    g.st32(0x6B4160u, 0);
    const uint32_t start = g.ld32(buffers + 4u * g.ld8(current));
    setReg64(ctx, 6, sext(buffer)); // a2 as the game leaves it
    call(rdram, ctx, runtime, 0x321CC0u, {start, start + bufferSize - 1u}); // SyncDCache
    ctx->cop0_status &= ~0x10000u; // di
    call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
    ctx->cop0_status |= 0x10000u; // ei
    for (int i = 0; i < 3; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
