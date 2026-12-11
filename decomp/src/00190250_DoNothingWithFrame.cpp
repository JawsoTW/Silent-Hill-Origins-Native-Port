// 0x190250 DoNothingWithFrame(): makes a 0x100-byte stack frame and drops it again (an empty function).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190250, DoNothingWithFrame, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg(ctx, 29, reg(ctx, 29)); // sp - 0x100 + 0x100, as the two addiu leave it
    retVoid(ctx);
}
