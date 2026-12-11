// 0x324530 Call323EC8AndClear7554 (...): calls 0x323EC8, then clears the word at 0x687554; v0 is left as 0x680000 (the high half of that address)
#include "decomp_d.h"

PS2X_DECOMP(0x324530, Call323EC8AndClear7554, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x323EC8u);
    g.st32(0x687554u, 0);
    ret(ctx, 0x680000u);
}
