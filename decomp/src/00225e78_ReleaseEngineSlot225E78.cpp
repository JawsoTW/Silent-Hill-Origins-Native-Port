// 0x225E78 ReleaseEngineSlot225E78(x): unlinks the entry at +0 of the engine block 0x730FC8 + (the offset at 0x6B3E88) when
// there is one (0x24C418) and clears it; then counts down 0x6B3E8C; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225E78, ReleaseEngineSlot225E78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(0x6B3E88u) + rw_engine::kGlobals + 0u;
    const uint32_t entry = g.ld32(slot);
    setReg(ctx, 3, slot - 0u);
    setReg(ctx, 2, 0x730000u);
    if (entry != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {entry});
        const uint32_t slot2 = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
        g.st32(slot2 + 0u, 0);
    }
    const uint32_t count = g.ld32(0x6B3E8Cu) - 1u;
    g.st32(0x6B3E8Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
