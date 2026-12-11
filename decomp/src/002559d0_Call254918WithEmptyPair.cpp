// 0x2559D0 Call254918WithEmptyPair(a): 0x254918(a, &first, &second), first and second two 16-byte stack records
// (only their second words are cleared first). Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2559D0, Call254918WithEmptyPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t first = stackFrame.at(0), second = stackFrame.at(0x10);
    g.st32(first + 4, 0);
    g.st32(second + 4, 0);
    setReg(ctx, 5, first);
    setReg(ctx, 6, second);
    call(rdram, ctx, runtime, 0x254918u);
    ctx->pc = reg(ctx, 31);
}
