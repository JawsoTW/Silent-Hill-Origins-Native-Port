// 0x2EB5A0 ClearMaskedStreamSlots (mask): with interrupts off (0x326E90 .. 0x326EE0), clears each of the 48 words at 0x70E5C0
// whose bit is set in mask (bits 0-23 in mask[0], 24-47 in mask[1])
#include "decomp_d.h"

PS2X_DECOMP(0x2EB5A0, ClearMaskedStreamSlots, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mask = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x326E90u, {mask});
    uint32_t i = 0;
    for (; i < 48; ++i)
    {
        const uint32_t bit = i < 24 ? (1u << i) & g.ld32(mask) : (1u << (i - 24)) & g.ld32(mask + 4);
        if (bit != 0)
            g.st32(0x70E5C0u + i * 4, 0);
    }
    // the loop leaves a0 = 48, a1 just past the table and a2 = 1 when it calls the interrupt switch back on
    jal(rdram, ctx, runtime, 0x326EE0u, {i, 0x70E5C0u + i * 4, 1u});
    retVoid(ctx);
}
