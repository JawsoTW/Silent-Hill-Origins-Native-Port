// 0x2DF480 CompareWithHook (a, b, ...): returns 0 when a == b, else the hook at 0x7310B0 with the same arguments
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2DF480, CompareWithHook, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (arg(ctx, 0) == arg(ctx, 1))
    {
        ret(ctx, 0);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(0x7310B0u))), retVoid(ctx));
}
