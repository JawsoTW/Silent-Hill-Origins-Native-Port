// 0x2F87F0 BindRpc701 (): 0x324390(0), then binds the RPC client 0x727C40 to server 0x80000701 (0x3249D8(client, id, 0)) until its server
// field (+0x24) is set, waiting 10000 loop turns between tries; -1 (with the message 0x6B04C8 printed, 0x323AF0) when the
// bind fails; then clears the words at 0x686668 and 0x68666C, 0x3215A0(0) and returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F87F0, BindRpc701, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t client = 0x727C40u;
    jal(rdram, ctx, runtime, 0x324390u, {0u});
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3249D8u, {client, 0x80000701u, 0u});
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            jal(rdram, ctx, runtime, 0x323AF0u, {0x6B04C8u});
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        for (volatile int32_t wait = 10000; wait != -1; wait = wait - 1)
        {
        }
        if (g.ld32(client + 0x24) != 0)
            break;
    }
    g.st32(0x686668u, 0);
    g.st32(0x68666Cu, 0);
    jal(rdram, ctx, runtime, 0x3215A0u, {0u});
    ret(ctx, 0);
}
