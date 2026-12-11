// 0x2943E0 SifRequest12(): asks the IOP module for function 0x12 (0x324BB8 SifCallRpc(0x707640, 1, 0, the buffer
// 0x707880 in and out, 0x80 bytes each, no end function)); returns the buffer's word +0xC, or 0 when the call failed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2943E0, SifRequest12, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBuffer = 0x707880u;
    g.st32(kBuffer, 0x12);
    g.st32(stackFrame.at(0), 0); // the 9th argument (end-function argument) on the stack
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, 0x12);
    call(rdram, ctx, runtime, 0x324BB8u, {0x707640u, 1, 0, kBuffer, 0x80u, kBuffer, 0x80u, 0});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(kBuffer + 0xCu));
}
