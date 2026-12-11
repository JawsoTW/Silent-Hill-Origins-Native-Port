// 0x2E7DD0 Call2E4898Defaults (a, b, c): returns 0x2E4898(a, b, c, 0, 0) (a3 and t0 zero)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2E7DD0, Call2E4898Defaults, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 8, 0);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E4898u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), 0u})), retVoid(ctx));
}
