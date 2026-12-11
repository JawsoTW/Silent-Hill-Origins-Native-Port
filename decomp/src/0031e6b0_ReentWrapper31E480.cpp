// 0x31E6B0 ReentWrapper31E480 (a, b, c): newlib's plain wrapper of a reentrant call: returns 0x31E480(_impure_ptr (the word at 0x686CCC), a, b, c)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x31E6B0, ReentWrapper31E480, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t reent = g.ld32(0x686CCCu);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x31E480u, {reent, a, b, c})), retVoid(ctx));
}
