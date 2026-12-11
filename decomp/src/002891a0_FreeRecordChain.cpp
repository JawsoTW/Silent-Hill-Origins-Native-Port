// 0x2891A0 FreeRecordChain(record): frees the record's data (+0; through 0x24A4C8 when +4 is -1, else
// RwEngineInstance free), clears +0 / +4, then frees its child chain (+0x14) the same way (the child's own chain
// first, its data, the child itself back to the free list at *0x7068D4, then the child's +0x14 list with 0x288A98)
// and clears +0x14. Returns the last call's result (the game's leftover v0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2891A0, FreeRecordChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t record = arg(ctx, 0);
    uint32_t result = g.ld32(record + 4u);
    const uint32_t data = g.ld32(record);
    if (result == 0xFFFFFFFFu)
        result = call(rdram, ctx, runtime, 0x24A4C8u, {data});
    else if (data != 0)
        result = call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {data});
    g.st32(record, 0);
    g.st32(record + 4u, 0);
    if (g.ld32(record + 0x14u) == 0)
        return ret(ctx, result);
    call(rdram, ctx, runtime, 0x2891A0u, {g.ld32(record + 0x14u)});
    const uint32_t child = g.ld32(record + 0x14u);
    if (child == 0)
        return ret(ctx, 0);
    const uint32_t childData = g.ld32(child), childList = g.ld32(child + 0x14u);
    if (childData != 0)
    {
        if (g.ld32(child + 4u) == 0xFFFFFFFFu)
            call(rdram, ctx, runtime, 0x24A4C8u, {childData});
        else
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {childData});
    }
    g.st32(child, 0);
    call(rdram, ctx, runtime, g.ld32(kEngine + 0x11Cu), {g.ld32(0x7068D4u), child});
    call(rdram, ctx, runtime, 0x288A98u, {childList});
    g.st32(record + 0x14u, 0);
    ctx->pc = reg(ctx, 31);
}
