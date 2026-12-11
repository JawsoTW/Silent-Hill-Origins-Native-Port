// 0x324390 SifInitRpc (): once (0x687554, set with interrupts off): SifInitCmd (0x323C48), then with interrupts off the RPC
// state at 0x72BA40 (+0 1, +4 the 0x72A240 packet buffer, +0x14 the 0x72AA40 receive buffer and +0x1C 0x72B240, all
// uncached, sizes 0x20 at +8 / +0x18 / +0x20) and the system commands 0x80000008-0x8000000A and 0x8000000C (0x323F18
// with handlers 0x324690, 0x324908, 0x324B28, 0x3247A0); unless SIF register 0x80000002 (0x321730) is already set,
// sends command 0x80000002 (0x324118, 0x10 bytes from 0x72A280 with +0xC = 1), waits for 0x323C20(0) and sets that
// register to 1 (0x321720, a tail jump)
#include "decomp_d.h"

PS2X_DECOMP(0x324390, SifInitRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t tail = 0x326EE0u;
    {
        const Frame frame(ctx, 0x40);
        jal(rdram, ctx, runtime, 0x326E90u);
        const uint32_t done = g.ld32(0x687554u);
        setReg(ctx, 3, 0x680000u);
        setReg(ctx, 2, done);
        if (done == 0)
        {
            g.st32(0x687554u, 1);
            jal(rdram, ctx, runtime, 0x326EE0u);
            jal(rdram, ctx, runtime, 0x323C48u);
            jal(rdram, ctx, runtime, 0x326E90u);
            const uint32_t rpc = 0x72BA40u, packet = 0x72A240u;
            const uint32_t recv = 0x72AA40u | 0x20000000u, other = 0x72B240u | 0x20000000u;
            g.st32(rpc + 0x20, 0x20);
            g.st32(rpc, 1);
            g.st32(rpc + 0x14, recv);
            g.st32(rpc + 4, packet | 0x20000000u);
            g.st32(rpc + 0x1C, other);
            g.st32(rpc + 8, 0x20);
            g.st32(rpc + 0xC, 0);
            g.st32(rpc + 0x10, 0);
            g.st32(rpc + 0x18, 0x20);
            g.st32(rpc + 0x24, 0);
            setReg(ctx, 7, other);
            setReg(ctx, 8, 0x730000u);
            jal(rdram, ctx, runtime, 0x323F18u, {0x80000008u, 0x324690u, rpc});
            jal(rdram, ctx, runtime, 0x323F18u, {0x80000009u, 0x324908u, rpc});
            jal(rdram, ctx, runtime, 0x323F18u, {0x8000000Au, 0x324B28u, rpc});
            jal(rdram, ctx, runtime, 0x323F18u, {0x8000000Cu, 0x3247A0u, rpc});
            jal(rdram, ctx, runtime, 0x326EE0u);
            jal(rdram, ctx, runtime, 0x321730u, {0x80000002u});
            if (reg64(ctx, 2) != 0)
            {
                retVoid(ctx);
                return;
            }
            g.st32(packet + 0x4C, 1);
            setReg(ctx, 7, 0);
            setReg(ctx, 8, 0);
            setReg(ctx, 9, 0);
            jal(rdram, ctx, runtime, 0x324118u, {0x80000002u, packet + 0x40, 0x10});
            do
                jal(rdram, ctx, runtime, 0x323C20u, {0});
            while (reg64(ctx, 2) == 0);
            setReg(ctx, 4, 0x80000002u);
            setReg(ctx, 5, 1);
            tail = 0x321720u;
        }
    }
    tailJump(ctx, tail);
}
