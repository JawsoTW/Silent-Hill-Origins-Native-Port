// 0x1D5FE8 DoNothing_1D5FE8(): an empty function (jr ra; nop) that a vtable points at. Leaves every register as it is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5FE8, DoNothing_1D5FE8, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    retVoid(ctx);
}
