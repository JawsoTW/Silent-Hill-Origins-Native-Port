// 0x25C408 RemoveListEntryForKey(key): looks through a module's list (module at RwEngineInstance + the offset in
// 0x6B3FE0: free list at +0, list head at +4; an entry's link at entry+8, its key at entry+0) for the first entry
// whose key equals key (all 64 bits, key word sign-extended), takes it off the list and gives it back to the free
// list through memoryFuncs freeListFree, returning what that returns. With no match, v0 is left as the game leaves
// it: the last key read (or the head's address when the list is empty).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25C408, RemoveListEntryForKey, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B3FE0u;
    const uint64_t key = reg64(ctx, 4);
    const uint32_t head = g.ld32(kModuleOffset) + rw_engine::kGlobals + 4u;
    setReg(ctx, 2, rw_engine::kGlobals + 4u);
    setReg(ctx, 3, head);
    for (uint32_t link = g.ld32(head); link != head; link = g.ld32(link))
    {
        const uint32_t entry = link - 8u;
        setReg(ctx, 2, g.ld32(entry));
        if (reg64(ctx, 2) != key)
            continue;
        g.st32(g.ld32(entry + 0xCu), g.ld32(entry + 8u));
        g.st32(g.ld32(entry + 8u) + 4u, g.ld32(entry + 0xCu));
        const uint32_t freeList = g.ld32(g.ld32(kModuleOffset) + rw_engine::kGlobals);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList, entry, entry, rw_engine::kGlobals});
        ctx->pc = reg(ctx, 31);
        return;
    }
    ctx->pc = reg(ctx, 31);
}
