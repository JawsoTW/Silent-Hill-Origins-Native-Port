// 0x274A80 FileReleaseSlot274A80(handle, owner) (PS2 file layer): the slot = owner's table (+0x58) + handle's index
// byte (+0xC) * 0x80. Records the slot's byte count (+0x44 = the low word of the doubleword +0x10 minus +0x20), asks
// the slot semaphore's state (0x3213A0 ReferSemaStatus(slot+0x60, &status)), takes the global lock (0x321380
// WaitSema(gp-0x7080)) and marks the slot state 2 (+0x38). With a pending buffer (+0x30) it signals the slot semaphore
// (0x321350 SignalSema) once for each waiter the status reported (status word +0xC); else once when the count
// (status +0) was 0. Releases the lock, and runs 0x275158(slot) when the slot has a close callback (+0x68).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x274A80, FileReleaseSlot274A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the callee is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28), status = frame.at(0);
    const uint32_t slot = g.ld32(arg(ctx, 1) + 0x58u) + (static_cast<uint32_t>(g.ld8(arg(ctx, 0) + 0xCu)) << 7);
    const uint64_t diff = g.ld64(slot + 0x10u) - g.ld64(slot + 0x20u);
    g.st32(slot + 0x44u, static_cast<uint32_t>(diff));
    setReg64(ctx, 3, g.ld64(slot + 0x20u));
    call(rdram, ctx, runtime, 0x3213A0u, {g.ld32(slot + 0x60u), status});
    call(rdram, ctx, runtime, 0x321380u, {g.ld32(gp - 0x7080u)});
    g.st32(slot + 0x38u, 2);
    setReg(ctx, 3, 2);
    setReg(ctx, 2, g.ld32(slot + 0x30u));
    if (g.ld32(slot + 0x30u) != 0)
    {
        for (bool first = true;; first = false)
        {
            const int32_t waiters = static_cast<int32_t>(g.ld32(status + 0xCu));
            g.st32(status + 0xCu, static_cast<uint32_t>(waiters - 1));
            // v0 / v1 as the game's loop leaves them (the semaphore calls keep them): the loop's first test has
            // them the other way round from its later ones
            setReg(ctx, first ? 3 : 2, static_cast<uint32_t>(waiters));
            setReg(ctx, first ? 2 : 3, static_cast<uint32_t>(waiters - 1));
            if (waiters <= 0)
                break;
            call(rdram, ctx, runtime, 0x321350u, {g.ld32(slot + 0x60u)});
        }
    }
    else
    {
        setReg(ctx, 2, g.ld32(status));
        if (g.ld32(status) == 0)
            call(rdram, ctx, runtime, 0x321350u, {g.ld32(slot + 0x60u)});
    }
    call(rdram, ctx, runtime, 0x321350u, {g.ld32(gp - 0x7080u)});
    if (g.ld32(slot + 0x68u) != 0)
        call(rdram, ctx, runtime, 0x275158u, {slot});
    ctx->pc = reg(ctx, 31);
}
