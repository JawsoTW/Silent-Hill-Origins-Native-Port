// 0x324158 Call323FE0Mode1 (a, b, c, d, e, f): returns 0x323FE0(a, 1, b, c, d, e, f, e) (t0 = d, t1 = e, t2 = f, t3 = e)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x324158, Call323FE0Mode1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3), e = reg(ctx, 8), x = reg(ctx, 9);
    setReg(ctx, 11, e);
    setReg(ctx, 10, x);
    setReg(ctx, 9, e);
    setReg(ctx, 8, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x323FE0u, {a, 1u, b, c})), retVoid(ctx));
}
