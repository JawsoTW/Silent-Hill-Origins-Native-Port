// 0x2749A8 CloseRpcDevice(device): sends SIF RPC call 13 (0x324BB8 sceSifCallRpc(0x705448, 13, 0, 0x705480, 0x40,
// 0x705600, 0x10, 0, 0)) under the semaphore at gp - 0x7074, deletes each of the device's request semaphores (count
// +4, the requests at +0x58, 0x80 bytes each, semaphore at +0x60) and that semaphore (0x321330 DeleteSema), then
// frees the request array (RwEngineInstance free, 0x730FC8 + 0x10C) and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2749A8, CloseRpcDevice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t device = arg(ctx, 0);
    const uint32_t sema = reg(ctx, 28) - 0x7074u;
    uint32_t request = g.ld32(device + 0x58u);
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)}); // WaitSema
    g.st32(stackFrame.at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {0x705448u, 0xD, 0, 0x705480u, 0x40, 0x705600u, 0x10, 0});
    setReg(ctx, 4, g.ld32(sema));
    call(rdram, ctx, runtime, 0x321340u); // SignalSema
    request += 0x60u;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(device + 4u)); ++i, request += 0x80u)
    {
        setReg(ctx, 4, g.ld32(request));
        call(rdram, ctx, runtime, 0x321330u); // DeleteSema
    }
    setReg(ctx, 4, g.ld32(sema));
    call(rdram, ctx, runtime, 0x321330u);
    setReg(ctx, 4, g.ld32(device + 0x58u));
    call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu));
    ctx->pc = reg(ctx, 31);
}
