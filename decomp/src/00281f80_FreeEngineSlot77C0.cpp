// 0x281F80 FreeEngineSlot77C0(x): frees the block in the engine slot 0x730FC8 + (the offset at gp - 0x77C0) when there
// is one (memoryFuncs rwfree) and clears the slot; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x281F80, FreeEngineSlot77C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(reg(ctx, 28) - 0x77C0u) + rw_engine::kGlobals;
    const uint32_t block = g.ld32(slot);
    setReg(ctx, 3, slot);
    setReg(ctx, 2, x);
    if (block != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {block});
        const uint32_t slot2 = g.ld32(reg(ctx, 28) - 0x77C0u) + rw_engine::kGlobals;
        g.st32(slot2, 0);
    }
    return ret(ctx, x);
}
