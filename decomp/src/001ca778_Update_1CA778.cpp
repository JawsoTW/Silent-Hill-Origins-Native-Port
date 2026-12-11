// 0x1CA778 Update_1CA778(obj, arg): runs 0x1AF040(obj, arg) and, when obj has a part at +0x264 and its mode (+0x3C4)
// is 1, 0x1B6E38(part, arg). v0 is that call's result, else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA778, Update_1CA778, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5); // passed on as the whole register
    call(rdram, ctx, runtime, 0x1AF040u, {});
    const uint32_t part = g.ld32(obj + 0x264u);
    if (part == 0 || g.ld32(obj + 0x3C4u) != 1)
    {
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 4, part);
    setReg64(ctx, 5, value);
    call(rdram, ctx, runtime, 0x1B6E38u, {});
    retVoid(ctx);
}
