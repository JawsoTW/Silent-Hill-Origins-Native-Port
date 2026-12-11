// 0x1EE978 FreeNodeTree_1EE978(node): t = the tree at node + *0x33E7BC + 4; when set: 0x1EE0F0(t) if t's type
// (+0) has +8 set, then 0x1EE910 on t's +0x14 and +0x10 subtrees.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EE978, FreeNodeTree_1EE978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t at = node + g.ld32(0x33E7BCu);
    setReg(ctx, 2, at);
    const uint32_t t = g.ld32(at + 4u);
    if (t == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(t));
    if (g.ld32(g.ld32(t) + 8u) != 0)
        call(rdram, ctx, runtime, 0x1EE0F0u, {t});
    if (const uint32_t l = g.ld32(t + 0x14u))
        call(rdram, ctx, runtime, 0x1EE910u, {l});
    if (const uint32_t r = g.ld32(t + 0x10u))
        call(rdram, ctx, runtime, 0x1EE910u, {r});
    retVoid(ctx);
}
