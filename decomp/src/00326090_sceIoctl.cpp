// 0x326090 sceIoctl (fd, request, arg) (the file I/O client, call 5): under the RPC lock (0x325480(5) / 0x3254B0(); the client set up
// first by 0x325508 when 0x6875DC is 0) with 0x72BA88 = arg: -9 for a file not open (0x325000); request 1 answers
// locally whether any no-wait semaphore is pending (table 0x687558) into *arg, 2 / 3 read the 32 / 64-bit status of the
// current buffer (0x72C750 + 0x6875D8 * 0x440, uncached) into *arg (0 returned); others send the handle, request and
// 0x400 bytes of arg (none: size 0) with a semaphore (0x321320, name 0x6B28A8; the request written back, 0x3242E0):
// RPC 0x324F10 (0x420 bytes, answer at 0x72C700): -11 when it fails or the answer word is 0; else it waits (0x321360)
// and returns what the server wrote
#include "decomp_d.h"

PS2X_DECOMP(0x326090, sceIoctl, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint64_t request64 = reg64(ctx, 5);
    const uint64_t argFull = reg64(ctx, 6);
    const uint32_t argp = arg(ctx, 2);
    const uint32_t request = 0x72BAC0u, reply = 0x72C700u, argAt = 0x72BA88u;
    const uint32_t file = jal(rdram, ctx, runtime, 0x325000u);
    const uint64_t found = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x325480u, {5});
    g.st32(argAt, argp);
    if (g.ld32(0x6875DCu) == 0)
        jal(rdram, ctx, runtime, 0x325508u);
    if (found == 0 || g.ld32(file + 4) == 0)
    {
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF7u); // -9
        return;
    }
    g.st32(request + 0x414, 0);
    g.st32(request + 0x418, 0);
    const uint32_t status = (g.ld32(0x6875D8u) * 0x440u + 0x72C750u) | 0x20000000u;
    if (request64 == 2)
    {
        g.st32(argp, g.ld32(status));
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0);
        return;
    }
    if (request64 == 3)
    {
        g.st64(argp, g.ld64(status));
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0);
        return;
    }
    if (request64 == 1)
    {
        jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875ECu)});
        const uint32_t table = 0x687558u;
        uint32_t i = 0;
        if (g.ld32(table) == 0xFFFFFFFFu)
            for (i = 1; i < 0x20 && g.ld32(table + i * 4) == 0xFFFFFFFFu; ++i)
            {
            }
        g.st32(g.ld32(argAt), i == 0x20 ? 0u : 1u); // 1 while a no-wait request is pending
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875ECu)});
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0);
        return;
    }
    g.st32(request + 0x10, static_cast<uint32_t>(request64));
    g.st32(request + 0xC, g.ld32(file));
    if (argFull == 0)
        g.st32(request + 0x41C, 0);
    else
    {
        g.st32(request + 0x41C, 0x400);
        for (uint32_t o = 0; o < 0x400; ++o)
            g.st8(request + 0x14 + o, g.ld8(argp + o)); // the game copies 32 bytes a round (ldl/ldr when unaligned)
        auto ld64u = [&](uint32_t at) {
            uint64_t v = 0;
            for (int b = 7; b >= 0; --b)
                v = v << 8 | g.ld8(at + b);
            return v;
        };
        setReg64(ctx, 5, ld64u(argp + 0x3E0)); // the registers the copy leaves for the next call
        setReg64(ctx, 7, ld64u(argp + 0x3E8));
        setReg64(ctx, 8, ld64u(argp + 0x3F0));
        setReg64(ctx, 9, ld64u(argp + 0x3F8));
        setReg(ctx, 6, argp + 0x400);
    }
    g.st32(frame.at(0x14), 1);
    g.st32(frame.at(0x24), 0x6B28A8u);
    g.st32(frame.at(0x18), 0);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0x10)});
    g.st32(request + 4, frame.at(0x30));
    g.st32(request + 8, 4);
    g.st32(request, sema);
    jal(rdram, ctx, runtime, 0x3242E0u, {request, 0x420});
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, 0x420);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 5, 0, request});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF5u); // -11
        return;
    }
    const uint32_t answer = g.ld32(reply | 0x20000000u); // read uncached
    jal(rdram, ctx, runtime, 0x3254B0u);
    if (answer == 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {sema});
    jal(rdram, ctx, runtime, 0x321330u, {sema});
    ret(ctx, g.ld32(frame.at(0x30)));
}
