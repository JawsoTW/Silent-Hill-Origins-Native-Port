// 0x15E488 HandleMessage_15E488(obj, msg): after the base handler func_13C2F0 (0x13C2F0): for the id at the word
// 0x6F8880 (the per-frame update, msg->+4 -> its time at +8) runs func_15DC60 (0x15DC60)(obj, time) when
// obj->+0x7F8 is set, then func_15D980 (0x15D980)(obj, time); the id at 0x6BF0C0 sets obj->+0x7F8 = 1 and the one at
// 0x6BF0C8 clears it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15E488, HandleMessage_15E488, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t update = g.ld32(msg + 4);
        if (g.ld32(obj + 0x7F8) != 0)
        {
            ctx->f[12] = g.ldf(update + 8);
            setReg64(ctx, 4, objWhole);
            call(rdram, ctx, runtime, 0x15DC60u);
        }
        ctx->f[12] = g.ldf(update + 8);
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x15D980u);
        return retVoid(ctx);
    }
    setReg(ctx, 4, id);
    if (id == g.ld32(0x6BF0C0u))
    {
        g.st32(obj + 0x7F8, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(0x6BF0C8u))
        g.st32(obj + 0x7F8, 0);
    ret(ctx, 0x6C0000u);
}
