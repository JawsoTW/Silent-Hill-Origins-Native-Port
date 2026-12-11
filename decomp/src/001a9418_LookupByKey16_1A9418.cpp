// 0x1A9418 LookupByKey16_1A9418(table, keyp): 0x1A94E0(table, the u16 at keyp).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9418, LookupByKey16_1A9418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1A94E0u, {arg(ctx, 0), g.ld16(arg(ctx, 1))});
    retVoid(ctx);
}
