// 0x3223A0 SignalSemaAndEnable (.., .., .., sema): the alarm handler of DelayThread (0x322160): iSignalSema(sema) (0x321350), sync, ei; returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3223A0, SignalSemaAndEnable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Frame frame(ctx, 0x10);
    setReg64(ctx, 4, reg64(ctx, 7)); // a0 = a3, all 64 bits
    jal(rdram, ctx, runtime, 0x321350u);
    ctx->cop0_status |= 0x10000u; // sync; ei
    ret(ctx, 0);
}
