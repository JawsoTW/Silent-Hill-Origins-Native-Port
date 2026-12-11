// 0x206628 Call202630Second(unused, p): 0x202630(p); returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206628, Call202630Second, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x202630u, {arg(ctx, 1)});
    retVoid(ctx);
}
