// 0x3082F0 InitState14 (obj): r = 0x307E88(obj); when it worked sets up obj->+0x14: +0x18 = 0x5C0EC0, +0x328 = 0x34F9, +0x1C = 0x20,
// +0x14 = 0x114 and clears +0..+0x10; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x3082F0, InitState14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = g.ld32(arg(ctx, 0) + 0x14);
    jal(rdram, ctx, runtime, 0x307E88u);
    const uint64_t r = reg64(ctx, 2);
    if (r == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(state + 0x18, 0x5C0EC0u);
    g.st32(state + 0x328, 0x34F9u);
    g.st32(state + 0x1C, 0x20u);
    g.st32(state + 0x14, 0x114u);
    for (uint32_t off = 0; off <= 0x10; off += 4)
        g.st32(state + off, 0);
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
