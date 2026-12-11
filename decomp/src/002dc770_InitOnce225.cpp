// 0x2DC770 InitOnce225 (): when the word at gp-0x7438 is 0, calls 0x2259E8, 0x225B20 and 0x225C50 in turn and returns the last
// one's v0; otherwise returns that word
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2DC770, InitOnce225, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t done = g.ld32(reg(ctx, 28) - 0x7438);
    if (done != 0)
    {
        ret(ctx, done);
        return;
    }
    jal(rdram, ctx, runtime, 0x2259E8u);
    jal(rdram, ctx, runtime, 0x225B20u);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x225C50u)), retVoid(ctx));
}
