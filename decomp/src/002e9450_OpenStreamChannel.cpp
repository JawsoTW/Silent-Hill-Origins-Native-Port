// 0x2E9450 OpenStreamChannel(stream, a1, desc): 0x2EB768 (the arguments as they came) first; 0 from it returns 0.
// The first time (gp-0x737C still 0) commands 0x38 and 0x3A fetch the IOP-side ids into gp-0x737C / gp-0x7378 (each
// RwaRPCTransfer 0x2E8E00(0, 0, 0, command, 0, GetThreadId 0x321210(), the address, the buffer 0x70E480 /
// 0x70E540) followed by SleepThread 0x321240). Then 0x2EDC50(stream +0x2C0), the reply area is reset (with s =
// stream +0x40: +0x1F00 / +0x1F04 = 0 and +0xEC0 their doubleword, +0x1F58 = 3, +0x1F60 = 2, +0x1F40 = 9, +0x2004 = 1,
// +0x1008 / +0x1F08 / +0xEC8 / +0x1F50 / +0x1F54 / +0x1F5C / +0x1F44 / +0x1F48 / +0x1F4C and the byte +0x1F64 = 0) and
// its 0x100 bytes at stream +0x1F80 copied to stream +0xF40; s +0xE98 and s +0x2008 = 0x2DC640() - 1 (two calls), s
// +0x1004 = 0 and command 0x32 asks for the channel into s +0x1004 (t2 = stream +0x1044, t3 = stream +0x1F80).
// Without a channel 0 is returned. Otherwise the request at 0x70E480 = {channel, 4, desc +0, +4, +8} goes out
// (0x321B90(0x70E480, 0x70E53F); command 0x3C to gp-0x737C with 0xC0 bytes), command 0x36 fills s +0x1000 (t3 = the
// channel), s +8 = 0, s +4 = 1, s +0 = s +0x1000 + 0x24, s +0x1B4 = s +0x1000 + 0x1BC and 0x321B90(s, s +0x203F).
// Returns stream. 0x60-byte frame: ra +0, s4..s0 +0x10..+0x50. Reached only through a pointer.
#include "mpeg_mmi.h" // lq / sq

PS2X_DECOMP(0x2E9450, OpenStreamChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), descReg = reg64(ctx, 6);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0x50u, 0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t st = static_cast<uint32_t>(stream), s = st + 0x40u, desc = static_cast<uint32_t>(descReg);
    setReg64(ctx, 18, stream);
    setReg(ctx, 17, s);
    setReg64(ctx, 19, descReg);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 5; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp));
        retVoid(ctx);
    };
    call(rdram, ctx, runtime, 0x2EB768u);
    const uint32_t ids = g.ld32(gp - 0x737Cu);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    // RwaRPCTransfer with this thread's id in t1
    const auto request = [&](uint32_t a0, uint32_t a1, uint32_t a2, uint32_t command, uint32_t t2, uint32_t t3) {
        call(rdram, ctx, runtime, 0x321210u);
        const uint64_t id = reg64(ctx, 2);
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        setReg(ctx, 6, a2);
        setReg(ctx, 7, command);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, id);
        setReg(ctx, 10, t2);
        setReg(ctx, 11, t3);
        call(rdram, ctx, runtime, 0x2E8E00u);
        call(rdram, ctx, runtime, 0x321240u);
    };
    setReg(ctx, 4, st + 0x2C0u);
    if (ids == 0)
    {
        request(0, 0, 0, 0x38u, gp - 0x737Cu, 0x70E480u);
        request(0, 0, 0, 0x3Au, gp - 0x7378u, 0x70E540u);
    }
    setReg(ctx, 4, st + 0x2C0u);
    setReg(ctx, 20, st + 0x1044u);
    call(rdram, ctx, runtime, 0x2EDC50u);
    g.st32(s + 0x1F00u, 0);
    g.st32(s + 0x1F04u, 0);
    const uint64_t pair = g.ld64(s + 0x1F00u);
    g.st32(s + 0x1F58u, 3);
    g.st64(s + 0xEC0u, pair);
    g.st32(s + 0x1F60u, 2);
    setReg(ctx, 16, st + 0x1F80u);
    g.st32(s + 0x1F40u, 9);
    g.st32(s + 0x2004u, 1);
    for (uint32_t off : {0x1008u, 0x1F08u, 0xEC8u, 0x1F50u, 0x1F54u, 0x1F5Cu, 0x1F44u, 0x1F48u, 0x1F4Cu})
        g.st32(s + off, 0);
    g.st8(s + 0x1F64u, 0);
    mpeg_mmi::Quad q0, q1;
    for (uint32_t from = st + 0x1F80u, to = st + 0xF40u; from != st + 0x2080u; from += 0x20u, to += 0x20u)
    {
        q0 = mpeg_mmi::lq(g, from);
        q1 = mpeg_mmi::lq(g, from + 0x10u);
        mpeg_mmi::sq(g, to, q0);
        mpeg_mmi::sq(g, to + 0x10u, q1);
    }
    std::memcpy(&ctx->r[4], q0.b, 16);
    std::memcpy(&ctx->r[5], q1.b, 16);
    setReg(ctx, 6, 9);
    setReg(ctx, 7, st + 0x2080u);
    call(rdram, ctx, runtime, 0x2DC640u);
    g.st32(s + 0xE98u, reg(ctx, 2) - 1u);
    call(rdram, ctx, runtime, 0x2DC640u);
    g.st32(s + 0x1004u, 0);
    g.st32(s + 0x2008u, reg(ctx, 2) - 1u);
    request(0, 0, 0, 0x32u, st + 0x1044u, st + 0x1F80u);
    const uint32_t channel = g.ld32(s + 0x1004u);
    if (channel == 0)
        return finish(0);
    const uint32_t req = 0x70E480u;
    setReg(ctx, 16, req);
    g.st32(req, channel);
    g.st32(req + 4u, 4);
    g.st32(req + 8u, g.ld32(desc));
    g.st32(req + 0xCu, g.ld32(desc + 4u));
    g.st32(req + 0x10u, g.ld32(desc + 8u));
    setReg(ctx, 4, req);
    setReg(ctx, 5, req + 0xBFu);
    call(rdram, ctx, runtime, 0x321B90u);
    call(rdram, ctx, runtime, 0x321210u);
    {
        const uint64_t id = reg64(ctx, 2);
        setReg(ctx, 4, g.ld32(gp - 0x737Cu));
        setReg(ctx, 5, req);
        setReg(ctx, 6, 0xC0u);
        setReg(ctx, 7, 0x3Cu);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, id);
        setReg(ctx, 10, 0);
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
        call(rdram, ctx, runtime, 0x321240u);
    }
    call(rdram, ctx, runtime, 0x321210u);
    {
        const uint64_t id = reg64(ctx, 2);
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, 0x36u);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, id);
        setReg(ctx, 10, s + 0x1000u);
        setReg(ctx, 11, g.ld32(s + 0x1004u));
        call(rdram, ctx, runtime, 0x2E8E00u);
        call(rdram, ctx, runtime, 0x321240u);
    }
    const uint32_t top = g.ld32(s + 0x1000u);
    g.st32(s + 8u, 0);
    g.st32(s + 4u, 1);
    g.st32(s, top + 0x24u);
    g.st32(s + 0x1B4u, top + 0x1BCu);
    setReg(ctx, 4, s);
    setReg(ctx, 5, s + 0x203Fu);
    setReg(ctx, 6, top + 0x1BCu);
    call(rdram, ctx, runtime, 0x321B90u);
    finish(stream);
}
