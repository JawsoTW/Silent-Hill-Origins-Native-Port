// 0x1F6980 Run1F6858Then1F63A0(a, ...): 0x1F6858(a, ...), 0x3134B8(), then 0x1F63A0(a) (a tail call).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6980, Run1F6858Then1F63A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1F6858u);
    call(rdram, ctx, runtime, 0x3134B8u);
    setReg64(ctx, 4, a);
    call(rdram, ctx, runtime, 0x1F63A0u);
    retVoid(ctx);
}
