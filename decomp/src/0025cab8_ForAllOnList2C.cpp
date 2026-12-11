// 0x25CAB8 ForAllOnList2C(object, callBack, data): calls callBack(entry, data) for each entry on the object's
// circular list (head object+0x2C, an entry's link at entry+0x20, next read before each call), stopping when it
// returns NULL. Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25CAB8, ForAllOnList2C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(object) + 0x2Cu;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        setReg(ctx, 4, link - 0x20u);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
