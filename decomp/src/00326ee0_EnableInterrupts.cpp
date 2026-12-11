// 0x326EE0 EnableInterrupts (): ei; returns whether Status.EIE (bit 16) was already set
#include "decomp_d.h"

PS2X_DECOMP(0x326EE0, EnableInterrupts, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t was = ctx->cop0_status & 0x10000u;
    setReg(ctx, 3, 0x10000u);
    ctx->cop0_status |= 0x10000u; // ei
    ret(ctx, was != 0);
}
