// 0x1F4EE0 FindById10(node, id, deep): node if its +0x10 equals id (whole register); else, when deep is set, the
// first child (list at +4, {child, next}) that matches (checked with deep = 0); else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4EE0, FindById10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t id = reg64(ctx, 5);
    const uint64_t self = sext(g.ld32(arg(ctx, 0) + 0x10u)) == id ? reg64(ctx, 4) : 0u;
    setReg64(ctx, 2, self);
    if (reg64(ctx, 6) == 0 || self != 0)
        return retVoid(ctx);
    for (uint32_t n = g.ld32(arg(ctx, 0) + 4u); n != 0;)
    {
        setReg64(ctx, 5, id);
        call(rdram, ctx, runtime, 0x1F4EE0u, {g.ld32(n), static_cast<uint32_t>(id), 0u});
        setReg64(ctx, 5, id);
        const uint32_t next = g.ld32(n + 4u);
        if (reg64(ctx, 2) != 0)
            break;
        n = next;
    }
    retVoid(ctx);
}
