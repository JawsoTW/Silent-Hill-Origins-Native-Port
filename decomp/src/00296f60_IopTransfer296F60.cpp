// 0x296F60 IopTransfer296F60(sectors, buffer, wait, statusOut): moves sectors * 2048 bytes between buffer and the
// IOP through the RPC at 0x2970F0 (request 2, the answer block 0x707BD8); each answer is (status << 16 | sectors
// done). Prints 0x6AD658 (sectors) at debug level (0x67E7D0) > 0. Without the service up (0x680374 == 0) returns 0.
// The buffer is written back first (0x3242E0). wait == 0: one request; *statusOut = its status; returns its count.
// Otherwise repeats for the rest until all are done: a request that moved nothing and gave no status sleeps 600 us
// (0x322160); a status is kept (printed with 0x6AD688 at debug level > 0), and a status with nothing moved ends it;
// prints 0x6AD6D0 at debug level > 0; *statusOut = the last status; returns the sectors done.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x296F60, IopTransfer296F60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80};
    for (int i = 0; i < 9; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 9; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x90)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kDebug = 0x67E7D0u, kAnswer = 0x707BD8u;
    const uint64_t sectors64 = reg64(ctx, 4), buffer64 = reg64(ctx, 5), wait64 = reg64(ctx, 6), out64 = reg64(ctx, 7);
    const uint32_t sectors = static_cast<uint32_t>(sectors64), buffer = static_cast<uint32_t>(buffer64);
    const uint32_t statusOut = static_cast<uint32_t>(out64);
    setReg64(ctx, 30, out64);
    setReg64(ctx, 20, buffer64);
    setReg64(ctx, 18, sectors64);
    setReg64(ctx, 16, wait64);
    setReg64(ctx, 22, sext(0x680000u));
    auto debugOn = [&] { return static_cast<int32_t>(g.ld32(kDebug)) > 0; };
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD658u, sectors});
    setReg64(ctx, 23, 0);
    if (g.ld32(0x680374u) == 0)
        return finish(0);
    setReg64(ctx, 19, 0);
    call(rdram, ctx, runtime, 0x3242E0u, {buffer, sectors << 11});
    setReg64(ctx, 21, sext(0x700000u));
    if (wait64 == 0)
    {
        call(rdram, ctx, runtime, 0x2970F0u, {0u, sectors, buffer, 2u, kAnswer});
        const uint32_t answer = reg(ctx, 2);
        g.st32(statusOut, answer >> 16);
        return finish(answer & 0xFFFFu);
    }
    uint32_t done = 0, lastStatus = 0;
    for (;;)
    {
        call(rdram, ctx, runtime, 0x2970F0u, {0u, sectors - done, buffer + (done << 11), 2u, kAnswer});
        const uint32_t answer = reg(ctx, 2);
        const uint32_t moved = answer & 0xFFFFu, status = answer >> 16;
        done += moved;
        setReg64(ctx, 17, moved);
        setReg64(ctx, 16, status);
        setReg64(ctx, 19, sext(done));
        if (status != 0)
        {
            lastStatus = status;
            setReg64(ctx, 23, status);
            if (debugOn())
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD688u, done, moved, sectors, status});
        }
        else if (moved == 0)
            call(rdram, ctx, runtime, 0x322160u, {0x258u});
        if (done == sectors || (status != 0 && moved == 0))
            break;
    }
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD6D0u});
    g.st32(statusOut, lastStatus);
    return finish(sext(done));
}
