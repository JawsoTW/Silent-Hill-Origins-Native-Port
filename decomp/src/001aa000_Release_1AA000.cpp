// 0x1AA000 Release_1AA000(obj): 0x1AA078(obj), then 0x1A96A0(obj + 0xD0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA000, Release_1AA000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AA078u, {obj});
    call(rdram, ctx, runtime, 0x1A96A0u, {obj + 0xD0u});
    retVoid(ctx);
}
