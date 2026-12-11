// 0x13FDE0 SetModel_13FDE0(obj, model): +0x48 = model; without a model func_140288 (0x140288)(obj); otherwise the
// light l = func_257830 (0x257830)(model) takes over from the old one at +0x44: its owner o = func_25E8F8 (0x25E8F8)
// (old) lets go of it (func_25E898 (0x25E898)(o, old)), the frame moves from old to l (func_22B5A8 (0x22B5A8)), l
// gets
// old's range (func_2570E8 (0x2570E8) with old->+0x14), colour (func_257128 (0x257128)(l, old + 0x18)), angle
// (func_257550
// (0x257550) with func_257188 (0x257188)(old)) and byte 2, o takes l (func_25E7F8 (0x25E7F8)), func_141108
// (0x141108)(old),
// func_1DABC8 (0x1DABC8)(obj + 0x44), old is released (func_1DAB38 (0x1DAB38)) and +0x44 = l; then func_1410C0
// (0x1410C0)
// (l)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13FDE0, SetModel_13FDE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), model = arg(ctx, 1);
    g.st32(obj + 0x48, model);
    if (model == 0)
    {
        call(rdram, ctx, runtime, 0x140288u, {obj});
        retVoid(ctx);
        return;
    }
    const uint32_t light = call(rdram, ctx, runtime, 0x257830u, {model});
    if (light == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t owner = call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x44)});
    const uint32_t frame = g.ld32(g.ld32(obj + 0x44) + 4);
    setReg(ctx, 5, g.ld32(obj + 0x44));
    if (owner != 0)
        call(rdram, ctx, runtime, 0x25E898u, {owner, g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x44), 0});
    call(rdram, ctx, runtime, 0x22B5A8u, {light, frame});
    ctx->f[12] = g.ldf(g.ld32(obj + 0x44) + 0x14);
    call(rdram, ctx, runtime, 0x2570E8u, {light});
    call(rdram, ctx, runtime, 0x257128u, {light, g.ld32(obj + 0x44) + 0x18});
    call(rdram, ctx, runtime, 0x257188u, {g.ld32(obj + 0x44)});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x257550u, {light});
    g.st8(light + 2, g.ld8(g.ld32(obj + 0x44) + 2));
    if (owner != 0)
        call(rdram, ctx, runtime, 0x25E7F8u, {owner, light});
    call(rdram, ctx, runtime, 0x141108u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x1DABC8u, {obj + 0x44});
    const uint32_t old = g.ld32(obj + 0x44);
    setReg(ctx, 4, old);
    if (old != light)
    {
        if (old != 0)
            call(rdram, ctx, runtime, 0x1DAB38u, {old});
        g.st32(obj + 0x44, light);
    }
    call(rdram, ctx, runtime, 0x1410C0u, {g.ld32(obj + 0x44)});
    retVoid(ctx);
}
