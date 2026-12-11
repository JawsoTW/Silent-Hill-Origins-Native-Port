// 0x1D21B0 Call1D1668With2(): 0x1D1668(2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D21B0, Call1D1668With2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D1668u, {2});
    retVoid(ctx);
}
