// 0x1025B8 Forward_1025B8(obj): returns func_275740 (0x275740)(obj->+0x198)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1025B8, Forward_1025B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x275740u, {g.ld32(arg(ctx, 0) + 0x198)});
    retVoid(ctx);
}
