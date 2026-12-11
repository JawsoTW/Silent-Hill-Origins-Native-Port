// 0x102F40 GetPart40IfListed(x, key): when key is in the list at (*0x338280)->+8 (entries {key +0, next +4}, compared
// as
// whole 64-bit registers) and is not 0: returns GetPart40Matrix10 (0x13C3F8)(key, x) (whole registers); else returns
// the entry
// found, or 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102F40, GetPart40IfListed, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t xWhole = reg64(ctx, 4), key = reg64(ctx, 5);
    uint32_t found = 0;
    for (uint32_t e = g.ld32(g.ld32(0x338280u) + 8); e != 0; e = g.ld32(e + 4))
    {
        if (sext(g.ld32(e)) == key)
        {
            found = e;
            break;
        }
    }
    if (found == 0 || key == 0)
    {
        ret(ctx, found);
        return;
    }
    setReg64(ctx, 4, key);
    setReg64(ctx, 5, xWhole);
    setReg64(ctx, 6, xWhole);
    call(rdram, ctx, runtime, 0x13C3F8u);
    retVoid(ctx);
}
