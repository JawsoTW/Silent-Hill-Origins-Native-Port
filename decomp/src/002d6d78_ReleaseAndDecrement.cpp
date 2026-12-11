// 0x2D6D78 ReleaseAndDecrement (obj): 0x2AE098(obj->+0x10->+4), then clears obj->+0x10->+4 and takes one off obj->+0->+0xC;
// returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D6D78, ReleaseAndDecrement, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2AE098u, {g.ld32(g.ld32(obj + 0x10) + 4)});
    const uint32_t owner = g.ld32(obj);
    const uint32_t sub = g.ld32(obj + 0x10);
    const uint32_t count = g.ld32(owner + 0xC);
    g.st32(sub + 4, 0);
    g.st32(owner + 0xC, count - 1);
    ret(ctx, obj);
}
