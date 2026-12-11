// 0x1A7FB8 Reset_1A7FB8(obj): 0x1A9D40(obj, 1), clears the halfword at obj+0x2E and returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7FB8, Reset_1A7FB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1A9D40u, {obj, 1});
    g.st16(obj + 0x2Eu, 0);
    ret(ctx, obj);
}
