// 0x3220C0 iWakeupThreadDeferred(thread): for interrupt handlers. A thread other than the running one (iGetThreadId,
// syscall -0x2F) is woken at once (iWakeupThread 0x321260). The running one cannot be: when the request ring is set
// up (*0x687548) and the id is under 256, a request {kind 0 = WakeupThread, id} goes on the 512-entry ring 0x7296C8
// (the next slot from +4) and the TTY thread's semaphore *0x7296C0 is signalled (iSignalSema 0x321350), which makes
// that thread (0x321EF8) do it; the id is returned. Otherwise -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3220C0, iWakeupThreadDeferred, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t thread = arg(ctx, 0);
    setReg(ctx, 3, 0xFFFFFFD1u); // iGetThreadId (syscall -0x2F)
    ctx->pc = 0x3220D4u;
    runtime->handleSyscall(rdram, ctx, 0x0u);
    const uint32_t running = reg(ctx, 2);
    if (reg64(ctx, 2) != reg64(ctx, 4))
    {
        call(rdram, ctx, runtime, 0x321260u); // iWakeupThread(thread)
        return retVoid(ctx);
    }
    if (!(running < 0x100u) || g.ld32(0x687548u) == 0)
        return ret(ctx, 0xFFFFFFFFu);
    constexpr uint32_t kRing = 0x7296C8u; // {.., next +4, entries {kind, id} from +8}
    const uint32_t at = g.ld32(kRing + 4u) & 0x1FFu;
    g.st32(kRing + 4u, at + 1);
    const uint32_t entry = kRing + at * 2u;
    g.st8(entry + 8u, 0);
    g.st8(entry + 9u, static_cast<uint8_t>(running));
    call(rdram, ctx, runtime, 0x321350u, {g.ld32(0x7296C0u), entry, at * 2u}); // iSignalSema
    ret(ctx, running);
}
