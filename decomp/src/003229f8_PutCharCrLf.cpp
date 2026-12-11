// 0x3229F8 PutCharCrLf (c): writes c with 0x322910; a newline (10) goes out as 13 then 10
#include "decomp_d.h"

PS2X_DECOMP(0x3229F8, PutCharCrLf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    if (reg64(ctx, 4) == 10)
    {
        jal(rdram, ctx, runtime, 0x322910u, {13u});
        setReg(ctx, 4, 10);
    }
    tailJump(ctx, 0x322910u);
}
