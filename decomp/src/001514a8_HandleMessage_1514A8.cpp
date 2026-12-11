// 0x1514A8 HandleMessage_1514A8(obj, msg): by the id msg->+0: the word 0x6F8880 -> func_150F20 (0x150F20)(obj, msg, id,
// msg->+4->+8 as a float); 0x6BF888 -> ReleaseAll_151548 (0x151548)(obj, msg, id); 0x6BF8E8 -> obj->+0x2888 = 1.0f when
// msg->+4 is 0, else 10000.0f
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1514A8, HandleMessage_1514A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t data = g.ld32(msg + 4);
        setReg(ctx, 2, data);
        ctx->f[12] = g.ldf(data + 8);
        call(rdram, ctx, runtime, 0x150F20u); // a0 a1 as they came
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x6C0000u);
    if (id == g.ld32(0x6BF888u))
    {
        call(rdram, ctx, runtime, 0x151548u);
        retVoid(ctx);
        return;
    }
    if (id != g.ld32(0x6BF8E8u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t value = g.ld32(msg + 4);
    setReg(ctx, 2, value);
    ctx->f[0] = asFloat(value == 0 ? 0x3F800000u : 0x461C4000u); // 1.0f or 10000.0f
    g.stf(obj + 0x2888, ctx->f[0]);
    retVoid(ctx);
}
