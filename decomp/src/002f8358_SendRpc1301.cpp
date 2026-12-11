// 0x2F8358 SendRpc1301 (req, buf, end): 0 when the RPC is not bound (0x686660); under the semaphore 0x727B80 (0x321360 / 0x321340) the block at
// 0x7257C0 gets req's five words, its 16 bytes from +0x14, buf (+0x28) and end (+0x2C), then SifCallRpc (0x324BB8(0x7256C0,
// 0x80001301, 0, block, 0x90, block, 0x90, 0), stack 0); on failure the message 0x6B02E0 (0x2F87C8) and 0, else the
// answer word +0x24
#include "decomp_d.h"

PS2X_DECOMP(0x2F8358, SendRpc1301, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t req = arg(ctx, 0), buf = arg(ctx, 1), end = arg(ctx, 2);
    const uint32_t block = 0x7257C0u, sema = 0x727B80u;
    if (g.ld32(0x686660u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)});
    g.st32(block, g.ld32(req));
    g.st32(block + 0x28, buf);
    const uint32_t w1 = g.ld32(req + 4);
    g.st32(block + 0x2C, end);
    g.st32(block + 4, w1);
    g.st32(block + 8, g.ld32(req + 8));
    g.st32(block + 0xC, g.ld32(req + 0xC));
    g.st32(block + 0x10, g.ld32(req + 0x10));
    for (uint32_t k = 0; k < 0x10; ++k)
        g.st8(block + 0x14 + k, g.ld8(req + 0x14 + k));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0x90);
    setReg(ctx, 9, block);
    setReg(ctx, 10, 0x90);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {0x7256C0u, 0x80001301u, 0u, block});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        jal(rdram, ctx, runtime, 0x2F87C8u, {0x6B02E0u});
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
        ret(ctx, 0);
        return;
    }
    const uint32_t answer = g.ld32(block + 0x24);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
    ret(ctx, answer);
}
