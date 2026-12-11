// 0x138EE0 UpdateLinks_138EE0(obj): func_275570 (0x275570)(obj->+0x1AA0, func_101CF8 (0x101CF8)(obj,
// obj->+0x1A8)) and the same for +0x1AA4 with +0x1AAC; func_276460 (0x276460)(obj->+0x1AA0, obj->+0xF0->+0x20);
// func_276498 (0x276498)(obj->+0x1AA4) with the float func_102540 (0x102540)(obj) returns; func_2764E0 (0x2764E0)(
// obj->+0xF0->+0x20, obj->+0x1AA0, obj->+0x1AA4) with the float at +0x1AA8; then func_102120 (0x102120)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x138EE0, UpdateLinks_138EE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t a = call(rdram, ctx, runtime, 0x101CF8u, {obj, g.ld32(obj + 0x1A8)});
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x1AA0), a});
    const uint32_t b = call(rdram, ctx, runtime, 0x101CF8u, {obj, g.ld32(obj + 0x1AAC)});
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x1AA4), b});
    setReg(ctx, 3, g.ld32(obj + 0xF0));
    call(rdram, ctx, runtime, 0x276460u, {g.ld32(obj + 0x1AA0), g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    call(rdram, ctx, runtime, 0x102540u, {obj});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(obj + 0x1AA4)});
    setReg(ctx, 2, g.ld32(obj + 0xF0));
    ctx->f[12] = g.ldf(obj + 0x1AA8);
    const uint32_t model = g.ld32(g.ld32(obj + 0xF0) + 0x20);
    call(rdram, ctx, runtime, 0x2764E0u, {model, g.ld32(obj + 0x1AA0), g.ld32(obj + 0x1AA4)});
    call(rdram, ctx, runtime, 0x102120u, {obj});
    retVoid(ctx);
}
