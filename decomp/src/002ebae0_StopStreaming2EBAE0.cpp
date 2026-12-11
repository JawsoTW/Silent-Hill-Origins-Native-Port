// 0x2EBAE0 StopStreaming2EBAE0(stream): clears the words at gp-0x7378 / gp-0x737C and three on the frame, sets the
// stream up (SetupStream2EB818 0x2EB818(stream, the three words)), clears stream+0x1418 and queues command 0x12
// (RwaRPCTransfer 0x2E8E00 with all 0). While gp-0x7368 is set it waits (0x3215A0(0)). Bits 0 / 1 of gp-0x6F78 each
// run Call2EE380Mode0 0x2ED880(0x1C0000 / 0x1E0000, 0x20000); then Reset70E890 0x2ED908(); with gp-0x7358 set
// command 0x2C goes out with this thread's id (GetThreadId 0x321210) and gp-0x7358 (RwaRPCTransfer(0, 0, 0, 0x2C, 0,
// id, gp-0x7358, 0)) and the thread sleeps (SleepThread 0x321240); last ShutdownStreaming 0x2E9110() and gp-0x7350 =
// 0. Returns what the last call returns.
// 0x30-byte frame: the words +0..+8, ra +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x2EBAD8
// starts with two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EBAE0, StopStreaming2EBAE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st32(gp - 0x7378u, 0);
    g.st64(sp + 0x20u, s0[0]);
    g.st64(sp + 0x28u, s0[1]);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    setReg64(ctx, 16, stream);
    g.st32(sp, 0);
    g.st32(sp + 4u, 0);
    g.st32(sp + 8u, 0);
    g.st32(gp - 0x737Cu, 0);
    setReg64(ctx, 5, reg64(ctx, 29));
    call(rdram, ctx, runtime, 0x2EB818u);
    g.st32(static_cast<uint32_t>(stream) + 0x1418u, 0);
    const auto transfer = [&](uint32_t command, uint64_t id, uint32_t arg2) {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, command);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, id);
        setReg(ctx, 10, arg2);
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
    };
    transfer(0x12u, 0, 0);
    while (g.ld32(gp - 0x7368u) != 0)
    {
        setReg(ctx, 4, 0);
        call(rdram, ctx, runtime, 0x3215A0u);
    }
    setReg(ctx, 4, 0x1C0000u);
    if ((g.ld32(gp - 0x6F78u) & 1u) != 0)
    {
        setReg(ctx, 5, 0x20000u);
        call(rdram, ctx, runtime, 0x2ED880u);
    }
    setReg(ctx, 4, 0x1E0000u);
    if ((g.ld32(gp - 0x6F78u) & 2u) != 0)
    {
        setReg(ctx, 5, 0x20000u);
        call(rdram, ctx, runtime, 0x2ED880u);
    }
    call(rdram, ctx, runtime, 0x2ED908u);
    if (g.ld32(gp - 0x7358u) != 0)
    {
        call(rdram, ctx, runtime, 0x321210u);
        transfer(0x2Cu, reg64(ctx, 2), gp - 0x7358u);
        call(rdram, ctx, runtime, 0x321240u);
    }
    call(rdram, ctx, runtime, 0x2E9110u);
    s0[0] = g.ld64(sp + 0x20u);
    s0[1] = g.ld64(sp + 0x28u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    g.st32(gp - 0x7350u, 0);
    retVoid(ctx);
}
