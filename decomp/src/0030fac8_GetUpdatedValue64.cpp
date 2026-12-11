// 0x30FAC8 GetUpdatedValue64 (obj): s = obj->+0x40; unless flag 2 of s->+0x94 is set, calls 0x30FE90(s) first; f0 = s->+0x64; v0 = 2
// (the flag) or the call's v0
#include "decomp_d.h"

PS2X_DECOMP(0x30FAC8, GetUpdatedValue64, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = g.ld32(arg(ctx, 0) + 0x40);
    const uint32_t flag = g.ld32(s + 0x94) & 2;
    uint32_t r = flag;
    if (flag == 0)
        r = jal(rdram, ctx, runtime, 0x30FE90u, {s});
    ctx->f[0] = g.ldf(s + 0x64);
    ret(ctx, r);
}
