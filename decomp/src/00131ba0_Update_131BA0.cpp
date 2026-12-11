// 0x131BA0 Update_131BA0(obj, f12 = t): func_123480 (0x123480)(obj); the sound *0x6B4788 is stopped for +0xC4
// (func_1FF460 (0x1FF460)(&{handle, +0xC4}) while live), func_18B8E8 (0x18B8E8)(*0x338ACC, obj->+0x40 + 0x10),
// func_1358F0 (0x1358F0)(obj) with t, func_1364A0 (0x1364A0)(obj), the method at vtable +0x2C0; when +0x1B88 differs
// from
// +0x1B84 it is taken, s = func_139120 (0x139120)(13) and func_1F4BE0 (0x1F4BE0)(e, s, +0x1B84) for e =
// func_1F4F58 (0x1F4F58)(func_1F48D0 (0x1F48D0)(), 0x68DC80, 1) when both are set; then the sound *0x6BEEE0 is
// stopped
// with func_1FF460(&{handle, 0}) while live
#include "ps2x_decomp.h"

PS2X_DECOMP(0x131BA0, Update_131BA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t = ctx->f[12];
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x123480u, {obj});
    const uint32_t sound = g.ld32(0x6B4788u);
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    if (sound != g.ld32(0x701A70u) && g.ld32(sound) != 0)
    {
        g.st32(frame.at(0), sound);
        g.st32(frame.at(4), g.ld32(obj + 0xC4));
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    call(rdram, ctx, runtime, 0x18B8E8u, {g.ld32(0x338ACCu), g.ld32(obj + 0x40) + 0x10});
    ctx->f[12] = t;
    call(rdram, ctx, runtime, 0x1358F0u, {obj});
    call(rdram, ctx, runtime, 0x1364A0u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2C0));
    const uint32_t method = g.ld32(vtable + 0x2C4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t wanted = g.ld32(obj + 0x1B88);
    setReg(ctx, 2, g.ld32(obj + 0x1B84));
    if (wanted == g.ld32(obj + 0x1B84))
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x1B84, wanted);
    const uint32_t s = call(rdram, ctx, runtime, 0x139120u, {0xD});
    const uint32_t base = call(rdram, ctx, runtime, 0x1F48D0u);
    if (base != 0)
    {
        const uint32_t e = call(rdram, ctx, runtime, 0x1F4F58u, {base, 0x68DC80u, 1});
        if (e != 0)
            call(rdram, ctx, runtime, 0x1F4BE0u, {e, s, g.ld32(obj + 0x1B84)});
    }
    setReg(ctx, 2, 0x6C0000u);
    const uint32_t sound2 = g.ld32(0x6BEEE0u);
    if (sound2 != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound2));
        if (g.ld32(sound2) != 0)
        {
            g.st32(frame.at(0), sound2);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
