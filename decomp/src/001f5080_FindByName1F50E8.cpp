// 0x1F5080 FindByName1F50E8(obj, name, a, b, c): 0x1F50E8(obj, IdHash(name, -1) (0x197100), a, b, c).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F5080, FindByName1F50E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3), c = arg(ctx, 4);
    const uint32_t id = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    call(rdram, ctx, runtime, 0x1F50E8u, {obj, id, a, b, c});
    retVoid(ctx);
}
