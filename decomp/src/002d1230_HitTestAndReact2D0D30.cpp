// 0x2D1230 HitTestAndReact2D0D30 (a0, obj, hit, f12): r = 0x2D0D30(a0, obj, hit + 0x100, hit + 0x10C, t0 = hit + 0x110); when it hit and the
// distance hit->+0x110 is below f12, 0x2C68C8(obj, hit) and returns 1; else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2D1230, HitTestAndReact2D0D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), hit = arg(ctx, 2);
    const float limit = farg(ctx, 0);
    setReg(ctx, 8, hit + 0x110);
    jal(rdram, ctx, runtime, 0x2D0D30u, {arg(ctx, 0), obj, hit + 0x100, hit + 0x10C});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(hit + 0x110);
    if (!lt_s(ctx->f[0], limit))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2C68C8u, {obj, hit});
    ret(ctx, 1);
}
