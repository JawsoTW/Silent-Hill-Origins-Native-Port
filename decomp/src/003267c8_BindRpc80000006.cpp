// 0x3267C8 BindRpc80000006 (): 0 when bound already (the word at 0x6875F8 not negative); else binds the RPC client 0x72D680 to server 0x80000006
// (0x3249D8(client, id, 0)) until its server field (+0x24) is set, waiting 0x100001 loop turns between tries (-1 when
// the bind fails); then clears 0x6875F8, calls 0x324BB8(client, 0xFF, 0, 0, t0 = 0, t1 = 0x72D480, t2 = 4, t3 = 0, stack
// 0) and copies the word it got (0x72D480) to 0x72D6A8: 0, or 0xFFFEFFFF when the call failed
#include "decomp_d.h"

PS2X_DECOMP(0x3267C8, BindRpc80000006, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t client = 0x72D680u, reply = 0x72D480u;
    if (static_cast<int32_t>(g.ld32(0x6875F8u)) >= 0)
    {
        ret(ctx, 0);
        return;
    }
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3249D8u, {client, 0x80000006u, 0u});
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (g.ld32(client + 0x24) != 0)
            break;
        for (volatile int32_t wait = 0x100000; wait != -1; wait = wait - 1)
        {
        }
    }
    g.st32(0x6875F8u, 0);
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {client, 0xFFu, 0u, 0u});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0xFFFEFFFFu);
        return;
    }
    g.stu32(0x72D6A8u, g.ldu32(reply));
    ret(ctx, 0);
}
