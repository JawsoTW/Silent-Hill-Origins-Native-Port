// 0x2AD5C8 Call2B7CE8Id (obj, item): returns 0x2B7CE8(obj->+0, item->+0x20 (16-bit))
#include "decomp_d.h"

PS2X_DECOMP(0x2AD5C8, Call2B7CE8Id, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t first = g.ld32(obj), id = g.ld16(item + 0x20);
    jal(rdram, ctx, runtime, 0x2B7CE8u, {first, id});
    retVoid(ctx);
}
