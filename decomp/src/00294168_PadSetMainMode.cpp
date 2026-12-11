// 0x294168 PadSetMainMode(port, slot, mode, lock) (pad library): sends command 6 {port, slot, mode, lock} to the pad
// server (SIF RPC 0x324BB8 on the client at 0x707640, function 1, buffer 0x707880 both ways, 0x80 bytes); 0 when the
// call fails, else the reply's +0x14, after asking for state 2 with PadSetReqState when the reply is 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294168, PadSetMainMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kBuffer = 0x707880u;
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1);
    g.st32(kBuffer + 0xCu, arg(ctx, 2));
    g.st32(kBuffer + 0x10u, arg(ctx, 3));
    g.st32(kBuffer, 6);
    g.st32(kBuffer + 4u, port);
    g.st32(kBuffer + 8u, slot);
    g.st32(stackFrame.at(0), 0);
    const uint32_t result =
        call(rdram, ctx, runtime, 0x324BB8u, {0x707640u, 1, 0, kBuffer, 0x80u, kBuffer, 0x80u, 0});
    if (static_cast<int32_t>(result) < 0)
        return ret(ctx, 0);
    if (g.ld32(kBuffer + 0x14u) == 1)
        call(rdram, ctx, runtime, 0x293F10u, {port, slot, 2});
    return ret(ctx, g.ld32(kBuffer + 0x14u));
}
