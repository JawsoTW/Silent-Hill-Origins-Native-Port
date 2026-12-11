// 0x1BE5A0 Max5_2174A8(obj): the largest (start -10000.0) of 0x2174A8(12.0, 0.0, obj+0x68, obj+0x3C+4k) for
// k = 0..4, returned in f0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BE5A0, Max5_2174A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    float best;
    {
        const uint32_t bits = 0xC61C3C00u;
        std::memcpy(&best, &bits, 4);
    }
    uint32_t s0 = o + 0x3Cu;
    for (int k = 4; k >= 0; --k)
    {
        setReg(ctx, 4, g.ld32(o + 0x68u));
        ctx->f[12] = 12.0f;
        ctx->f[13] = 0.0f;
        setReg(ctx, 5, g.ld32(s0));
        call(rdram, ctx, runtime, 0x2174A8u);
        if (FPU_C_OLT_S(best, ctx->f[0]))
            best = ctx->f[0];
        s0 += 4u;
    }
    ctx->f[0] = best;
    retVoid(ctx);
}
