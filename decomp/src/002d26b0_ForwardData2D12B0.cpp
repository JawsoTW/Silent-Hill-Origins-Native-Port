// 0x2D26B0 ForwardData2D12B0 (obj, b, unused, d): returns 0x2D12B0(obj->+0x40, b, d, d)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2D26B0, ForwardData2D12B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D12B0u, {g.ld32(arg(ctx, 0) + 0x40), arg(ctx, 1), arg(ctx, 3)})), retVoid(ctx));
}
