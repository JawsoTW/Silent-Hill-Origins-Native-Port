// 0x11F658 StartSound_11F658(obj, which): fills a request on the stack (method 0xA8 of the vtable at +0x74
// of the part at obj + 0x40, then the callbacks 0x11F4E8, 0x11F518 and, for which 0, 0x11F570; +0x1C = obj + 0x40);
// for which 1 the handle +0x2DAC is cleared first; starts the sound obj->+0x2D9C[which] with func_165AB8 (0x165AB8)
// (*0x338668, it, obj->+0x4C, request, 5 for which 1 else 0, 0) and, when the result's +0x20 is set, keeps its +0 in
// +0x2DAC and (which == 1) in +0x2DB0; returns which == 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11F658, StartSound_11F658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), which = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t part = obj + 0x40;
    const uint32_t vtable = g.ld32(obj + 0x74);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
    const uint32_t method = g.ld32(vtable + 0xAC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {part + delta, frame.at(0), part});
    g.st32(frame.at(0), 0x11F4E8u);
    g.st32(frame.at(4), 0x11F518u);
    const uint32_t sounds = g.ld32(0x338668u);
    if (which == 0)
        g.st32(frame.at(0xC), 0x11F570u);
    else
        g.st32(obj + 0x2DAC, 0);
    const uint32_t other = which ^ 1;
    g.st32(frame.at(0x1C), part);
    const uint32_t sound = g.ld32(obj + which * 4 + 0x2D9C);
    const uint32_t mode = other != 0 ? 0u : 5u;
    const uint32_t r = call(rdram, ctx, runtime, 0x165AB8u, {sounds, sound, g.ld32(obj + 0x4C), frame.at(0), mode, 0});
    if (g.ld32(r + 0x20) != 0)
    {
        g.st32(obj + 0x2DB0, other == 0 ? 1u : 0u);
        g.st32(obj + 0x2DAC, g.ld32(r));
    }
    ret(ctx, other == 0 ? 1u : 0u);
}
