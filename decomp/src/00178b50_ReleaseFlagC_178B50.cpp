// 0x178B50 ReleaseFlagC_178B50(obj, item): func_224E68 (0x224E68)(item->+0xC), then TakeFlagC_25E488
// (0x25E488)(obj->+0x58, item->+0xC); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178B50, ReleaseFlagC_178B50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x224E68u, {g.ld32(item + 0xC)});
    call(rdram, ctx, runtime, 0x25E488u, {g.ld32(obj + 0x58), g.ld32(item + 0xC)});
    retVoid(ctx);
}
