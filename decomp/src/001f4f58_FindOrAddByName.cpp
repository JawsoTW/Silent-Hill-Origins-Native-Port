// 0x1F4F58 FindOrAddByName(obj, name, add): r = 0x1F4EE0(obj, IdHash(name, -1) (0x197100), 1); when r is 0 and add
// is set, 0x1F5080(obj, name, 0, 0, -1) (tail). Returns r / that result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4F58, FindOrAddByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1), add = arg(ctx, 2);
    const uint32_t id = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    const uint32_t found = call(rdram, ctx, runtime, 0x1F4EE0u, {obj, id, 1u});
    if (found != 0 || add == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1F5080u, {obj, name, 0u, 0u, 0xFFFFFFFFu});
    retVoid(ctx);
}
