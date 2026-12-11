// 0x2747C0 SendRpcRequest4(request): under the semaphore at gp - 0x7074, puts the request's word +0x64 into the
// 16-byte send buffer 0x705480 and makes the blocking SIF RPC call 4 on the client 0x705448 (0x324BB8
// sceSifCallRpc(client, 4, 0, send, 16, 0, 0, 0, 0)); marks the request sent (+0x38 = 1, +0x68 = 0) first.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2747C0, SendRpcRequest4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t request = arg(ctx, 0);
    const uint32_t sema = reg(ctx, 28) - 0x7074u;
    constexpr uint32_t kClient = 0x705448u, kSendBuffer = 0x705480u;

    const uint32_t value = g.ld32(request + 0x64u);
    g.st32(request + 0x68u, 0);
    g.st32(kSendBuffer, value);
    g.st32(request + 0x38u, 1);
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema), value, 1}); // WaitSema

    g.st32(stackFrame.at(0), 0); // 9th argument: end-function parameter
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 4, 0, kSendBuffer, 0x10, 0, 0, 0});
    setReg(ctx, 4, g.ld32(sema));
    call(rdram, ctx, runtime, 0x321340u); // SignalSema
    ctx->pc = reg(ctx, 31);
}
