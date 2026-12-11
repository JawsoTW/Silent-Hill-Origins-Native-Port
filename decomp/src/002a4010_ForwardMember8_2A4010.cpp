// 0x2A4010 ForwardMember8_2A4010 (obj, ...): returns 0x2A3C90(&obj->+8, the other arguments unchanged)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2A4010, ForwardMember8_2A4010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2A3C90u, {arg(ctx, 0) + 8})), retVoid(ctx));
}
