// 0x2970F0 GsRpcRequest2970F0(request, arg1, arg2, arg3, bytes3): one request to the GS library's IOP module
// (function 9 on the client at 0x67F990). Starts the RPC with 0x296218(0xF) (0 = busy: returns 0). The 0x14-byte
// send block at 0x67E8C0 is {request, arg1, arg2, arg3, 3 bytes copied from bytes3 when it is not 0}; it is written
// back (0x3242E0) and sent with sceSifCallRpc (0x324BB8), the 4-byte answer going to 0x67E840. Prints 0x6AD738 /
// 0x6AD750 / 0x6AD768 at debug level (0x67E7D0) > 0. A failed call releases the lock (0x321340 on *0x67E7E8) and
// returns 0; otherwise the answer is read uncached, the lock released, and the answer returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2970F0, GsRpcRequest2970F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kDebugLevel = 0x67E7D0u, kLock = 0x67E7E8u, kSend = 0x67E8C0u, kAnswer = 0x67E840u;
    constexpr uint32_t kClient = 0x67F990u;
    const uint32_t request = arg(ctx, 0), arg1 = arg(ctx, 1), arg2 = arg(ctx, 2), arg3 = arg(ctx, 3);
    const uint32_t bytes3 = arg(ctx, 4); // t0
    if (call(rdram, ctx, runtime, 0x296218u, {0xFu}) == 0)
        return ret(ctx, 0);
    if (static_cast<int32_t>(g.ld32(kDebugLevel)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD738u});
    g.st32(kSend, request);
    g.st32(kSend + 4u, arg1);
    g.st32(kSend + 8u, arg2);
    g.st32(kSend + 0xCu, arg3);
    if (bytes3 != 0)
        for (uint32_t i = 0; i < 3; ++i)
            g.st8(kSend + 0x10u + i, g.ld8(bytes3 + i));
    if (static_cast<int32_t>(g.ld32(kDebugLevel)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD750u});
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 0x14u});
    g.st32(stackFrame.at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 9u, 0u, kSend, 0x14u, kAnswer, 4u, 0u});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLock)});
        return ret(ctx, 0);
    }
    if (static_cast<int32_t>(g.ld32(kDebugLevel)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD768u});
    const uint32_t answer = g.ld32(kAnswer | 0x20000000u);
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLock)});
    return ret(ctx, answer);
}
