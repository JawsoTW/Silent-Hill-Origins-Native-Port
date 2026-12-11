// 0x3174E8 Call317510WithReent (a, b): returns 0x317510(a, b, &reent->+0x5C) (reent pointer at 0x686CCC)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x3174E8, Call317510WithReent, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x317510u, {arg(ctx, 0), arg(ctx, 1), g.ld32(0x686CCCu) + 0x5C})), retVoid(ctx));
}
