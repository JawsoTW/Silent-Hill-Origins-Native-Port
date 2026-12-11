// 0x2DF1F8 CallTypeHandler1C (obj, ...): returns 0 if obj->+0xC->+0x1C is not set, else that handler with the same arguments
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2DF1F8, CallTypeHandler1C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t handler = g.ld32(g.ld32(arg(ctx, 0) + 0xC) + 0x1C);
    if (handler == 0)
    {
        ret(ctx, 0);
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, handler)), retVoid(ctx));
}
