// 0x295D88 ShutdownSoundRpc(): when the sound RPC is running (0x67E7D4), marks it stopped (0x67E820 = -1) and signals
// its semaphore (0x321340(*0x67E7E0)); deletes the four semaphores (0x321330: *0x67E7E8, *0x67E7EC, *0x67E7F0,
// *0x67E7E0), then with interrupts off (0x326E90) removes interrupt handler 0x80000012 (0x323F90) and turns them back
// on (0x326EE0) when they were on. Returns the last call's result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x295D88, ShutdownSoundRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    if (g.ld32(0x67E7D4u) != 0)
    {
        g.st32(0x67E820u, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7E0u)});
    }
    call(rdram, ctx, runtime, 0x321330u, {g.ld32(0x67E7E8u)});
    call(rdram, ctx, runtime, 0x321330u, {g.ld32(0x67E7ECu)});
    call(rdram, ctx, runtime, 0x321330u, {g.ld32(0x67E7F0u)});
    call(rdram, ctx, runtime, 0x321330u, {g.ld32(0x67E7E0u)});
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    call(rdram, ctx, runtime, 0x323F90u, {0x80000012u});
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u);
    ctx->pc = reg(ctx, 31);
}
