// 0x1CA5E0 Update_1CA5E0(obj, arg): runs 0x1AF2B8(obj, arg) and, when obj has a part at +0x264, 0x1B6D90(part, arg).
// (Its funcs2 start 0x1CA5D8 is the previous function's last two words.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA5E0, Update_1CA5E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5); // passed on as the whole register
    call(rdram, ctx, runtime, 0x1AF2B8u, {});
    const uint32_t part = g.ld32(obj + 0x264u);
    if (part != 0)
    {
        setReg(ctx, 4, part);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1B6D90u, {});
    }
    retVoid(ctx);
}
