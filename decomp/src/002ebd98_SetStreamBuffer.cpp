// 0x2EBD98 SetStreamBuffer(stream, unused, desc): only when the stream already has a buffer (+0x13D4) is anything done.
//   desc +0 set: the record size +0x13C8 = desc +8, the count +0x13CC = desc +4, a new buffer of count * 4 + 0x40
//     bytes from 0x2DC230(size, 1, 0x3080C) at +0x13D4 and 64-aligned at +0x13D0, desc +0 at +0x13C4; when the buffer
//     came back command 0x16 goes out (RwaRPCTransfer 0x2E8E00(0, 0, 0, 0x16, 0, 0, count * 8, 0)) and gp-0x7364 = 1.
//   desc +0 clear: command 0x17 goes out (all 0), it waits while gp-0x7364 is set (0x3215A0(0)), the size and count
//     are cleared, the buffer freed (0x2DC200) when there is one and +0x13C4 / +0x13D4 / +0x13D0 cleared.
// Returns stream. 0x40-byte frame: ra +0, s2..s0 +0x10..+0x30. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EBD98, SetStreamBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), desc = reg64(ctx, 6);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[2]);
    g.st64(sp + 0x28u, saved[3]);
    g.st64(sp + 0x10u, saved[4]);
    g.st64(sp + 0x18u, saved[5]);
    g.st64(sp + 0x30u, saved[0]);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t s = static_cast<uint32_t>(stream) + 0x40u, d = static_cast<uint32_t>(desc);
    setReg64(ctx, 18, stream);
    setReg(ctx, 16, s);
    const auto finish = [&]() {
        setReg64(ctx, 2, stream);
        saved[0] = g.ld64(sp + 0x30u);
        saved[1] = g.ld64(sp + 0x38u);
        saved[2] = g.ld64(sp + 0x20u);
        saved[3] = g.ld64(sp + 0x28u);
        saved[4] = g.ld64(sp + 0x10u);
        saved[5] = g.ld64(sp + 0x18u);
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp));
        retVoid(ctx);
    };
    if (g.ld32(s + 0x1394u) == 0)
        return finish();
    setReg64(ctx, 17, desc);
    const auto transfer = [&](uint32_t command, uint32_t t2) {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, command);
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        setReg(ctx, 10, t2);
        setReg(ctx, 11, 0);
        call(rdram, ctx, runtime, 0x2E8E00u);
    };
    if (g.ld32(d) != 0)
    {
        g.st32(s + 0x1388u, g.ld32(d + 8u));
        const uint32_t count = g.ld32(d + 4u);
        g.st32(s + 0x138Cu, count);
        setReg(ctx, 4, count * 4u + 0x40u);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, 0x3080Cu);
        call(rdram, ctx, runtime, 0x2DC230u);
        const uint32_t buffer = reg(ctx, 2);
        g.st32(s + 0x1394u, buffer);
        g.st32(s + 0x1390u, (buffer + 0x3Fu) & ~0x3Fu);
        g.st32(s + 0x1384u, g.ld32(d));
        if (buffer == 0)
            return finish();
        transfer(0x16u, g.ld32(s + 0x138Cu) << 3);
        g.st32(gp - 0x7364u, 1);
        return finish();
    }
    transfer(0x17u, 0);
    while (g.ld32(gp - 0x7364u) != 0)
    {
        setReg(ctx, 4, 0);
        call(rdram, ctx, runtime, 0x3215A0u);
    }
    const uint32_t buffer = g.ld32(s + 0x1394u);
    g.st32(s + 0x1388u, 0);
    g.st32(s + 0x138Cu, 0);
    if (buffer != 0)
    {
        setReg(ctx, 4, buffer);
        call(rdram, ctx, runtime, 0x2DC200u);
    }
    g.st32(s + 0x1384u, 0);
    g.st32(s + 0x1394u, 0);
    g.st32(s + 0x1390u, 0);
    finish();
}
