// 0x12B9F0 Release_12B9F0(obj): Release_126B48 (0x126B48)(obj + 0x40), then func_19FF28 (0x19FF28)(obj + 0x360,
// obj + 0x29A4, 0) and the same for obj + 0x29AC
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B9F0, Release_12B9F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x126B48u, {obj + 0x40});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x360, obj + 0x29A4, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x360, obj + 0x29AC, 0});
    retVoid(ctx);
}
