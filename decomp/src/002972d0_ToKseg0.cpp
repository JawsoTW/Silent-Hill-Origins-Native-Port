// 0x2972D0 ToKseg0(addr): an address 0x7xxxxxxx becomes 0x8xxxxxxx (same low 28 bits); others come back unchanged
// (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2972D0, ToKseg0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t addr = arg(ctx, 0);
    if ((addr >> 28) != 7)
    {
        setReg64(ctx, 2, reg64(ctx, 4));
        return retVoid(ctx);
    }
    ret(ctx, (addr & 0x0FFFFFFFu) | 0x80000000u);
}
