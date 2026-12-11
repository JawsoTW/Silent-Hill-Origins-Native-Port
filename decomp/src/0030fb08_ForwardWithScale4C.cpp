// 0x30FB08 ForwardWithScale4C (obj): returns 0x30E3E0(obj->+0x40, x f12 = obj->+0x4C)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x30FB08, ForwardWithScale4C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[12] = g.ldf(obj + 0x4C);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x30E3E0u, {g.ld32(obj + 0x40)})), retVoid(ctx));
}
