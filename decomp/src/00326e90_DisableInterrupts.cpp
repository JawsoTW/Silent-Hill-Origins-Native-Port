// 0x326E90 DisableInterrupts (): when Status.EIE (bit 16) is set, di until it reads back clear; returns whether it was set
#include "decomp_d.h"

PS2X_DECOMP(0x326E90, DisableInterrupts, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t was = ctx->cop0_status & 0x10000u;
    setReg(ctx, 4, was != 0);
    if (was == 0)
    {
        setReg(ctx, 4, 0);
        ret(ctx, 0);
        return;
    }
    do
    {
        ctx->cop0_status &= ~0x10000u; // di; sync.p
        setReg(ctx, 3, 0x10000u);
    } while ((ctx->cop0_status & 0x10000u) != 0);
    ret(ctx, 1);
}
