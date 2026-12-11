// 0x1BE428 Dispatch_1BE428(obj, mode): a switch on mode (jump table at 0x69D730): 0 -> 0x1BBD18(obj),
// 1 -> 0x1BBEC0(obj), 2 -> 0x1BBF88(obj), 3 -> 0x1BC0A8(obj), 4 -> 0x1BC1E0(obj); other modes do nothing (v0 = 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE428, Dispatch_1BE428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 5);
    setReg(ctx, 6, obj);
    if (mode >= 5)
    {
        ret(ctx, 0);
        return;
    }
    static const uint32_t kHandlers[5] = {0x1BBD18u, 0x1BBEC0u, 0x1BBF88u, 0x1BC0A8u, 0x1BC1E0u};
    const uint32_t slot = 0x69D730u + (static_cast<uint32_t>(mode) << 2);
    (void)g.ld32(slot); // the game jumps through the table; its entries are the five cases below in order
    setReg(ctx, 3, slot);
    call(rdram, ctx, runtime, kHandlers[mode], {obj});
    retVoid(ctx);
}
