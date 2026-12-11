// 0x2EB9F8 OpenStreamPort (port): the flags word at gp-0x6F68 + 4 * port; when its 0x1000000 bit is already set, -1; else
// 0x2EDB40(port == 1 ? 0xC : 3) must give that value back, then sets the bit and returns port (else -1)
#include "decomp_d.h"

PS2X_DECOMP(0x2EB9F8, OpenStreamPort, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t port = reg64(ctx, 4);
    const uint32_t flags = 0x6BB070u - 0x6F68u + static_cast<uint32_t>(port) * 4;
    const uint32_t want = static_cast<uint32_t>(port) == 1 ? 0xCu : 3u;
    if ((g.ld32(flags) & 0x1000000u) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    jal(rdram, ctx, runtime, 0x2EDB40u, {want});
    if (reg64(ctx, 2) != want)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(flags, g.ld32(flags) | 0x1000000u);
    setReg64(ctx, 2, port);
    retVoid(ctx);
}
