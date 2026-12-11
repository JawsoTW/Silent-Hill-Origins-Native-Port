// 0x3248C8 SendRpc8 (a0, a1, a2, req): 0x324158(0x80000008, req, 0x40, 0, t0 = 0, t1 = 0); returns 0x800 when that gives 0, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x3248C8, SendRpc8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t req = arg(ctx, 3);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    jal(rdram, ctx, runtime, 0x324158u, {0x80000008u, req, 0x40u, 0u});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x800u);
}
