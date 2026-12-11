// 0x288A28 NewChannelRecord(): takes a record from the free list at 0x7068D4 (RwFreeListAlloc, hint 0x301A1); if
// there was one, clears it (+0, +4, +8, +0x10, +0x14), points +0x18 at itself, sets +0xC to 1 and runs 0x288B40 on
// it. Returns the record (or NULL).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x288A28, NewChannelRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t freeListAlloc = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x700000u);
    setReg(ctx, 2, freeListAlloc);
    call(rdram, ctx, runtime, freeListAlloc, {g.ld32(0x7068D4u), 0x301A1u});
    const uint64_t record = reg64(ctx, 2);
    if (record == 0)
        return ret(ctx, 0);
    const uint32_t r = static_cast<uint32_t>(record);
    g.st32(r, 0);
    g.st32(r + 4u, 0);
    g.st32(r + 8u, 0);
    g.st32(r + 0x14u, 0);
    g.st32(r + 0x18u, r);
    g.st32(r + 0x10u, 0);
    g.st32(r + 0xCu, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x288B40u, {r});
    setReg64(ctx, 2, record);
    ctx->pc = reg(ctx, 31);
}
