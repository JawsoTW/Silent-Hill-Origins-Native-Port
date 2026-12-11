// 0x321D48 InterruptsMasked (): 1 when Status.IE (bit 0) is clear (running in an interrupt handler), else 0
#include "decomp_d.h"

PS2X_DECOMP(0x321D48, InterruptsMasked, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, (ctx->cop0_status ^ 1u) & 1u);
}
