// 0x13B2A8 SetName_13B2A8(obj, name) with three floats: when name matches 0x68EDB0 (func_197160 (0x197160)):
// fills a request on the stack (method 0xA8 of the vtable at +0x74 of the part at obj + 0x40, then the callbacks
// 0x13B220 and 0x13A910, +0x1C = obj + 0x40), starts the sound +0x2DA8 with func_165AB8 (0x165AB8)(*0x338668, it,
// obj->+0x4C, request, 0, 0) and, when the result's +0x20 is set, func_165718 (0x165718)(*0x338668, its +0, 0) and
// +0x2DAC = its +0; otherwise func_12B7A8 (0x12B7A8)(obj, name) with the three floats
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B2A8, SetName_13B2A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const float x = ctx->f[12], y = ctx->f[13], z = ctx->f[14];
    if (call(rdram, ctx, runtime, 0x197160u, {name, 0x68EDB0u}) == 0)
    {
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = z;
        call(rdram, ctx, runtime, 0x12B7A8u, {obj, name});
        retVoid(ctx);
        return;
    }
    const uint32_t part = obj + 0x40;
    const uint32_t vtable = g.ld32(obj + 0x74);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {part + delta, frame.at(0)});
    const uint32_t sounds = g.ld32(0x338668u);
    g.st32(frame.at(4), 0x13A910u);
    g.st32(frame.at(0x1C), part);
    g.st32(frame.at(0), 0x13B220u);
    const uint32_t sound = g.ld32(obj + 0x2DA8);
    const uint32_t r = call(rdram, ctx, runtime, 0x165AB8u, {sounds, sound, g.ld32(obj + 0x4C), frame.at(0), 0, 0});
    if (g.ld32(r + 0x20) != 0)
    {
        call(rdram, ctx, runtime, 0x165718u, {sounds, g.ld32(r), 0});
        g.st32(obj + 0x2DAC, g.ld32(r));
    }
    retVoid(ctx);
}
