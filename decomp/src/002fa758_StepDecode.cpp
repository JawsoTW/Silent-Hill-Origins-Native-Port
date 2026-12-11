// 0x2FA758 StepDecode (dec, n, go): when go is set: mode 3 (dec->+0x184) runs 0x2F9FB8(dec, the buffer +0x1D4 when +0x160 is 3 else +0x1C8,
// n - 1, a3 = n); other modes 0x2FA278(dec, +0x1E4 / +0x1F4 when +0x160 is 3, else +0x1D8 / +0x1E8, n - 1); then a state
// +0x108 of 1 becomes 2; returns the state when it became 2, else 1
#include "decomp_d.h"

PS2X_DECOMP(0x2FA758, StepDecode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0), n = arg(ctx, 1);
    const uint64_t n64 = reg64(ctx, 5);
    if (reg64(ctx, 6) != 0)
    {
        const bool three = g.ld32(dec + 0x160) == 3;
        if (g.ld32(dec + 0x184) == 3)
        {
            setReg64(ctx, 7, n64);
            jal(rdram, ctx, runtime, 0x2F9FB8u, {dec, g.ld32(dec + (three ? 0x1D4 : 0x1C8)), n - 1});
        }
        else
            jal(rdram, ctx, runtime, 0x2FA278u,
                {dec, g.ld32(dec + (three ? 0x1E4 : 0x1D8)), g.ld32(dec + (three ? 0x1F4 : 0x1E8)), n - 1});
    }
    if (g.ld32(dec + 0x108) == 1)
    {
        g.st32(dec + 0x108, 2);
        ret(ctx, 2);
        return;
    }
    ret(ctx, 1);
}
