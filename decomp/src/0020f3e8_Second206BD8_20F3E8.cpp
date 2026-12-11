// 0x20F3E8 Second206BD8_20F3E8(?, x): 0x206BD8(x) (all 64 bits of a1 moved to a0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F3E8, Second206BD8_20F3E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x206BD8u);
    retVoid(ctx);
}
