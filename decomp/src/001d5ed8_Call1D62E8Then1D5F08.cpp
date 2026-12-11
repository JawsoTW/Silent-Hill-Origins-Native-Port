// 0x1D5ED8 Call1D62E8Then1D5F08(obj, ...): 0x1D62E8(obj, ...), then 0x1D5F08(obj, 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5ED8, Call1D62E8Then1D5F08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1D62E8u);
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x1D5F08u);
    retVoid(ctx);
}
