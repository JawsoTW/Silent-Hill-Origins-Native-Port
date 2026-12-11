// 0x327FD0 WithInterruptsOff327ED8 (a, b, c, d): was = 0x326E90 (interrupts off), r = 0x327ED8(a, b, c, d), 0x326EE0 (interrupts on) when they
// were on; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x327FD0, WithInterruptsOff327ED8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t r = jal(rdram, ctx, runtime, 0x327ED8u, {a, b, c, d});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, r);
}
