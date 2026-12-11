// 0x151838 HandleMessage_151838(obj, msg): msg = {id, data}. Without data: the id at 0x6BFA68 sets +0x10 = 1. With
// data: the ids at 0x6F8880 / 0x6F8898 step it (func_1515F8 (0x1515F8)(obj) with data->+4 as f12); the id at 0x6F8918
// (while +0x10 is 0) calls the handler for the state of slot +8 in the table at 0x338500 (12 bytes each; jump table
// 0x692440): 0 func_151940 (0x151940), 1 func_151FE0 (0x151FE0), 2 DoNothing_152278 (0x152278), 3 DoNothing_152210
// (0x152210), 4 nothing; each with (obj, data->+0xC, obj, data). v0 is what the game leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151838, HandleMessage_151838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x10);
    const uint32_t data = g.ld32(msg + 4);
    setReg(ctx, 7, data);
    setReg(ctx, 6, obj);
    if (data == 0)
    {
        if (g.ld32(msg) != g.ld32(0x6BFA68u))
            return ret(ctx, 0x6C0000u);
        g.st32(obj + 0x10, 1);
        return ret(ctx, 1u);
    }
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        setReg(ctx, 2, 0x700000u);
        ctx->f[12] = g.ldf(data + 4);
        setReg(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x1515F8u);
        return retVoid(ctx);
    }
    if (id != g.ld32(0x6F8918u))
        return ret(ctx, 0x700000u);
    const uint32_t busy = g.ld32(obj + 0x10);
    setReg(ctx, 5, g.ld32(data + 0xC));
    if (busy != 0)
        return ret(ctx, busy);
    const uint32_t state = g.ld32(0x338500u + g.ld32(obj + 8) * 12);
    if (state >= 5)
        return ret(ctx, 0x690000u);
    static const uint32_t kHandlers[5] = {0x151940u, 0x151FE0u, 0x152278u, 0x152210u, 0};
    setReg(ctx, 2, 0x692440u);
    setReg(ctx, 3, 0x692440u + state * 4);
    if (const uint32_t handler = kHandlers[state]; handler != 0)
    {
        setReg(ctx, 4, obj);
        call(rdram, ctx, runtime, handler);
        return retVoid(ctx);
    }
    setReg(ctx, 4, g.ld32(0x692440u + state * 4)); // the jr target, still in a0
    retVoid(ctx);
}
