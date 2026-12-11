// 0x1F94F8 CallFree_1F94F8(p): free(p) (0x315218); returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F94F8, CallFree_1F94F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x315218u);
    retVoid(ctx);
}
