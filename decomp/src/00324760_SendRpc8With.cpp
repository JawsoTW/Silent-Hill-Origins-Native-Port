// 0x324760 SendRpc8With (a0, a1, a2, req): 0x324158(0x80000008, req, 0x40, req->+0x24, t0 = req->+0x28, t1 = req->+0x2C); returns 0x800 when
// that gives 0, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x324760, SendRpc8With, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 3);
    setReg(ctx, 8, g.ld32(req + 0x28));
    setReg(ctx, 9, g.ld32(req + 0x2C));
    jal(rdram, ctx, runtime, 0x324158u, {0x80000008u, req, 0x40u, g.ld32(req + 0x24)});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x800u);
}
