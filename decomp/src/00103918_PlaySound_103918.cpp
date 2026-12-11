// 0x103918 PlaySound_103918(obj, a, b, other): when +0x26C is set and fewer than 16 sounds are kept
// (+0x25C): fills a request on the stack (method 0xA8 of obj's vtable at +0x34), starts the sound +0x270 (other set)
// or +0x26C with func_164CA0 (0x164CA0)(*0x338668, it, obj->+0xC, request, a, b) and, when the result's +0x20 is set,
// keeps its +0 in the list at +0x21C (count +0x25C) and gives func_165718 (0x165718)(*0x338668, it, 0 when +0x298
// is set else 4, result)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103918, PlaySound_103918, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), other = arg(ctx, 3);
    const Frame frame(ctx, 0x80);
    setReg(ctx, 2, g.ld32(obj + 0x26C));
    if (g.ld32(obj + 0x26C) == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0);
    if (g.ld32(obj + 0x25C) >= 0x10)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, frame.at(0)});
    const uint32_t sounds = g.ld32(0x338668u);
    const uint32_t sound = other != 0 ? g.ld32(obj + 0x270) : g.ld32(obj + 0x26C);
    const uint32_t r = call(rdram, ctx, runtime, 0x164CA0u, {sounds, sound, g.ld32(obj + 0xC), frame.at(0), a, b});
    setReg(ctx, 2, g.ld32(r + 0x20));
    if (g.ld32(r + 0x20) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t n = g.ld32(obj + 0x25C);
    g.st32(obj + 0x21C + n * 4, g.ld32(r));
    g.st32(obj + 0x25C, n + 1);
    const uint32_t mode = g.ld32(obj + 0x298) != 0 ? 0u : 4u;
    call(rdram, ctx, runtime, 0x165718u, {sounds, g.ld32(r), mode, r});
    retVoid(ctx);
}
