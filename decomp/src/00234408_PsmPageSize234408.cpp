// 0x234408 PsmPageSize234408(psm, flags, &a, &b) (a GS format's two layout numbers): a is 2 for PSM 0 / 0x30,
// 4 for 2 / 0xA / 0x32 / 0x3A, 8 for 1 / 0x13 / 0x14 / 0x1B / 0x24 / 0x2C / 0x31, else 0 (the game's jump table
// at 0x6AADB0, psm below 0x3B); b is 1. With flags bit 1 a PSMT8 (0x13) gives 0x10 / 4, with bit 2 a PSMT4 (0x14)
// gives 0x20 / 4 (flags' low byte only). v0 is left 0x14 (a delay slot's constant). Like the game, t1 = psm,
// t0 = a, t2 = b, and for psm below 0x3B v1 = the table 0x6AADB0 and a0 = the table entry it jumped through.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x234408, PsmPageSize234408, ps2x_decomp::Calls) // port 5513: not checked: PS2Recomp stops the recompiled one at its jump table (pc 0x234444), so the checker compared a half-run
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t psm = reg64(ctx, 4);
    const uint32_t flags = reg(ctx, 5) & 0xFFu;
    uint32_t a = 0, b = 1;
    if (psm < 0x3Bu)
    {
        setReg64(ctx, 3, 0x6AADB0u);
        setReg64(ctx, 4, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x6AADB0u + static_cast<uint32_t>(psm) * 4u)))));
        switch (static_cast<uint32_t>(psm))
        {
        case 0x00: case 0x30: a = 2; break;
        case 0x02: case 0x0A: case 0x32: case 0x3A: a = 4; break;
        case 0x01: case 0x13: case 0x14: case 0x1B: case 0x24: case 0x2C: case 0x31: a = 8; break;
        default: break;
        }
    }
    if ((flags & 2u) != 0 && psm == 0x13u)
    {
        a = 0x10;
        b = 4;
    }
    if ((flags & 4u) != 0 && psm == 0x14u)
    {
        a = 0x20;
        b = 4;
    }
    g.st32(reg(ctx, 6), a);
    g.st32(reg(ctx, 7), b);
    setReg64(ctx, 5, flags);
    setReg64(ctx, 8, a);
    setReg64(ctx, 9, psm);
    setReg64(ctx, 10, b);
    setReg64(ctx, 2, 0x14);
    ctx->pc = reg(ctx, 31);
}
