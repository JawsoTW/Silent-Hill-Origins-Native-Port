// 0x314F78 ParseDecimal (text): returns strtol-like 0x31E6B0(text, 0, 10)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x314F78, ParseDecimal, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x31E6B0u, {arg(ctx, 0), 0u, 10u})), retVoid(ctx));
}
