// 0x1FE118 Chain1FD040_1FE170(...): 0x1FE170(0x1FD040(...)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE118, Chain1FD040_1FE170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FD040u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1FE170u);
    retVoid(ctx);
}
