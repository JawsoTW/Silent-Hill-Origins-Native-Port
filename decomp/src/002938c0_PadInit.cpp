// 0x2938C0 PadInit() (pad library): clears the open / data fields of the 4 slots of both ports in 0x707690 (+0x10,
// +0x14, +0x18 and the second port's at +0x80), sends command 0x10 (with *0x67E72C) to the pad server (SIF RPC
// 0x324BB8, client 0x707640, function 1, buffer 0x707880 both ways); 0 when that fails; else clears 0x67E728 and,
// with interrupts off (0x326E90, back on with 0x326EE0 when they were on), adds interrupt handler 0x293878 for
// cause 0x80000019 (0x323F18). Returns the reply's +0xC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2938C0, PadInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kBuffer = 0x707880u;
    for (uint32_t slot = 0; slot < 4; ++slot)
    {
        const uint32_t entry = 0x707690u + slot * 0x1Cu;
        g.st32(entry + 0x10u, 0);
        g.st32(entry + 0x18u, 0);
        g.st32(entry + 0x14u, 0);
        g.st32(entry + 0x80u, 0);
        g.st32(entry + 0x88u, 0);
        g.st32(entry + 0x84u, 0);
    }
    g.st32(kBuffer + 0x10u, 0);
    g.st32(kBuffer, 0x10);
    g.st32(kBuffer + 0x14u, g.ld32(0x67E72Cu));
    g.st32(stackFrame.at(0), 0);
    const uint32_t result =
        call(rdram, ctx, runtime, 0x324BB8u, {0x707640u, 1, 0, kBuffer, 0x80u, kBuffer, 0x80u, 0});
    if (static_cast<int32_t>(result) < 0)
        return ret(ctx, 0);
    g.st32(0x67E728u, 0);
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    call(rdram, ctx, runtime, 0x323F18u, {0x80000019u, 0x293878u, 0});
    if (wasOn == 1)
        call(rdram, ctx, runtime, 0x326EE0u);
    return ret(ctx, g.ld32(kBuffer + 0xCu));
}
