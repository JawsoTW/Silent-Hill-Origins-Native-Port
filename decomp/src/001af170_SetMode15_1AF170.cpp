// 0x1AF170 SetMode15_1AF170(obj): 0x1AF4F0(obj, 15), then clears obj+0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF170, SetMode15_1AF170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AF4F0u, {obj, 0xFu});
    g.st32(obj + 0x10u, 0);
    retVoid(ctx);
}
