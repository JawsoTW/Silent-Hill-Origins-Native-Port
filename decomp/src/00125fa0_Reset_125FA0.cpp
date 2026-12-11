// 0x125FA0 Reset_125FA0(obj, f): obj->+0xE30, +0xE34, +0xE38 = 0, then func_1A00B8 (0x1A00B8)(obj + 0x320,
// obj + 0xD24) with f12 = the float at +0xE30, then method 0x290 of obj's vtable at +0x34 with (0, f), then
// func_2264B8 (0x2264B8)(obj->+0x40)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125FA0, Reset_125FA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float f = ctx->f[12];
    g.st32(obj + 0xE34, 0);
    g.st32(obj + 0xE38, 0);
    g.st32(obj + 0xE30, 0);
    ctx->f[12] = g.ldf(obj + 0xE30);
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD24});
    ctx->f[12] = f;
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x290));
    const uint32_t method = g.ld32(vtable + 0x294);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, 0});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
