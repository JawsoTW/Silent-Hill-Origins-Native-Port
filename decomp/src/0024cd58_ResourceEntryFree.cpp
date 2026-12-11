// 0x24CD58 ResourceEntryFree(entry) (RenderWare resources arena, _rwResourcesFreeResEntry): calls the entry's
// destroy callback (+0x14) with the entry if it has one, clears the owner's pointer to it (*(+0x10) = NULL), then:
// an entry on the arena's list (link next +0, prev +4) is taken off it, its size (+8) taken from the arena's used
// total (arena at RwEngineInstance + the offset in 0x6B4198, +4) and it is handed to 0x24EE08; one that is not is
// freed (memoryFuncs rwfree). Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24CD58, ResourceEntryFree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kArenaOffset = 0x6B4198u;
    const uint64_t entry = reg64(ctx, 4);
    const uint32_t e = static_cast<uint32_t>(entry);
    const uint32_t destroy = g.ld32(e + 0x14u);
    if (destroy != 0)
        call(rdram, ctx, runtime, destroy);
    const uint32_t owner = g.ld32(e + 0x10u);
    if (owner != 0)
        g.st32(owner, 0);
    const uint32_t next = g.ld32(e);
    setReg(ctx, 3, next);
    setReg(ctx, 6, 0x730000u);
    if (next == 0)
    {
        setReg64(ctx, 4, entry);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
        return ret(ctx, 1);
    }
    g.st32(g.ld32(e + 4u), next);
    g.st32(g.ld32(e) + 4u, g.ld32(e + 4u));
    const uint32_t arena = g.ld32(kArenaOffset) + rw_engine::kGlobals;
    const uint32_t size = g.ld32(e + 8u);
    g.st32(arena + 4u, g.ld32(arena + 4u) - size);
    setReg(ctx, 2, g.ld32(arena + 4u));
    setReg(ctx, 3, arena);
    setReg(ctx, 5, size);
    setReg(ctx, 6, rw_engine::kGlobals);
    setReg64(ctx, 4, entry);
    call(rdram, ctx, runtime, 0x24EE08u);
    return ret(ctx, 1);
}
