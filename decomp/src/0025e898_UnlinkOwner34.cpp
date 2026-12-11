// 0x25E898 UnlinkOwner34(result, owner): clears owner's plugin word (offset at gp-0x79FC), 0x25D7C8(owner), then
// takes owner off its list (links at +0x34 next / +0x38 prev). Returns result (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E898, UnlinkOwner34, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t result = reg64(ctx, 4);
    const uint32_t owner = arg(ctx, 1);
    g.st32(owner + g.ld32(reg(ctx, 28) - 0x79FCu), 0);
    call(rdram, ctx, runtime, 0x25D7C8u, {owner});
    g.st32(g.ld32(owner + 0x38u), g.ld32(owner + 0x34u)); // prev->next = next
    const uint32_t prev = g.ld32(owner + 0x38u), next = g.ld32(owner + 0x34u); // read again, as the game does
    g.st32(next + 4u, prev);                                                    // next->prev = prev
    setReg(ctx, 3, next);
    setReg(ctx, 4, prev);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
