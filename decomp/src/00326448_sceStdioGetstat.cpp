// 0x326448 sceStdioGetstat (name, stat): under the RPC lock (0x325480(0xC) / 0x3254B0(), RPC set up first by 0x325508 when 0x6875DC is 0) the
// name is copied to the request 0x72BAC0 +0x10 (at most 0x3FF bytes and a 0), +0xC = stat, a new semaphore
// SceStdioGetstatSema (0x321320, max 1) at +0, the answer word (on the stack) at +4, +8 = 4; SifCallRpcRetry
// (0x324F10(0x72D1C0, 0xC, 0, request, length + 0x11, 0x72C700, 4, 0)) sends it: -11 when that fails or no reply word
// (0x72C700, read uncached) came (the semaphore deleted, 0x321330); else after waiting on the semaphore (0x321360) and
// deleting it the answer word
#include "decomp_d.h"

PS2X_DECOMP(0x326448, sceStdioGetstat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t name = arg(ctx, 0), stat = arg(ctx, 1);
    const uint32_t request = 0x72BAC0u, reply = 0x72C700u;
    jal(rdram, ctx, runtime, 0x325480u, {0xC});
    if (g.ld32(0x6875DCu) == 0)
        jal(rdram, ctx, runtime, 0x325508u);
    uint32_t n = 0;
    uint8_t c = g.ld8(name);
    g.st8(request + 0x10, c);
    while (c != 0)
    {
        ++n;
        if (!(static_cast<int32_t>(n) < 0x400))
            break;
        c = g.ld8(name + n);
        g.st8(request + 0x10 + n, c);
    }
    if (n == 0x400)
    {
        g.st8(request + 0x40F, 0);
        n = 0x3FF;
    }
    g.st32(request + 0xC, stat);
    g.st32(frame.at(0x14), 1);
    g.st32(frame.at(0x24), 0x6B2968u);
    g.st32(frame.at(0x18), 0);
    jal(rdram, ctx, runtime, 0x321320u, {frame.at(0x10)});
    const uint64_t sema = reg64(ctx, 2);
    auto semaCall = [&](uint32_t fn) {
        setReg64(ctx, 4, sema);
        jal(rdram, ctx, runtime, fn);
    };
    g.st32(request + 4, frame.at(0x30));
    g.st32(request, static_cast<uint32_t>(sema));
    g.st32(request + 8, 4);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, n + 0x11);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 0xC, 0, request});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        semaCall(0x321330u);
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    const uint32_t answered = g.ld32(reply | 0x20000000u);
    jal(rdram, ctx, runtime, 0x3254B0u);
    if (answered == 0)
    {
        semaCall(0x321330u);
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    semaCall(0x321360u);
    semaCall(0x321330u);
    ret(ctx, g.ld32(frame.at(0x30)));
}
