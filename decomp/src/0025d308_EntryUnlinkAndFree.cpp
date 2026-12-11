// 0x25D308 EntryUnlinkAndFree(entry): takes entry off its two lists (links at +0xC next / +0x10 prev and +0 next /
// +4 prev), then gives it back to the free list in the module's globals (offset at 0x6B3FE8, the list at +4) with
// RwFreeListFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25D308, EntryUnlinkAndFree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t entry = arg(ctx, 0);
    // each link read again just before its use, as the game does (a store can change them)
    g.st32(g.ld32(entry + 0x10u), g.ld32(entry + 0xCu));      // prev->next = next   (list at +0xC)
    g.st32(g.ld32(entry + 0xCu) + 4u, g.ld32(entry + 0x10u)); // next->prev = prev
    const uint32_t prev = g.ld32(entry + 4u);
    g.st32(prev, g.ld32(entry));                              // prev->next = next   (list at +0)
    const uint32_t next = g.ld32(entry);
    g.st32(next + 4u, g.ld32(entry + 4u));                    // next->prev = prev
    const uint32_t moduleGlobals = g.ld32(0x6B3FE8u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 8, rw_engine::kGlobals);
    setReg(ctx, 7, next);
    setReg(ctx, 6, prev);
    setReg(ctx, 3, moduleGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(moduleGlobals + 4u), entry});
    ret(ctx, 1);
}
