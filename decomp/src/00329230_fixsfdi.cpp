// 0x329230 fixsfdi (x f12): libgcc __fixsfdi: for x < 0 returns -__fixunssfdi(-x) (0x1F69B0), else __fixunssfdi(x); 64-bit v0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x329230, fixsfdi, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0);
    if (lt_s(x, 0.0f))
    {
        ctx->f[12] = neg_s(x);
        jal(rdram, ctx, runtime, 0x1F69B0u);
        setReg64(ctx, 2, 0 - reg64(ctx, 2));
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x1F69B0u);
    retVoid(ctx);
}
