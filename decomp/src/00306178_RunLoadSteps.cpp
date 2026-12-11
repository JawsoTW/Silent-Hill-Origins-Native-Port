// 0x306178 RunLoadSteps (x): runs 0x3052E0(x), 0x305698(x), 0x305908(x, &v), 0x305B38(x, &v) in turn (v = 0 in a 0x30-byte stack frame),
// stopping at the first that returns non-zero (that is returned); then returns 0x305E50(x, v)
#include "decomp_d.h"

PS2X_DECOMP(0x306178, RunLoadSteps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t x = arg(ctx, 0), v = frame.at(0);
    g.st32(v, 0);
    jal(rdram, ctx, runtime, 0x3052E0u);
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x305698u, {x});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t fn : {0x305908u, 0x305B38u})
    {
        jal(rdram, ctx, runtime, fn, {x, v});
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x305E50u, {x, g.ld32(v)});
    retVoid(ctx);
}
