// 0x2A8AD8 CreateWithTwoFloats (f12, f13): p = 0x2B4AD0(0x60, 0x10, 0x30900) (new), then 0x2A8B38(p, f12, f13); returns p
#include "decomp_d.h"

PS2X_DECOMP(0x2A8AD8, CreateWithTwoFloats, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const float a = farg(ctx, 0), b = farg(ctx, 1);
    const uint32_t p = jal(rdram, ctx, runtime, 0x2B4AD0u, {0x60u, 0x10u, 0x30900u});
    ctx->f[12] = a;
    ctx->f[13] = b;
    jal(rdram, ctx, runtime, 0x2A8B38u, {p});
    ret(ctx, p);
}
