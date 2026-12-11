// 0x169F28 CallVarArgsStub16A060Ex_169F28(obj): obj->+0x68 = 1, then obj->+0x60 = 0, then VarArgsStub16A060
// (0x16A060)(0x6943D8, 0, a2 as it came, a3 as it came, t0 as it came, t1 as it came, t2 as it came, t3 as it came);
// returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169F28, CallVarArgsStub16A060Ex_169F28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x68, 1);
    g.st32(obj + 0x60, 0);
    call(rdram, ctx, runtime, 0x16A060u, {0x6943D8u, 0});
    retVoid(ctx);
}
