// 0x1A4C78 Pick_1A4C78(table, rec): e = 0x1A4D40(table, rec+0x1294); with e and its count (e+0): mode 1
// (rec+0x1290) picks a random one of the words after the count (0x316030() % count), otherwise
// 0x1A4E80(e, (rec+0x1350)+0x4C) when rec+0x1350 is set, or e+4. The pick is returned only when its +0x58 is 0 or
// less, otherwise 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4C78, Pick_1A4C78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rec = arg(ctx, 1);
    const uint32_t owner = g.ld32(rec + 0x1350u);
    const uint32_t e = call(rdram, ctx, runtime, 0x1A4D40u, {arg(ctx, 0), g.ld32(rec + 0x1294u)});
    uint32_t pick = 0;
    if (e != 0 && g.ld32(e) != 0)
    {
        if (g.ld32(rec + 0x1290u) == 1)
        {
            const uint32_t r = call(rdram, ctx, runtime, 0x316030u, {});
            const uint32_t at = e + ((r % g.ld32(e)) << 2);
            setReg(ctx, 4, at);
            pick = g.ld32(at + 4u);
        }
        else if (owner == 0)
            pick = g.ld32(e + 4u);
        else
            pick = call(rdram, ctx, runtime, 0x1A4E80u, {e, g.ld32(owner + 0x4Cu)});
    }
    if (pick != 0 && static_cast<int32_t>(g.ld32(pick + 0x58u)) >= 1)
        pick = 0;
    ret(ctx, pick);
}
