// 0x2E9E58 RequestAndSleep(record): queues command 0x34 for the IOP side with this thread's id (GetThreadId
// 0x321210) and the record's +0x1040 / its word +0x1044 (RwaRPCTransfer 0x2E8E00(0, 0, 0, 0x34, 0, id, record +
// 0x1040, the word)), then sleeps (SleepThread 0x321240) and returns what that returns.
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer; its funcs2 entry 0x2E9E50 starts with two dead
// instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E9E58, RequestAndSleep, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t record = reg64(ctx, 4);
    const uint32_t r = static_cast<uint32_t>(record);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 16, record);
    call(rdram, ctx, runtime, 0x321210u);
    setReg(ctx, 3, r + 0x40u);
    setReg(ctx, 10, r + 0x1040u);
    setReg(ctx, 11, g.ld32(r + 0x1044u));
    setReg64(ctx, 9, reg64(ctx, 2));
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0x34u);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2E8E00u);
    call(rdram, ctx, runtime, 0x321240u);
    s0[0] = g.ld64(sp + 0x10u);
    s0[1] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
