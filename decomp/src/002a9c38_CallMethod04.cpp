// 0x2A9C38 CallMethod04 (obj, ...): calls obj->+0x5C (method table) ->+4 with all the caller's arguments unchanged; returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2A9C38, CallMethod04, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t methods = g.ld32(arg(ctx, 0) + 0x5C);
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(methods + 4))), retVoid(ctx));
}
