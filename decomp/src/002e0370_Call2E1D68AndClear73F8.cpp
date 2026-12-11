// 0x2E0370 Call2E1D68AndClear73F8 (...): calls 0x2E1D68 with the same arguments, then clears the word at gp-0x73F8; returns its v0
#include "decomp_d.h"

PS2X_DECOMP(0x2E0370, Call2E1D68AndClear73F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = jal(rdram, ctx, runtime, 0x2E1D68u);
    g.st32(reg(ctx, 28) - 0x73F8, 0);
    ret(ctx, r);
}
