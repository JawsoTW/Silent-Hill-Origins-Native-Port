// 0x24C068 FreeListModuleOpen() (RenderWare, free list module start-up): marks the module open (gp-0x7AC4 = 1),
// empties the global list of free lists (head 0x6B3F68 pointing at itself both ways), then creates the module's
// own free list (0x24C150: entries of 0x24 bytes, 0x10 per block, alignment 0x10, no existing memory, 0x7041D0,
// flags 0x40000) and keeps it at gp-0x7AC0, taken back off the global list (its link: next +0x1C, prev +0x20).
// Returns 1; if the free list cannot be made, marks the module closed again and returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24C068, FreeListModuleOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kAllFreeLists = 0x6B3F68u;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t moduleOpen = gp - 0x7AC4u, moduleFreeList = gp - 0x7AC0u;
    g.st32(moduleOpen, 1);
    g.st32(kAllFreeLists + 4u, kAllFreeLists);
    g.st32(kAllFreeLists, kAllFreeLists);
    setReg(ctx, 1, 0x6B0000u);
    call(rdram, ctx, runtime, 0x24C150u, {0x24u, 0x10u, 0x10u, 0u, 0x7041D0u, 0x40000u});
    const uint32_t freeList = reg(ctx, 2);
    g.st32(moduleFreeList, freeList);
    if (freeList == 0)
    {
        g.st32(moduleOpen, 0);
        return ret(ctx, 0);
    }
    g.st32(g.ld32(freeList + 0x20u), g.ld32(freeList + 0x1Cu));
    const uint32_t own = g.ld32(moduleFreeList);
    const uint32_t prev = g.ld32(own + 0x20u), next = g.ld32(own + 0x1Cu);
    setReg(ctx, 4, own);
    setReg(ctx, 5, prev);
    setReg(ctx, 3, next);
    g.st32(next + 4u, prev);
    return ret(ctx, 1);
}
