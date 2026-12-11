// 0x1CA6D0 StepRings_1CA6D0(obj, time in f12): for each of the four rings (0x28 bytes from +0x2EC) that is not
// done (+0xC is 0), 0x1B4078(ring+0x18, ring+0x24) with f12 = time, f13 = 5.0, f14 = 0.2, f15 = 0 and f16 = 360.0;
// when that returns 0 the ring's +0x18 is cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA6D0, StepRings_1CA6D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float time = ctx->f[12];
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t ring = obj + 0x2ECu + i * 0x28u;
        const uint32_t done = g.ld32(ring + 0xCu);
        if (done != 0)
        {
            setReg(ctx, 2, done);
            continue;
        }
        ctx->f[13] = 5.0f;
        ctx->f[12] = time;
        ctx->f[14] = 0.2f;
        ctx->f[15] = 0.0f;
        ctx->f[16] = 360.0f;
        if (call(rdram, ctx, runtime, 0x1B4078u, {ring + 0x18u, ring + 0x24u}) == 0)
            g.st32(ring + 0x18u, 0);
    }
    retVoid(ctx);
}
