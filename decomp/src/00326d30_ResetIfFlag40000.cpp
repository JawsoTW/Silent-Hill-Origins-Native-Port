// 0x326D30 ResetIfFlag40000 (): 0 unless bit 0x40000 of 0x321730(4) is set; then 0x3217A0(), 0x3283D8(1, 1), 0x3283D8(0, 1) and
// returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x326D30, ResetIfFlag40000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x321730u, {4u});
    if ((reg(ctx, 2) & 0x40000u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3217A0u);
    jal(rdram, ctx, runtime, 0x3283D8u, {1u, 1u});
    jal(rdram, ctx, runtime, 0x3283D8u, {0u, 1u});
    ret(ctx, 1);
}
