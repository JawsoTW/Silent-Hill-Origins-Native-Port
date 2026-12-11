// 0x2AD9A0 FindPairValue (_, key): looks key up in the (key, value) list whose head is at gp-0x7620; returns the value, or 0 for no
// list. Game bug kept: the loop never moves to the next entry, so a first entry with another key spins forever
#include "decomp_d.h"

PS2X_DECOMP(0x2AD9A0, FindPairValue, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    const uint32_t entry = g.ld32(reg(ctx, 28) - 0x7620);
    uint32_t value = 0;
    while (entry != 0)
    {
        if (g.ld32(entry) == key)
        {
            value = g.ld32(entry + 4);
            break;
        }
    }
    setReg(ctx, 4, value); // a0 holds it too
    ret(ctx, value);
}
