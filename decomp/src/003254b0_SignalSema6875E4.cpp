// 0x3254B0 SignalSema6875E4(): SignalSema (0x321340, syscall 0x42) on the semaphore *0x6875E4 (a tail jump)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3254B0, SignalSema6875E4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0x680000u); // v0: the address half (the syscall leaves v0 as it is)
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E4u)});
    retVoid(ctx);
}
