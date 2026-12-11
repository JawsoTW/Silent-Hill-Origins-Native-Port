// 0x126438 TrySet_126438(obj, x): when func_317258 (0x317258)(func_1A0860 (0x1A0860)(obj + 0x320), x) is
// nonzero: method 0xB0 of obj's vtable at +0x34 with (x), obj->+0xC94 = 1, func_141000 (0x141000)(obj->+0xF6C, 0);
// otherwise returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126438, TrySet_126438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t h = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    if (call(rdram, ctx, runtime, 0x317258u, {h, x}) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, x});
    g.st32(obj + 0xC94, 1);
    call(rdram, ctx, runtime, 0x141000u, {g.ld32(obj + 0xF6C), 0});
    retVoid(ctx);
}
