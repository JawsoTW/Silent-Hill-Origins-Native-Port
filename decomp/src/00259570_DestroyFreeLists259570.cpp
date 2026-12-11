// 0x259570 DestroyFreeLists(count, owner, chain, array): gives every item of chain (linked by +0xC) back to
// owner's second free list (+4; RwFreeListFree) and destroys that list (0x24C418); then gives array's count
// entries back to owner's first free list (+0), clearing each, destroys it too and RwFrees array. Clears both
// list pointers. Returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x259570, DestroyFreeLists259570, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint64_t count = reg64(ctx, 4);
    const uint32_t owner = arg(ctx, 1), array = arg(ctx, 3);
    const uint64_t array64 = reg64(ctx, 7); // the game hands its whole register copy to RwFree
    // the first item goes on as the whole a2 register, the rest as loaded words
    for (uint64_t item = reg64(ctx, 6); item != 0;) {
        const uint32_t next = g.ld32(static_cast<uint32_t>(item) + 0xCu);
        setReg(ctx, 4, g.ld32(owner + 4u));
        setReg64(ctx, 5, item);
        setReg64(ctx, 6, item); // the walk's own register (a2), which the callee sees too
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {});
        item = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(next)));
    }
    setReg(ctx, 6, 0); // the walk ends with a2 = 0
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(owner + 4u)});
    g.st32(owner + 4u, 0);
    if (count != 0) {
        uint64_t i = 0;
        uint32_t entry = array;
        do {
            const uint32_t value = g.ld32(entry);
            ++i;
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(owner), value});
            g.st32(entry, 0);
            entry += 4u;
        } while (i < count);
    }
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(owner)});
    g.st32(owner, 0);
    setReg64(ctx, 4, array64);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {});
    return ret(ctx, 0);
}
