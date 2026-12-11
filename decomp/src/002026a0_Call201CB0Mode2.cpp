// 0x2026A0 Call201CB0Mode2(a, b): 0x201CB0(a, b, 2, 0x40000, 0); returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2026A0, Call201CB0Mode2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x201CB0u, {arg(ctx, 0), arg(ctx, 1), 2u, 0x40000u, 0u});
    retVoid(ctx);
}
