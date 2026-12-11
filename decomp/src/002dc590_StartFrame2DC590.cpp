// 0x2DC590 StartFrame2DC590 (...): sets the word at gp-0x743C to 1, calls 0x2E0390, then 0x2DA928(0x2DAA58(), 0), then 0x2DF7B8;
// returns the last one's v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2DC590, StartFrame2DC590, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x743C, 1);
    jal(rdram, ctx, runtime, 0x2E0390u);
    const uint32_t r = jal(rdram, ctx, runtime, 0x2DAA58u);
    jal(rdram, ctx, runtime, 0x2DA928u, {r, 0u});
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2DF7B8u)), retVoid(ctx));
}
