// 0x1D64B8 DoNothing(): an empty function (jr ra; nop) that a vtable points at. The 59 instructions the function
// table gives it are this one plus the next functions (0x1D64C0 returning 1, 0x1D64C8, 0x1D6510, 0x1D6550 in their
// own files); only these two instructions belong to it. Leaves every register as it is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D64B8, DoNothing, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    retVoid(ctx);
}
