// 0x102598 Forward_102598(obj): returns func_275930 (0x275930)(obj->+0x198)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102598, Forward_102598, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x275930u, {g.ld32(arg(ctx, 0) + 0x198)});
    retVoid(ctx);
}
