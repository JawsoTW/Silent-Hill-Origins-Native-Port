// 0x281478 WritePluginWord77E4(stream, length, object) (RenderWare plugin stream write): writes the object's plugin
// word (at the offset in gp-0x77E4) to the stream as 4 bytes through 0x249E08 (from a copy on the stack) and returns
// what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281478, WritePluginWord77E4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t word = stackFrame.at(0);
    const uint32_t value = g.ld32(arg(ctx, 2) + g.ld32(reg(ctx, 28) - 0x77E4u));
    setReg(ctx, 3, value);
    g.st32(word, value);
    setReg(ctx, 5, word);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    ctx->pc = reg(ctx, 31);
}
