// 0x101908 HandleMessage_101908(obj, msg): the base class (func_13BA18 (0x13BA18)(obj, msg)); then when msg->+0
// is the word at 0x6F8880, func_101008 (0x101008)(obj, with the float at msg->+4->+8)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101908, HandleMessage_101908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13BA18u);
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 2, g.ld32(msg + 4));
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        call(rdram, ctx, runtime, 0x101008u);
    }
    retVoid(ctx);
}
