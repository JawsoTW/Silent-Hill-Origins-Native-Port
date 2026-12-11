// 0x273290 CallJumpTable2CLocked(obj): with the lock at gp-0x7080 held (0x321360 take, 0x321340 release), sets
// obj->word_38 = 1 and calls the function at +0x2C of obj's jump table (obj+0x50) with obj. Returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273290, CallJumpTable2CLocked, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0x50u) + 0x28u;
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(reg(ctx, 28) - 0x7080u)});
    const uint32_t fn = g.ld32(entry + 4u);
    g.st32(obj + 0x38u, 1);
    setReg(ctx, 3, fn);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, fn, {obj});
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(reg(ctx, 28) - 0x7080u)});
    ret(ctx, 0);
}
