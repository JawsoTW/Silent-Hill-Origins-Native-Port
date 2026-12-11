// 0x22FD98 ShutdownGsDriver22FD98(): the PS2 driver's last frame. Sends what is queued (0x22DCE8), then closes an
// open DMA chain (0x6B3EB8 its first tag word, 0x6B3EBC the last tag, 0x6B3EB0 / 0x6B3EB4 addresses): with a
// second part (0x6B3EB4) the last tag becomes 0x1121 (with 0x6B3EB0) and an end tag 0x122 follows it (with
// 0x6B3EB4); else the last tag gets the first word and 0x6B3EB0. The four words are cleared. Then the pending
// queue is flushed (0x22D380), the GS is let drain (0x22E120) unless the frame counters already match
// (0x6B3EC0[*(0x6B3ECC)] vs 0x6B3EE4), it waits for the interrupt handlers to go idle (0x6B3EF8 and 0x6B415C both
// 0), and the handlers are removed (0x22FF38, whose answer it returns).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22FD98, ShutdownGsDriver22FD98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t chainAddr = 0x6B3EB0u, chainAddr2 = 0x6B3EB4u, chainFirst = 0x6B3EB8u, lastTag = 0x6B3EBCu;
    call(rdram, ctx, runtime, 0x22DCE8u, {});
    if (g.ld32(chainFirst) != 0)
    {
        if ((g.ld32(0x1000D000u) & 0x100u) != 0) // a running scratchpad-to-RAM DMA: CPCOND0 follows it
            g.st32(0x1000E020u, 0x100);
        // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
        const uint32_t tag = g.ld32(reg(ctx, 28) - 0x71B4u); // the game's gp - 0x71B4 is 0x6B3EBC
        setReg64(ctx, 4, sext(tag));
        if (g.ld32(chainAddr2) != 0)
        {
            g.st32(tag, 0x1121);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
            const uint32_t last = g.ld32(lastTag);
            g.st32(lastTag, last + 8u);
            g.st32(last + 8u, 0x122);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr2));
            setReg64(ctx, 4, sext(last));
            setReg64(ctx, 5, 0x122);
        }
        else
        {
            g.st32(g.ld32(lastTag), g.ld32(chainFirst));
            const uint32_t last = g.ld32(lastTag);
            g.st32(last + 4u, g.ld32(chainAddr));
            setReg64(ctx, 4, sext(last));
        }
        g.st32(chainAddr, 0);
        g.st32(chainAddr2, 0);
        g.st32(chainFirst, 0);
        g.st32(lastTag, 0);
    }
    call(rdram, ctx, runtime, 0x22D380u, {});
    const uint32_t frames = 0x6B3EC0u;
    const uint32_t shown = g.ld32(0x6B3EE4u);
    setReg64(ctx, 4, frames);
    setReg64(ctx, 5, sext(shown));
    if (g.ld32(frames + 4u * g.ld8(0x6B3ECCu)) != shown)
        call(rdram, ctx, runtime, 0x22E120u, {});
    while (g.ld8(0x6B3EF8u) != 0 || g.ld8(0x6B415Cu) != 0) // the interrupt handlers are still busy
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    call(rdram, ctx, runtime, 0x22FF38u, {});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
