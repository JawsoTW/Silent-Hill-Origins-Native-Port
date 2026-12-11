// 0x2EB630 Send70E700 (a, b, c, d): returns 0x2D9FD0(0x70E700, 0, b, a, c, d) (t0 = c, t1 = d)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2EB630, Send70E700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    setReg(ctx, 8, c);
    setReg(ctx, 9, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D9FD0u, {0x70E700u, 0u, b, a})), retVoid(ctx));
}
