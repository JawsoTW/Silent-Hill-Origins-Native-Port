// 0x201F90 GetStatic_6B4158(): a function-local static: the first time (guard word 0x702CD8 still 0) it is built
// with 0x201FE8(0x6B4158), the guard set to 1 and its destructor 0x202790 registered with atexit (0x314EB8).
// Returns 0x6B4158.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201F90, GetStatic_6B4158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (ld32(rdram, 0x702CD8u) == 0)
    {
        call(rdram, ctx, runtime, 0x201FE8u, {0x6B4158u});
        st32(rdram, 0x702CD8u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x202790u});
    }
    ret(ctx, 0x6B4158u);
}
