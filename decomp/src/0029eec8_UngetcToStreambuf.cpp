// 0x29EEC8 UngetcToStreambuf(c, sb): puts c back into the stream buffer (0x29D130 sputbackc(sb, c & 0xFF)) and
// returns what that returns; with c == EOF (-1, whole register) returns EOF and does nothing.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29EEC8, UngetcToStreambuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t c = reg64(ctx, 4);
    if (c == ~0ull)
        return ret(ctx, 0xFFFFFFFFu);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, c & 0xFF);
    call(rdram, ctx, runtime, 0x29D130u);
    ctx->pc = reg(ctx, 31);
}
