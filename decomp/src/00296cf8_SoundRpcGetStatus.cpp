// 0x296CF8 SoundRpcGetStatus(): after 0x296480(2) (0 means not ready: -1), calls sound RPC function 0xC (client
// 0x680340, 4-byte reply into 0x67F9C0); -1 when the call fails; else returns the reply (read uncached), after
// signalling the RPC semaphore (0x321340(*0x67E7EC)) either way and printing "status called" (0x323AF0) when the
// debug level (0x67E7D0) is 2 or more.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296CF8, SoundRpcGetStatus, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kReply = 0x67F9C0u;
    if (call(rdram, ctx, runtime, 0x296480u, {2}) == 0)
        return ret(ctx, 0xFFFFFFFFu);
    g.st32(stackFrame.at(0), 0);
    const uint32_t result = call(rdram, ctx, runtime, 0x324BB8u, {0x680340u, 0xCu, 0, 0, 0, kReply, 4, 0});
    if (static_cast<int32_t>(result) < 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7ECu)});
        return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t status = g.ld32(kReply | 0x20000000u);
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7ECu)});
    if (static_cast<int32_t>(g.ld32(0x67E7D0u)) >= 2)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD620u});
    return ret(ctx, status);
}
