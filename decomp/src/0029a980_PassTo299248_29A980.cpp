// 0x29A980 PassTo299248_29A980(...): C++ library, an ostream operator<< wrapper (twin): calls 0x299248 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A980, PassTo299248_29A980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x299248u);
    ctx->pc = reg(ctx, 31);
}
