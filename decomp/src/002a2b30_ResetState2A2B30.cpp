// 0x2A2B30 ResetState2A2B30 (obj): obj->+0x40 = -1 (64-bit), obj->+0 |= 0x240C, 0x29C620(obj), obj->+0x38 = -1; returns -1
#include "decomp_d.h"

PS2X_DECOMP(0x2A2B30, ResetState2A2B30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st64(obj + 0x40, 0xFFFFFFFFFFFFFFFFull);
    g.st32(obj, g.ld32(obj) | 0x240Cu);
    jal(rdram, ctx, runtime, 0x29C620u, {obj});
    g.st32(obj + 0x38, 0xFFFFFFFFu);
    ret(ctx, 0xFFFFFFFFu);
}
