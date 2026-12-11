// 0x2E1D30 Send7081D0 (a, b, c, d, e): returns 0x2D9FD0(0x7081D0, a, c, b, d, e) (t0 = d, t1 = e; t2 = d as the game leaves it)
// for the static object at 0x7081D0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2E1D30, Send7081D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3), e = reg(ctx, 8);
    setReg(ctx, 10, d);
    setReg(ctx, 9, e);
    setReg(ctx, 8, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D9FD0u, {0x7081D0u, a, c, b})), retVoid(ctx));
}
