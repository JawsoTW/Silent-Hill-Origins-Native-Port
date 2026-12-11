// 0x24D1F0 SetIdIfValid(obj, x): if 0x2734D0(x) (the 32-bit value at x+0x10) is not -1, obj+0xC = x and returns obj;
// else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24D1F0, SetIdIfValid, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x2734D0u, {x});
    if (reg64(ctx, 2) == ~0ull)
        return ret(ctx, 0);
    g.st32(obj + 0xC, x);
    ret(ctx, obj);
}
