// 0x2813B0 ReleasePluginEntry77E8(obj): when obj has a plugin entry (the word at obj + the offset at gp - 0x77E8),
// 0x27F558(entry), gives it back to the free list at 0x67E698 (memoryFuncs rwfreelistfree) and clears the word;
// returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2813B0, ReleasePluginEntry77E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    setReg(ctx, 2, obj);
    if (entry == 0)
        return ret(ctx, obj);
    call(rdram, ctx, runtime, 0x27F558u, {entry});
    const uint32_t fn = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x680000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(0x67E698u), entry});
    const uint32_t slot = obj + g.ld32(reg(ctx, 28) - 0x77E8u);
    g.st32(slot, 0);
    setReg(ctx, 3, slot);
    return ret(ctx, obj);
}
