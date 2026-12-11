// 0x2020E8 Call202118Align16(...): 0x202118(...) rounded up to a multiple of 16.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2020E8, Call202118Align16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x202118u);
    ret(ctx, (reg(ctx, 2) + 15u) & ~15u);
}
