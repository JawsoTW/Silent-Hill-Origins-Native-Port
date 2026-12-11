// 0x1B9878 StepResourceUse_1B9878(obj, up): with a resource name at +0x260, FindResource_1B44D0(it); when found,
// obj+0x268 = its first word and its count +0x54 goes up by one (up != 0) or down by one. Returns the new count
// (or 0 when not found; v0 unchanged without a name).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9878, StepResourceUse_1B9878, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), up = arg(ctx, 1);
    const uint32_t name = g.ld32(obj + 0x260u);
    if (name == 0)
        return retVoid(ctx);
    const uint32_t res = call(rdram, ctx, runtime, 0x1B44D0u, {name});
    if (res == 0)
        return retVoid(ctx); // v0 = 0
    g.st32(obj + 0x268u, g.ld32(res));
    const uint32_t count = g.ld32(res + 0x54u) + (up != 0 ? 1u : 0xFFFFFFFFu);
    g.st32(res + 0x54u, count);
    ret(ctx, count);
}
