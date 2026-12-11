// 0x25E4F8 DestroyOwnerLists(result, owner): if owner->word_14 is set, 0x24CD58(it); destroys owner's list entries
// (0x25D400 DestroyAllInList64(owner)) and clears owner's plugin word (offset at gp-0x7A04). Returns result (the
// whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E4F8, DestroyOwnerLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t result = reg64(ctx, 4);
    const uint32_t owner = arg(ctx, 1);
    const uint32_t pluginWord = owner + g.ld32(reg(ctx, 28) - 0x7A04u);
    const uint32_t word14 = g.ld32(owner + 0x14u);
    setReg(ctx, 3, word14);
    if (word14 != 0)
        call(rdram, ctx, runtime, 0x24CD58u, {word14});
    call(rdram, ctx, runtime, 0x25D400u, {owner});
    g.st32(pluginWord, 0);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
