// 0x25D7C8 ForAllInList2C25D308(obj): 0x25D308(entry) for each entry of the list at obj+0x2C (links at entry + 0xC;
// the next link is read before the call). v0 is whatever the last call left.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D7C8, ForAllInList2C25D308, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t head = arg(ctx, 0) + 0x2Cu;
    uint32_t link = g.ld32(head);
    if (link == head)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    do
    {
        const uint32_t entry = link - 0xCu;
        link = g.ld32(link);
        call(rdram, ctx, runtime, 0x25D308u, {entry});
    } while (link != head);
    setReg(ctx, 4, link - 0xCu);
    ctx->pc = reg(ctx, 31);
}
