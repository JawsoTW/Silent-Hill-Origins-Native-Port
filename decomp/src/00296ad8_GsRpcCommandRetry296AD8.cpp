// 0x296AD8 GsRpcCommandRetry296AD8(command): 0x2968C0's command send through a second lock (0x67E7F0) and server
// 0x8000059C, with a bounded bind. Prints 0x6AD608 at debug level (0x67E7D0) > 0; makes the semaphores (0x295CA0)
// and polls the lock (0x321370): not given -> -1 for command 8, else 6. sceSifInitRpc (0x324390); unless bound
// (0x67E810 >= 0) binds the client at 0x707B90 (0x3249D8; a failed bind prints 0x6AD5D0 at debug level > 0 and
// retries after a busy-wait of 0x100000 loops; a bind with no server (+0x24) retries the same way up to 17 times,
// then the lock is released (0x321340) and the command goes through 0x2968C0 instead, whose result is returned);
// then 0x67E810 = 0. Clears 0x67E800 with interrupts off (0x326E90 / 0x326EE0). The command goes to 0x707BD0
// (written back, 0x3242E0) and sceSifCallRpc (0x324BB8, function 0) gets a 4-byte answer at 0x680240: a failed
// call releases the lock and returns -1 for command 8, else 6; otherwise prints 0x6AD5F0 at debug level > 0,
// releases the lock and returns the answer (read uncached).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296AD8, GsRpcCommandRetry296AD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const int kSave[7] = {16, 17, 18, 19, 20, 21, 22};
    static const uint32_t kAt[7] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70};
    for (int i = 0; i < 7; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x80)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    const uint32_t kDebug = 0x67E7D0u, kLockSema = 0x67E7F0u, kBound = 0x67E810u;
    const uint32_t kClient = 0x707B90u, kSend = 0x707BD0u, kAnswer = 0x680240u;
    const uint64_t command = reg64(ctx, 4);
    const uint64_t failResult = (command ^ 8u) == 0 ? 0xFFFFFFFFFFFFFFFFull : 6u;
    setReg64(ctx, 18, command);
    setReg64(ctx, 22, sext(0x680000u));
    auto debugOn = [&] { return static_cast<int32_t>(g.ld32(kDebug)) > 0; };
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD608u});
    setReg64(ctx, 20, sext(0x680000u));
    call(rdram, ctx, runtime, 0x295CA0u);
    call(rdram, ctx, runtime, 0x321370u, {g.ld32(kLockSema)});
    if (sext(g.ld32(kLockSema)) != reg64(ctx, 2))
        return finish(failResult);
    setReg64(ctx, 19, sext(0x680000u));
    call(rdram, ctx, runtime, 0x324390u, {0u});
    setReg64(ctx, 17, 0);
    setReg64(ctx, 21, sext(0x700000u));
    if (static_cast<int32_t>(g.ld32(kBound)) < 0)
    {
        int32_t emptyTries = 0;
        setReg64(ctx, 16, sext(kClient));
        for (;;)
        {
            call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x8000059Cu, 0u});
            if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            {
                if (g.ld32(kClient + 0x24u) != 0)
                    break;
                if (emptyTries >= 0x11)
                {
                    call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
                    call(rdram, ctx, runtime, 0x2968C0u, {static_cast<uint32_t>(command)});
                    return finish(reg64(ctx, 2));
                }
                emptyTries++;
                setReg64(ctx, 17, static_cast<uint32_t>(emptyTries));
                setReg64(ctx, 2, static_cast<uint32_t>(emptyTries));
                setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull); // the busy-wait's count, down to -1
                setReg64(ctx, 4, 0xFFFFFFFFFFFFFFFFull);
            }
            else
            {
                if (debugOn())
                    call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5D0u});
                setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull);
                setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
            }
        }
        g.st32(kBound, 0);
    }
    setReg64(ctx, 21, sext(0x700000u));
    call(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    g.st32(0x67E800u, 0);
    setReg64(ctx, 3, sext(0x680000u));
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 16, sext(kSend));
    g.st32(kSend, static_cast<uint32_t>(command));
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 4u});
    setReg64(ctx, 17, sext(kAnswer));
    g.st32(sp, 0);
    setReg64(ctx, 10, 4u);
    setReg64(ctx, 11, 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 0u, 0u, kSend, 4u, kAnswer});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
        return finish(failResult);
    }
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5F0u});
    const uint32_t answer = g.ld32(kAnswer | 0x20000000u);
    setReg64(ctx, 16, sext(answer));
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
    return finish(sext(answer));
}
