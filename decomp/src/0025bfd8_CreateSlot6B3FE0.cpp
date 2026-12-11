// 0x25BFD8 CreateSlot6B3FE0(x, offset): stores offset at 0x6B3FE0. If 0x25EEF0() succeeds, creates a free list
// with 0x24C338(0x10, 8, 4, 1, 0x704338, 0x4000B) into the engine-globals word at that offset and, if that worked,
// counts it at 0x6B3FE4 and makes the list head right after it empty (pointing at itself); returns x. Else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25BFD8, CreateSlot6B3FE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t x = reg64(ctx, 4);
    g.st32(0x6B3FE0u, arg(ctx, 1));
    call(rdram, ctx, runtime, 0x25EEF0u);
    setReg(ctx, 8, 0x700000);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u, {0x10, 8, 4, 1, 0x704338u, 0x4000Bu});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t offset = g.ld32(0x6B3FE0u);
    g.st32(offset + rw_engine::kGlobals, list);
    setReg(ctx, 5, offset);
    setReg(ctx, 6, rw_engine::kGlobals);
    setReg(ctx, 3, offset + rw_engine::kGlobals);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(0x6B3FE4u) + 1;
    const uint32_t head = offset + rw_engine::kGlobals + 4;
    g.st32(head + 4, head);
    g.st32(0x6B3FE4u, count);
    g.st32(head, head);
    setReg(ctx, 4, count);
    setReg(ctx, 3, head);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
