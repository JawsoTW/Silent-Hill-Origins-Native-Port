// 0x126100 CallCurEntry98Plus4Then19FF28_126100(obj): res1 = CurEntry98Plus4 (0x1A0860)(obj + 0x320), then res2 =
// strncasecmp (0x317358)(res1, 0x68BE58, 7), then obj->+0xC7C = res2 == 0 ? 1 : 0, then 0x19FF28(obj + 0x320, obj +
// 0xDC4, 0), then 0x19FF28(obj + 0x320, obj + 0xDCC, 0); returns what the last call returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126100, CallCurEntry98Plus4Then19FF28_126100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t res1 = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    const uint32_t res2 = call(rdram, ctx, runtime, 0x317358u, {res1, 0x68BE58u, 7});
    g.st32(obj + 0xC7C, res2 == 0 ? 1u : 0u);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDC4, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xDCC, 0});
    retVoid(ctx);
}
