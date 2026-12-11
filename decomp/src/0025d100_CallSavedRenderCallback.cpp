// 0x25D100 CallSavedRenderCallback(obj): counts up the short at 0x730FD0, puts the word at +0xC of obj's plugin data
// (obj + the offset at gp - 0x7A08) at 0x730FCC, and returns the data's saved callback (+0x10)(obj, data, that word).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25D100, CallSavedRenderCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A08u);
    const uint32_t globals = rw_engine::kGlobals;
    const uint32_t count = g.ld16(globals + 8u) + 1u;
    const uint32_t word = g.ld32(data + 0xCu);
    g.st16(globals + 8u, static_cast<uint16_t>(count));
    g.st32(globals + 4u, word);
    const uint32_t fn = g.ld32(data + 0x10u);
    setReg(ctx, 3, globals);
    setReg(ctx, 5, data);
    setReg(ctx, 6, word);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
