// 0x2F8488 QueryRpc1302 (x): 0 unless the RPC is up (0x686660); under the semaphore 0x727B80: the word at 0x7257C0 = x, then the RPC call
// 0x324BB8(0x7256C0, 0x80001302, 0, 0x7257C0, t0 = 0x90, t1 = 0x7257C0, t2 = 0x90, t3 = 0, a 0 stack argument) (a
// 0x50-byte frame); returns the answer word 0x7257C4, or 0 (with the message 0x6B0300, 0x2F87C8) when the call fails
#include "decomp_d.h"

PS2X_DECOMP(0x2F8488, QueryRpc1302, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t x = arg(ctx, 0);
    if (g.ld32(0x686660u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x727B80u)});
    const uint32_t buf = 0x7257C0u;
    g.st32(buf, x);
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x90);
    setReg(ctx, 9, buf);
    setReg(ctx, 10, 0x90);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {0x7256C0u, 0x80001302u, 0u, buf});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B0300u});
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x727B80u)});
        ret(ctx, 0);
        return;
    }
    const uint32_t sema = g.ld32(0x727B80u);
    const uint32_t answer = g.ld32(buf + 4);
    jal(rdram, ctx, runtime, 0x321340u, {sema});
    ret(ctx, answer);
}
