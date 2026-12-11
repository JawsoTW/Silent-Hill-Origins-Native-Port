// 0x25C078 DestroySectorIfUsed(obj): when the count at +0x84 is not 0, 0x249038(owner, obj, 1) with owner = obj's
// +0x7C, else the current world's (0x730FCC) +0x6C, else the default at +0x40 of the engine block 0x730FC8 + (the
// offset at 0x6B4190); returns obj when that worked (or nothing was done), else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25C078, DestroySectorIfUsed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    if (g.ld16(obj + 0x84u) == 0)
        return ret(ctx, obj);
    uint32_t owner = g.ld32(obj + 0x7Cu);
    if (owner == 0)
    {
        const uint32_t world = g.ld32(rw_engine::kGlobals + 4u);
        setReg(ctx, 3, world);
        setReg(ctx, 2, 0x730000u);
        owner = g.ld32(world + 0x6Cu);
        if (owner == 0)
        {
            const uint32_t block = g.ld32(0x6B4190u) + rw_engine::kGlobals;
            setReg(ctx, 2, block);
            owner = g.ld32(block + 0x40u);
        }
    }
    call(rdram, ctx, runtime, 0x249038u, {owner, obj, 1});
    return ret(ctx, reg64(ctx, 2) != 0 ? obj : 0u);
}
