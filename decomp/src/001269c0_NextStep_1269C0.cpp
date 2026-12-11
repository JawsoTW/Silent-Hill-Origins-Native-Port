// 0x1269C0 NextStep_1269C0(obj): the step +0xF54 picks the next one (a switch through the jump table at
// 0x68C4C0): steps 0-3 set +0xF58 = step + 1 and return it; step 4 and anything else leave it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1269C0, NextStep_1269C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t step = g.ld32(obj + 0xF54);
    switch (step)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        g.st32(obj + 0xF58, step + 1);
        ret(ctx, step + 1);
        return;
    case 4:
        ret(ctx, 0x68C4C0u); // v0 still holds the table address
        return;
    default:
        ret(ctx, 0x690000u); // the table's upper half, loaded in the branch delay slot
        return;
    }
}
