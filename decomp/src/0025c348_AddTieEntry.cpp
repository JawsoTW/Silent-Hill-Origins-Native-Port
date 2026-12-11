// 0x25C348 AddTieEntry(a, b): allocates a 16-byte entry {a, b, link} from the free list in the engine-globals word
// at the offset in 0x6B3FE0 (RwFreeList alloc hook, hint 0x40507) and inserts its link (+8) at the front of the list
// headed right after that word. Returns 0 when the allocation failed; else v0 is left as the head's address.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25C348, AddTieEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 2, fn);
    const uint32_t entry = call(rdram, ctx, runtime, fn, {g.ld32(g.ld32(0x6B3FE0u) + rw_engine::kGlobals), 0x40507});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t heads = rw_engine::kGlobals + 4;
    setReg(ctx, 5, heads);
    if (ok == 0)
        return ret(ctx, 0);
    g.st32(entry, a);
    g.st32(entry + 4, b);
    const uint32_t link = entry + 8;
    const uint32_t first = g.ld32(g.ld32(0x6B3FE0u) + heads);
    g.st32(entry + 8, first);
    g.st32(entry + 0xC, g.ld32(0x6B3FE0u) + heads);
    const uint32_t now = g.ld32(g.ld32(0x6B3FE0u) + heads);
    g.st32(now + 4, link);
    const uint32_t head = g.ld32(0x6B3FE0u) + heads;
    g.st32(head, link);
    setReg(ctx, 6, link);
    setReg(ctx, 4, now);
    setReg(ctx, 3, g.ld32(0x6B3FE0u) + heads);
    ret(ctx, head);
}
