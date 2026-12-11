// 0x17F570 CallGetFloat10_17F570(): GetFloat10_10E900 (0x10E900)(*0x3382F0); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F570, CallGetFloat10_17F570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x10E900u, {g.ld32(0x3382F0u)});
    retVoid(ctx);
}
