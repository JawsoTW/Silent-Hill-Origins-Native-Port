// 0x326B90 Call326968WithFrame (a, b, c): returns 0x326968(a, b, c, &scratch, 0) with a 0x20-byte stack frame (t0 = 0)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x326B90, Call326968WithFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Frame frame(ctx, 0x20);
    setReg(ctx, 8, 0);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x326968u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), frame.at(0)})), retVoid(ctx));
}
