// 0x325A68 QueryDeviceRpc (): with the current device (0x325000(), under 0x325480(1) / 0x3254B0()): -9 when RPC is off (0x6875DC), there is no
// device or it is not open (+4); else the request 0x72BAC0 gets a new semaphore (0x321320, max 1, option 0x6B2848), the
// answer buffer (a word on the stack), 4, the device's +0 and index ((device - 0x72CFC0) >> 4), and SifCallRpcRetry
// (0x324F10(0x72D1C0, 1, 0, request, 0x14, 0x72C700, 4, 0)) sends it: -11 when that fails (device +4 kept) or no reply
// word (0x72C700, uncached) came; else after the semaphore is signalled the answer, or 0 when it is not negative
#include "decomp_d.h"

PS2X_DECOMP(0x325A68, QueryDeviceRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t req = 0x72BAC0u, reply = 0x72C700u;
    const uint32_t dev = jal(rdram, ctx, runtime, 0x325000u);
    const uint64_t dev64 = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x325480u, {1u});
    if (g.ld32(0x6875DCu) == 0 || dev64 == 0 || g.ld32(dev + 4) == 0)
    {
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF7u);
        return;
    }
    g.st32(req + 0xC, g.ld32(dev));
    g.st32(req + 0x10, static_cast<uint32_t>(static_cast<int32_t>(dev - 0x72CFC0u) >> 4));
    const uint32_t param = frame.at(0x10), answer = frame.at(0x30);
    g.st32(param + 4, 1);
    g.st32(param + 0x14, 0x6B2848u);
    g.st32(param + 8, 0);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {param});
    g.st32(req, sema);
    g.st32(req + 4, answer);
    g.st32(req + 8, 4);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, 0x14);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 1u, 0u, req});
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    g.st32(dev + 4, 0);
    const uint32_t got = g.ld32(reply | 0x20000000u);
    jal(rdram, ctx, runtime, 0x3254B0u);
    if (got == 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {sema});
    jal(rdram, ctx, runtime, 0x321330u, {sema});
    const uint32_t v = g.ld32(answer);
    ret(ctx, static_cast<int32_t>(v) > -1 ? 0u : v);
}
