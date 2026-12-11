// 0x2EDB80 ReleaseFlagBits (bits): with interrupts off (0x326E90 / 0x326EE0), clears in the byte at gp-0x7348 those of `bits` that are set;
// returns the ones that were not set
#include "decomp_d.h"

PS2X_DECOMP(0x2EDB80, ReleaseFlagBits, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t bits = reg64(ctx, 4);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint32_t at = reg(ctx, 28) - 0x7348;
    const uint64_t held = g.ld8(at);
    const uint64_t keep = ~(bits & held);
    g.st8(at, static_cast<uint8_t>(held & keep));
    bits &= keep;
    jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, bits);
    retVoid(ctx);
}
