// 0x219AC0 Call2187F8Swapped(a, b): 0x2187F8(b, a); returns a.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x219AC0, Call2187F8Swapped, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x2187F8u, {b, a});
    ret(ctx, a);
}
