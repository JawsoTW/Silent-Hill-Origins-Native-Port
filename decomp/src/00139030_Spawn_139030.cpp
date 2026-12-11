// 0x139030 Spawn_139030(obj): method 0xA8 of obj's vtable at +0x34 with (a stack buffer), then with the
// manager at *0x338668: r = func_165AB8 (0x165AB8)(manager, obj->+0x1A98, obj->+0xC, the buffer with +0 = 0x138F70,
// +4 = 0x138FD8 and +0x1C = obj, 0, 0), and when r->+0x20 is set func_165718 (0x165718)(manager, r->+0, 0) and
// func_165AF8 (0x165AF8)(manager, r->+0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x139030, Spawn_139030, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, frame.at(0)});
    const uint32_t mgr = g.ld32(0x338668u);
    g.st32(frame.at(4), 0x138FD8u);
    g.st32(frame.at(0x1C), obj);
    g.st32(frame.at(0), 0x138F70u);
    const uint32_t r = call(rdram, ctx, runtime, 0x165AB8u,
                            {mgr, g.ld32(obj + 0x1A98), g.ld32(obj + 0xC), frame.at(0), 0, 0});
    setReg(ctx, 2, g.ld32(r + 0x20));
    if (g.ld32(r + 0x20) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x165718u, {mgr, g.ld32(r), 0});
    call(rdram, ctx, runtime, 0x165AF8u, {mgr, g.ld32(r)});
    retVoid(ctx);
}
