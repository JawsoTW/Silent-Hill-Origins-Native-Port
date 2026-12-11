// 0x295EF8 GsRpcOpen295EF8(info, name, flags): asks the GS library's IOP module to open name (function 0 on the
// client at 0x707B40) and returns its answer. Makes the semaphores (0x295CA0) and polls the lock (0x321370 on
// 0x67E7E8): not given -> returns 0. Notes the caller (0x67E7DC = 1); a call still pending (0x296370(1)) releases the
// lock (0x321340) and returns 0. Then sceSifInitRpc (0x324390); unless bound (0x67E80C >= 0) binds the client to
// server 0x80000597 (0x3249D8), retried after a busy-wait of 0x100000 loops while it fails (printing 0x6AD478 at
// debug level (0x67E7D0) > 0) or gives no server (+0x24); then 0x67E80C = 0.
// The 0x12C-byte send block at 0x7079C0 gets the name at +0x24 (at most 0x100 bytes; ended at +0x123 when it does not
// fit), the block's own address at +0x124 and flags at +0x128; it is written back (0x3242E0) and sent with
// sceSifCallRpc (0x324BB8), the 4-byte answer going to 0x707B00. A failed call releases the lock and returns 0.
// Otherwise the first 0x24 bytes of the block (read uncached; the module fills them in) are copied to info, printed at
// debug level > 0 (0x6AD4B0 info + 8, 0x6AD4C0 word +4, 0x6AD4D0 word +0), the lock is released, and the answer
// (read uncached) returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x295EF8, GsRpcOpen295EF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kDebug = 0x67E7D0u, kCaller = 0x67E7DCu, kLockSema = 0x67E7E8u, kBound = 0x67E80Cu;
    constexpr uint32_t kClient = 0x707B40u, kSend = 0x7079C0u, kAnswer = 0x707B00u, kUncached = 0x20000000u;
    const uint32_t info = arg(ctx, 0), name = arg(ctx, 1), flags = arg(ctx, 2);
    auto debugOn = [&] { return static_cast<int32_t>(g.ld32(kDebug)) > 0; };
    auto busyWait = [&] {
        for (volatile int32_t n = 0x100000; n != -1; --n)
        {
        }
        setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull); // the count, down to -1
        setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
    };
    auto release = [&] { call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)}); };

    call(rdram, ctx, runtime, 0x295CA0u);
    call(rdram, ctx, runtime, 0x321370u, {g.ld32(kLockSema)});
    if (sext(g.ld32(kLockSema)) != reg64(ctx, 2))
        return ret(ctx, 0);
    g.st32(kCaller, 1);
    call(rdram, ctx, runtime, 0x296370u, {1u});
    if (reg64(ctx, 2) != 0)
    {
        release();
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x324390u, {0u});
    if (static_cast<int32_t>(g.ld32(kBound)) < 0)
    {
        for (;;)
        {
            call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x80000597u, 0u});
            if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            {
                if (g.ld32(kClient + 0x24u) != 0)
                    break;
            }
            else if (debugOn())
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD478u});
            busyWait();
        }
        g.st32(kBound, 0);
    }

    // the name, as the module wants it
    const uint32_t nameAt = kSend + 0x24u;
    uint32_t length = 0;
    g.st8(nameAt, g.ld8(name));
    if (g.ld8(name) != 0)
    {
        setReg(ctx, 6, nameAt); // the copy loop's base register, still set at the printf
        for (length = 1; length < 0x100u; ++length)
        {
            const uint8_t c = g.ld8(name + length);
            g.st8(nameAt + length, c);
            if (c == 0)
                break;
        }
    }
    if (length == 0x100u)
        g.st8(kSend + 0x123u, 0);
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD498u, nameAt});
    g.st32(kSend + 0x128u, flags);
    g.st32(kSend + 0x124u, kSend);
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 0x12Cu});
    g.st32(stackFrame.at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 0u, 0u, kSend, 0x12Cu, kAnswer, 4u, 0u});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        release();
        return ret(ctx, 0);
    }

    // the module's reply in the first 0x24 bytes
    for (uint32_t i = 0; i < 0x24u; ++i)
        g.st8(info + i, g.ld8((kSend | kUncached) + i));
    setReg64(ctx, 5, g.ld64((kSend | kUncached) + 0x10u)); // the copy's registers, still set at the calls below
    setReg64(ctx, 6, g.ld64((kSend | kUncached) + 0x18u));
    if (debugOn())
    {
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD4B0u, info + 8u});
        if (debugOn())
        {
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD4C0u, g.ld32(info + 4u)});
            if (debugOn())
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD4D0u, g.ld32(info)});
        }
    }
    const uint32_t answer = g.ld32(kAnswer | kUncached);
    release();
    return ret(ctx, answer);
}
