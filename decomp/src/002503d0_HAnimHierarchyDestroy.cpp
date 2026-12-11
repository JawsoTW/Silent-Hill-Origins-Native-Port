// 0x2503D0 HAnimHierarchyDestroy(hierarchy) (RenderWare RpHAnim): frees what the hierarchy owns, unless flags (+0)
// bit 1 says it shares it all: the matrix array (+0xC, unless flags bit 2) and the node info (+0x10), clearing
// both and +8; destroys its animation (+0x20, 0x276428); gives it back to its free list (word at 0x6B41A4) through
// memoryFuncs freeListFree; and clears the back pointer in its frame (+0x14, at the hierarchy plugin offset in
// gp-0x6ED0, +4) if it has one. Returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2503D0, HAnimHierarchyDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t hierarchy = reg64(ctx, 4);
    const uint32_t h = static_cast<uint32_t>(hierarchy);
    const uint32_t flags = g.ld32(h);
    const uint32_t frame = g.ld32(h + 0x14u);
    if ((flags & 1u) == 0)
    {
        if ((flags & 2u) == 0)
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(h + 0xCu)});
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(h + 0x10u)});
    }
    const uint32_t animation = g.ld32(h + 0x20u);
    g.st32(h + 0xCu, 0);
    g.st32(h + 8u, 0);
    g.st32(h + 0x10u, 0);
    call(rdram, ctx, runtime, 0x276428u, {animation});
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg64(ctx, 5, hierarchy);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(0x6B41A4u)});
    const uint32_t pluginOffset = g.ld32(reg(ctx, 28) - 0x6ED0u);
    setReg(ctx, 2, pluginOffset);
    if (frame != 0)
        g.st32(frame + pluginOffset + 4u, 0);
    return ret(ctx, 0);
}
