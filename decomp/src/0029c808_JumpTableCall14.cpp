// 0x29C808 JumpTableCall14(obj, ...): calls the function at +0x14 of obj's jump table (the pointer at obj+0x50)
// with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C808, JumpTableCall14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t table = g.ld32(arg(ctx, 0) + 0x50u);
    const uint32_t fn = g.ld32(table + 0x14u);
    setReg(ctx, 3, table);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
