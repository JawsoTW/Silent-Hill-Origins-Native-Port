// 0x2965D8 GsRpcInit2965D8(mode): (re)starts the GS library's IOP side. Unless an RPC on the second client is still
// pending (0x296410(1): returns 0): sceSifInitRpc (0x324390); the RPC state is reset (0x67E7E4 busy = 1, the bound
// flags 0x67E7FC / 0x67E808..0x67E818 = -1, 0x67E7F8 = 0, the init count 0x67E81C + 1); binds the client at
// 0x707B68 to server 0x80000592 (0x3249D8; retried after a busy-wait of 0x100000 loops while it fails, printing
// 0x6AD588 at debug level > 0, or gives no server), then calls it (sceSifCallRpc 0x324BB8, function 0) with mode
// (0x707BC0, written back first by 0x3242E0) and a 16-byte answer at 0x67F9C0. A failed call: busy = 0, returns 0.
// The answer (read uncached) picks the result: +0xC 0xFF -> 1; 0xFE -> 1 and debug level 1; else 2 when the
// sizes at +4 or +8, / 256 (rounded toward zero), are below 2, else 1. Then busy = 0 and: mode 5 (a shutdown)
// prints 0x6AD5A8 at debug level > 0, deletes the semaphores (0x295D88: ids 0x67E7E8 / 0x67E7EC / 0x67E7E0 back to
// -1) and clears 0x67E804; modes 2-4 and 6+ make the semaphores (0x295CA0) and 0x295E80, 0x67E804 = 1; negative
// modes and 0 / 1 as well.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2965D8, GsRpcInit2965D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90};
    for (int i = 0; i < 9; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0xA0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 9; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0xA0)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    const uint32_t kDebug = 0x67E7D0u, kBusy = 0x67E7E4u, kCount = 0x67E81Cu;
    const uint32_t kClient = 0x707B68u, kSend = 0x707BC0u, kAnswer = 0x67F9C0u;
    const uint64_t mode = reg64(ctx, 4);
    setReg64(ctx, 19, mode);
    call(rdram, ctx, runtime, 0x296410u, {1u});
    if (reg64(ctx, 2) != 0)
        return finish(0);
    setReg64(ctx, 21, sext(0x680000u));
    call(rdram, ctx, runtime, 0x324390u, {0u});
    g.st32(kBusy, 1);
    const uint32_t count = g.ld32(kCount) + 1u;
    for (uint32_t a : {0x67E808u, 0x67E80Cu, 0x67E7FCu, 0x67E814u, 0x67E810u})
        g.st32(a, 0xFFFFFFFFu);
    g.st32(0x67E7F8u, 0);
    g.st32(kCount, count);
    g.st32(0x67E818u, 0xFFFFFFFFu);
    setReg64(ctx, 20, sext(0x680000u));
    setReg64(ctx, 16, sext(0x700000u));
    setReg64(ctx, 17, sext(kClient));
    setReg64(ctx, 18, sext(kSend));
    setReg64(ctx, 30, sext(0x680000u));
    setReg64(ctx, 23, sext(0x680000u));
    setReg64(ctx, 22, sext(0x6B0000u));
    // what the game has in a3-t1 at the first bind
    setReg64(ctx, 7, sext(0x680000u));
    setReg64(ctx, 8, sext(0x680000u));
    setReg64(ctx, 9, sext(0x680000u));
    for (;;)
    {
        call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x80000592u, 0u});
        const uint64_t bound = reg64(ctx, 2);
        setReg64(ctx, 5, bound);
        if (static_cast<int64_t>(bound) >= 0)
        {
            setReg64(ctx, 4, sext(kSend));
            if (g.ld32(kClient + 0x24u) != 0)
                break;
        }
        else
        {
            setReg64(ctx, 6, sext(g.ld32(kCount)));
            if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD588u});
        }
        setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull); // the busy-wait's count, down to -1
        setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
    }
    g.st32(kSend, static_cast<uint32_t>(mode));
    g.st32(0x67E818u, 0);
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 4u});
    setReg64(ctx, 16, sext(kAnswer));
    g.st32(sp, 0);
    setReg64(ctx, 10, 0x10u);
    setReg64(ctx, 11, 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 0u, 0u, kSend, 4u, kAnswer});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        g.st32(kBusy, 0);
        return finish(0);
    }
    const uint32_t kUncached = 0x20000000u;
    const uint32_t status = g.ld32((kAnswer + 0xCu) | kUncached);
    const int32_t size1 = static_cast<int32_t>(g.ld32((kAnswer + 4u) | kUncached));
    const int32_t size2 = static_cast<int32_t>(g.ld32((kAnswer + 8u) | kUncached));
    uint32_t result = 1;
    uint64_t leftA2 = status;
    if (status == 0xFFu)
        ;
    else if (leftA2 = 0xFFFFFFFFFFFFFFFFull, status == 0xFEu)
        g.st32(kDebug, 1);
    else if (size1 / 256 < 2 || size2 / 256 < 2)
        result = 2;
    g.st32(kBusy, 0);
    setReg64(ctx, 16, result);
    // what the game leaves in a0-a2: the answer words it read
    setReg64(ctx, 4, sext(static_cast<uint32_t>(size2)));
    setReg64(ctx, 5, sext(static_cast<uint32_t>(size1)));
    setReg64(ctx, 6, leftA2);
    if (static_cast<int64_t>(mode) == 5)
    {
        setReg64(ctx, 4, sext(0x6B0000u));
        if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5A8u});
        call(rdram, ctx, runtime, 0x295D88u);
        g.st32(0x67E7E8u, 0xFFFFFFFFu);
        g.st32(0x67E7ECu, 0xFFFFFFFFu);
        g.st32(0x67E7E0u, 0xFFFFFFFFu);
        g.st32(0x67E804u, 0);
    }
    else
    {
        call(rdram, ctx, runtime, 0x295CA0u);
        call(rdram, ctx, runtime, 0x295E80u);
        g.st32(0x67E804u, 1);
    }
    return finish(result);
}
