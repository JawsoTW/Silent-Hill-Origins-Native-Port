// 0x296480 GsRpcBegin296480(caller): 0x296218 for the GS library's second IOP client (0x680340). Makes the
// semaphores (0x295CA0), polls the lock semaphore (0x321370 on 0x67E7EC); when that does not give the semaphore back, prints
// "busy" (0x6AD548, with caller and the last caller at 0x67E7D8) if the debug level (0x67E7D0) is above 0 and
// returns 0. Otherwise the caller is noted (0x67E7D8); a call still pending (0x296410(1)) releases the lock again
// (0x321340) and returns 0. Then sceSifInitRpc (0x324390), and unless the client is bound already (0x67E814 >= 0)
// binds it (0x3249D8: the client at 0x680340 to server 0x80000593), retrying after a busy-wait of 0x100000 loops
// while the bind fails (printing 0x6AD570 at debug level > 0) or gives no server (+0x24); then 0x67E814 = 0.
// Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296480, GsRpcBegin296480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const int kSave[3] = {16, 17, 18};
    static const uint32_t kAt[3] = {0x00, 0x10, 0x20};
    for (int i = 0; i < 3; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 3; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x30)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kLockSema = 0x67E7ECu, kDebug = 0x67E7D0u, kCaller = 0x67E7D8u, kBound = 0x67E814u;
    const uint32_t kClient = 0x680340u;
    const uint64_t caller = reg64(ctx, 4);
    setReg64(ctx, 17, caller);
    setReg64(ctx, 16, sext(0x680000u));
    call(rdram, ctx, runtime, 0x295CA0u, {});
    call(rdram, ctx, runtime, 0x321370u, {g.ld32(kLockSema)});
    if (sext(g.ld32(kLockSema)) != reg64(ctx, 2))
    {
        if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
        {
            setReg64(ctx, 5, caller);
            setReg64(ctx, 6, sext(g.ld32(kCaller)));
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD548u});
        }
        return finish(0);
    }
    g.st32(kCaller, static_cast<uint32_t>(caller));
    call(rdram, ctx, runtime, 0x296410u, {1u});
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
        return finish(0);
    }
    setReg64(ctx, 18, sext(0x680000u));
    call(rdram, ctx, runtime, 0x324390u, {0u});
    if (static_cast<int32_t>(g.ld32(kBound)) >= 0)
        return finish(1);
    setReg64(ctx, 17, sext(0x680000u));
    setReg64(ctx, 16, sext(kClient));
    for (;;)
    {
        call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x80000593u, 0u});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
        {
            if (g.ld32(kClient + 0x24u) != 0)
            {
                g.st32(kBound, 0);
                return finish(1);
            }
        }
        else if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD570u});
        // the game's busy-wait: v0 counts 0xFFFFF down to -1
        setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull);
        setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
    }
}
