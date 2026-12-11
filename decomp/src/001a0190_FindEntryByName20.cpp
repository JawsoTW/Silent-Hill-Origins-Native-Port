// 0x1A0190 FindEntryByName20(table, name): the first of 64 entries of 0x20 bytes whose name at +8 matches
// (0x317358(entry + 8, name, 0x14) == 0); 0 if none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0190, FindEntryByName20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    uint64_t e = reg64(ctx, 4);
    const uint64_t name = reg64(ctx, 5);
    uint32_t s = arg(ctx, 0) + 8u;
    for (uint32_t k = 0; k < 0x40; ++k)
    {
        setReg64(ctx, 5, name);
        setReg(ctx, 6, 0x14);
        call(rdram, ctx, runtime, 0x317358u, {s});
        setReg64(ctx, 5, name);
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 2, e);
            return retVoid(ctx);
        }
        s += 0x20u;
        e = sext(static_cast<uint32_t>(e) + 0x20u);
    }
    ret(ctx, 0);
}
