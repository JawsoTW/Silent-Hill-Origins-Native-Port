// 0x13BC18 Finish_13BC18(obj): when func_280B80 (0x280B80)(obj) is 2: func_280DD8 (0x280DD8)(obj, 1),
// func_280E48 (0x280E48)(obj) with 1.0f, and when func_280E98 (0x280E98)(obj) is 0: func_2806F0 (0x2806F0)(obj, 0),
// func_257DA8 (0x257DA8)(obj, 0) and func_107A18 (0x107A18)(0x68F3C0, obj->+0 + 0x10 when +0 is set, else 0x68F3B8);
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BC18, Finish_13BC18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    if (call(rdram, ctx, runtime, 0x280B80u, {o}) == 2)
    {
        call(rdram, ctx, runtime, 0x280DD8u, {o, 1});
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, 0x280E48u, {o});
        if (call(rdram, ctx, runtime, 0x280E98u, {o}) == 0)
        {
            const uint32_t first = g.ld32(o);
            const uint32_t name = first != 0 ? first + 0x10 : 0x68F3B8u;
            call(rdram, ctx, runtime, 0x2806F0u, {o, 0});
            call(rdram, ctx, runtime, 0x257DA8u, {o, 0});
            call(rdram, ctx, runtime, 0x107A18u, {0x68F3C0u, name});
        }
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
