// 0x1F63A0 ExitWithZero(): tail jump to exit (0x327310) with status 0, whatever the caller passed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F63A0, ExitWithZero, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x327310u, {0u});
    retVoid(ctx);
}
