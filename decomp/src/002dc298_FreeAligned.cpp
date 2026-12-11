// 0x2DC298 FreeAligned (p): frees an AllocAligned64 block: 0x2DC200 (free hook caller) with the raw pointer stored at p - 4
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2DC298, FreeAligned, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(arg(ctx, 0) - 4)})), retVoid(ctx));
}
