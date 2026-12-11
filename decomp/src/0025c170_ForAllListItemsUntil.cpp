// 0x25C170 ForAllListItemsUntil(owner, callback, data): walks the circular list headed at owner +0x40 and calls
// callback(item, data) for each link whose item (+8) is set; stops at the first callback that returns 0. Returns
// owner.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25C170, ForAllListItemsUntil, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint64_t owner = reg64(ctx, 4), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(owner) + 0x40, callback = arg(ctx, 1);
    for (uint32_t link = g.ld32(head); link != head;)
    {
        const uint32_t next = g.ld32(link);
        const uint32_t item = g.ld32(link + 8);
        if (item != 0)
        {
            setReg(ctx, 4, item);
            setReg64(ctx, 5, data);
            call(rdram, ctx, runtime, callback);
            if (reg64(ctx, 2) == 0)
                break;
        }
        link = next;
    }
    setReg64(ctx, 2, owner);
    ctx->pc = reg(ctx, 31);
}
