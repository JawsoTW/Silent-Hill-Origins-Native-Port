// 0x324690 FinishRpcRequest (req): for the client at req+0x1C: command 0x8000000A (req+0x20) runs the client's end callback +0x1C (when
// set) with its own gp (+0x18) on its argument +0x20; command 0x80000009 copies req +0x24, +0x28 to client +0x24, +0x14;
// then signals the client's semaphore +8 (0x321350, when not negative), frees +0 with 0x324600 and clears it
#include "decomp_d.h"

PS2X_DECOMP(0x324690, FinishRpcRequest, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0), cmd = g.ld32(req + 0x20);
    uint32_t client = g.ld32(req + 0x1C);
    if (cmd == 0x8000000Au)
    {
        const uint32_t fn = g.ld32(client + 0x1C);
        if (fn != 0)
        {
            const uint64_t gp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(client + 0x18));
            setReg(ctx, 4, g.ld32(client + 0x20));
            jal(rdram, ctx, runtime, fn);
            setReg64(ctx, 28, gp);
            client = g.ld32(req + 0x1C);
        }
    }
    else if (cmd == 0x80000009u)
    {
        g.st32(client + 0x24, g.ld32(req + 0x24));
        g.st32(client + 0x14, g.ld32(req + 0x28));
    }
    const uint32_t sema = g.ld32(client + 8);
    if (static_cast<int32_t>(sema) >= 0)
        jal(rdram, ctx, runtime, 0x321350u, {sema});
    jal(rdram, ctx, runtime, 0x324600u, {g.ld32(client)});
    g.st32(client, 0);
    retVoid(ctx);
}
