// 0x2DD358 InitSoundGroupNode (grp, x): empties the child ring at +0xC and clears +0x14; with a sound (+0) it sets up the voice block at
// +0x24 (0x2DF6E0(v, v, x), 0x2DF588(grp, v)); with a bank (+4) the block at +0x34 (0x2DF538(grp, b) and the hook at
// 0x7310BC(b)), or the +0x24 one when there is no sound; then puts grp on the front of the group list at gp-0x6FE0 (+0x1C next, +0x20 prev); returns grp
#include "decomp_d.h"

PS2X_DECOMP(0x2DD358, InitSoundGroupNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t grp64 = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t grp = static_cast<uint32_t>(grp64), list = 0x6BB070u - 0x6FE0u;
    g.st32(grp + 0x10, grp + 0xC);
    g.st32(grp + 0xC, grp + 0xC);
    g.st32(grp + 0x14, 0);
    if (g.ld32(grp) != 0)
    {
        setReg64(ctx, 6, x);
        jal(rdram, ctx, runtime, 0x2DF6E0u, {grp + 0x24, grp + 0x24});
        setReg64(ctx, 4, grp64);
        setReg(ctx, 5, grp + 0x24);
        jal(rdram, ctx, runtime, 0x2DF588u);
        if (g.ld32(grp + 4) != 0)
        {
            setReg64(ctx, 4, grp64);
            setReg(ctx, 5, grp + 0x34);
            jal(rdram, ctx, runtime, 0x2DF538u);
            jal(rdram, ctx, runtime, g.ld32(0x7310BCu), {grp + 0x34});
        }
    }
    else if (g.ld32(grp + 4) != 0)
    {
        // without a sound the game hands the bank the +0x24 block (its pointer is only moved to +0x34 on the other path)
        setReg64(ctx, 4, grp64);
        setReg(ctx, 5, grp + 0x24);
        jal(rdram, ctx, runtime, 0x2DF538u);
        jal(rdram, ctx, runtime, g.ld32(0x7310BCu), {grp + 0x24});
    }
    g.st32(grp + 0x20, 0);
    g.st32(grp + 0x1C, 0);
    const uint32_t first = g.ld32(list);
    g.st32(grp + 0x20, list);
    g.st32(grp + 0x1C, first);
    g.st32(g.ld32(list) + 4, grp + 0x1C);
    g.st32(list, grp + 0x1C);
    setReg64(ctx, 2, grp64);
    retVoid(ctx);
}
