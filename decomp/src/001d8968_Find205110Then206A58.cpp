// 0x1D8968 Find205110Then206A58(key): p = 0x205110(key, 0, 1); 0 if p is 0 (whole register), else 0x206A58(p).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8968, Find205110Then206A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x205110u);
    const uint64_t p = reg64(ctx, 2);
    if (p == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, p);
    call(rdram, ctx, runtime, 0x206A58u);
    retVoid(ctx);
}
