// 0x1C3C18 Stop_1C3C18(obj): +0x20 = 0; for each item in the chain at +0x34 ({item, next} links): an item with
// both +0x20 and +0x10 set becomes obj's +0x260, and every item gets its virtual at slot +0x40/+0x44 (vtable at
// +0x258); then, if 0x180F90() says so and the state's +0x244 (state at +0x44) is 0, 0x180F38().
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3C18, Stop_1C3C18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t link = g.ld32(obj + 0x34u);
    g.st32(obj + 0x20u, 0);
    for (; link != 0; link = g.ld32(link + 4u))
    {
        const uint32_t item = g.ld32(link);
        setReg(ctx, 5, item);
        if (item == 0)
            continue;
        bool chosen = false;
        uint32_t v0 = g.ld32(item + 0x20u);
        if (v0 != 0)
        {
            v0 = g.ld32(item + 0x10u);
            chosen = v0 != 0;
        }
        if (chosen)
            g.st32(obj + 0x260u, item);
        const uint32_t vtable = g.ld32(item + 0x258u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x40u));
        const uint32_t method = g.ld32(vtable + 0x44u);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {item + static_cast<uint32_t>(adjust)});
    }
    if (call(rdram, ctx, runtime, 0x180F90u, {}) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t state = g.ld32(obj + 0x44u);
    const uint32_t busy = g.ld32(state + 0x244u);
    setReg(ctx, 2, state);
    setReg(ctx, 3, busy);
    if (busy == 0)
        call(rdram, ctx, runtime, 0x180F38u, {});
    retVoid(ctx);
}
