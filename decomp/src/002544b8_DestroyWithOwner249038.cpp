// 0x2544B8 DestroyWithOwner249038(obj): with obj at gp - 0x7A40 for the call, 0x249038(obj's +0x6C, or when that is
// NULL the default at +0x3C of the engine block 0x730FC8 + (the offset at 0x6B4190), obj, 1); clears gp - 0x7A40 and
// returns obj when that worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2544B8, DestroyWithOwner249038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    uint32_t owner = g.ld32(obj + 0x6Cu);
    if (owner == 0)
    {
        const uint32_t block = g.ld32(0x6B4190u) + rw_engine::kGlobals;
        owner = g.ld32(block + 0x3Cu);
        setReg(ctx, 3, block);
        setReg(ctx, 2, rw_engine::kGlobals);
    }
    g.st32(reg(ctx, 28) - 0x7A40u, obj);
    call(rdram, ctx, runtime, 0x249038u, {owner, obj, 1});
    g.st32(reg(ctx, 28) - 0x7A40u, 0);
    return ret(ctx, reg64(ctx, 2) != 0 ? obj : 0u);
}
