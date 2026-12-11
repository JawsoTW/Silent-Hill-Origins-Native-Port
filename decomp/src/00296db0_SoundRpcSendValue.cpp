// 0x296DB0 SoundRpcSendValue(value): after 0x296480(0x22) (0 means not ready: 0), puts the value in the send buffer
// 0x67FE00, writes it back (0x3242E0, 4 bytes) and calls the sound RPC (client 0x680340; function, send size and
// reply size from 0x680368 / 0x68036C / 0x680370, reply into 0x67F9C0); signals the RPC semaphore (0x321340(*0x67E7EC))
// and returns the reply (read uncached), or 0 when the call fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296DB0, SoundRpcSendValue, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kSend = 0x67FE00u, kReply = 0x67F9C0u;
    const uint32_t value = arg(ctx, 0);
    if (call(rdram, ctx, runtime, 0x296480u, {0x22u}) == 0)
        return ret(ctx, 0);
    g.st32(kSend, value);
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 4});
    g.st32(stackFrame.at(0), 0);
    const uint32_t result = call(rdram, ctx, runtime, 0x324BB8u,
                                 {0x680340u, g.ld32(0x680368u), 0, kSend, g.ld32(0x68036Cu), kReply, g.ld32(0x680370u), 0});
    if (static_cast<int32_t>(result) < 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7ECu)});
        return ret(ctx, 0);
    }
    const uint32_t reply = g.ld32(kReply | 0x20000000u);
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7ECu)});
    return ret(ctx, reply);
}
