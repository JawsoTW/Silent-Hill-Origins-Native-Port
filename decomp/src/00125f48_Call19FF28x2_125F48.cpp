// 0x125F48 Call19FF28x2_125F48(obj): 0x19FF28(obj + 0x320, obj + 0xDC4, 1), then 0x19FF28(obj + 0x320, obj + 0xDCC,
// 0), then obj->+0xC94 = 0, then obj->+0xBC8 = 0; returns what the last call returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125F48, Call19FF28x2_125F48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDC4, 1});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDCC, 0});
    g.st32(obj + 0xC94, 0);
    g.st32(obj + 0xBC8, 0);
    retVoid(ctx);
}
