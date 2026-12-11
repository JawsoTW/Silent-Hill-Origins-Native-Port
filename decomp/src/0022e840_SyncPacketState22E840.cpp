// 0x22E840 SyncPacketState22E840(): only while the byte at 0x6B3F08 is set (else returns 0). Clears the byte at
// gp-0x7168, then picks a slot index: by default the byte at gp-0x71A4; but when the words it compares differ
// (0x6B3F00 vs 0x6B3F04 if the byte at 0x6B3EF8 is set; the word at gp-0x7170 vs 0x6B3F04 if the byte at 0x6B415C
// is set; else 0x6B3F00 vs gp-0x716C) and none of the flag bytes 0x6B3EF8 / 0x6B415C is set, it first calls
// 0x22D460(-1) and takes the byte at 0x6B3ECC instead. When the slot's word (0x6B3EC0 + 4 * index) isn't the one at
// 0x6B3EE4 it calls 0x22E120(). The game reads 0x6B3EF8 twice in a row; both reads are kept.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22E840, SyncPacketState22E840, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame
    const uint32_t gp = reg(ctx, 28);
    const uint32_t enabled = g.ld8(0x6B3F08u);
    if (enabled == 0)
        return ret(ctx, 0);
    g.st8(gp - 0x7168u, 0);
    bool same;
    if (g.ld8(0x6B3EF8u) != 0)
        same = g.ld32(0x6B3F00u) == g.ld32(0x6B3F04u);
    else
    {
        const uint32_t counter = g.ld32(gp - 0x7170u);
        setReg(ctx, 3, counter);
        if (g.ld8(0x6B415Cu) != 0)
            same = counter == g.ld32(0x6B3F04u);
        else if (g.ld8(0x6B3EF8u) != 0)
            same = counter == g.ld32(gp - 0x716Cu);
        else
            same = g.ld32(0x6B3F00u) == g.ld32(gp - 0x716Cu);
    }
    uint32_t index;
    if (same || g.ld8(0x6B3EF8u) != 0 || g.ld8(0x6B415Cu) != 0 || g.ld8(0x6B3EF8u) != 0)
        index = g.ld8(gp - 0x71A4u);
    else
    {
        call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
        index = g.ld8(0x6B3ECCu);
    }
    const uint32_t slot = 0x6B3EC0u + (index << 2);
    const uint32_t current = g.ld32(0x6B3EE4u), word = g.ld32(slot);
    setReg(ctx, 4, 0x6B3EC0u);
    setReg(ctx, 5, current);
    setReg(ctx, 3, word);
    setReg(ctx, 2, slot);
    if (word != current)
        call(rdram, ctx, runtime, 0x22E120u, {});
    ctx->pc = reg(ctx, 31);
}
