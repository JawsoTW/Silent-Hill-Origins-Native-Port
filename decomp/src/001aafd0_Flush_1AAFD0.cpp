// 0x1AAFD0 Flush_1AAFD0(obj): clears +0x174 and +0x11E8; a pending +0x160 goes to 0x1AA690(0x1AA4A0(0), it). With
// +0x1200 set: unless that ran, 0x1A92D0(obj+0xD0) is also passed on the same way when set; then 0x1AA160(0x1A9F10(),
// obj+0xD0). Ends with +0x1204, +0x24, +0x1200 and +0x160 cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AAFD0, Flush_1AAFD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 3, obj + 0x170u);
    g.st32(obj + 0x174u, 0);
    g.st32(obj + 0x11E8u, 0);
    setReg(ctx, 4, 0);
    bool sent = false;
    if (g.ld32(obj + 0x160u) != 0)
    {
        const uint32_t q = call(rdram, ctx, runtime, 0x1AA4A0u, {0});
        call(rdram, ctx, runtime, 0x1AA690u, {q, g.ld32(obj + 0x160u)});
        setReg(ctx, 4, 1);
        sent = true;
    }
    setReg(ctx, 2, g.ld32(obj + 0x1200u));
    if (g.ld32(obj + 0x1200u) != 0)
    {
        const uint32_t list = obj + 0xD0u;
        if (!sent)
        {
            const uint32_t item = call(rdram, ctx, runtime, 0x1A92D0u, {list});
            if (item != 0)
            {
                const uint32_t q = call(rdram, ctx, runtime, 0x1AA4A0u, {});
                call(rdram, ctx, runtime, 0x1AA690u, {q, item});
            }
        }
        const uint32_t q = call(rdram, ctx, runtime, 0x1A9F10u, {});
        call(rdram, ctx, runtime, 0x1AA160u, {q, list});
    }
    g.st32(obj + 0x1204u, 0);
    g.st32(obj + 0x24u, 0);
    g.st32(obj + 0x1200u, 0);
    g.st32(obj + 0x160u, 0);
    retVoid(ctx);
}
