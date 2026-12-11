// 0x2E34F8 SampleCounter (): reads the cycle counter (0x2E3568) and stores it, zero-extended, in the doubleword at gp-0x6FA0; returns it (64-bit)
#include "decomp_d.h"

PS2X_DECOMP(0x2E34F8, SampleCounter, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t ticks = static_cast<uint32_t>(jal(rdram, ctx, runtime, 0x2E3568u));
    g.st64(reg(ctx, 28) - 0x6FA0, ticks);
    setReg64(ctx, 2, ticks);
    retVoid(ctx);
}
