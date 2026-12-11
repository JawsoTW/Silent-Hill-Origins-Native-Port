// 0x1C8288 Reset_1C8288(obj): clears +0x20, tells the object at +0x264 to start or stop (virtual method at vtable
// (+0x34) +0x44, this adjusted by the short at +0x40, when +0x268 is set; else +0x4C, adjust +0x48) and sets the
// flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0) to 1. v0 is the state pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C8288, Reset_1C8288, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const bool started = g.ld32(obj + 0x268u) != 0;
    const uint32_t target = g.ld32(obj + 0x264u);
    const uint32_t vtable = g.ld32(target + 0x34u);
    const uint32_t fnAt = started ? 0x44u : 0x4Cu, adjustAt = started ? 0x40u : 0x48u;
    setReg(ctx, 5, target);
    call(rdram, ctx, runtime, g.ld32(vtable + fnAt),
         {target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + adjustAt)))});
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    const uint32_t state = g.ld32(obj + 0x44u);
    g.st32(state + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    setReg(ctx, 4, 1); // the game's loop registers
    setReg(ctx, 5, 8);
    setReg(ctx, 6, 1);
    ret(ctx, state);
}
