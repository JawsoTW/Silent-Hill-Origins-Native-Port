// 0x327D50 WithInterruptsOff327CE0 (x): was = 0x326E90 (interrupts off, returns whether they were on), r = 0x327CE0(x), then 0x326EE0
// (interrupts on) when they were on; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x327D50, WithInterruptsOff327CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t x = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t r = jal(rdram, ctx, runtime, 0x327CE0u, {x});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, r);
}
