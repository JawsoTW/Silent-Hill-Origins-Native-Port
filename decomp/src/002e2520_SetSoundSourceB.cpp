// 0x2E2520 SetSoundSourceB (obj, unused, src): as SetSoundSource: obj->+0x68 = src (cleared first); when src != 0 and obj->+0x9C is 0,
// obj->+0x54 = src->+0x2C as an unsigned int converted to float; then, when obj->+0x48 is set, 0x2D9CF0(it, 9, 1, obj->+0x68);
// returns obj
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2E2520, SetSoundSourceB, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), src = arg(ctx, 2);
    if (g.ld32(obj + 0x68) != 0)
        g.st32(obj + 0x68, 0);
    if (reg64(ctx, 6) != 0)
    {
        const uint32_t busy = g.ld32(obj + 0x9C);
        g.st32(obj + 0x68, src);
        if (busy == 0)
        {
            const uint32_t n = g.ld32(src + 0x2C);
            if (static_cast<int32_t>(n) >= 0)
                ctx->f[0] = cvtsw(static_cast<int32_t>(n));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((n >> 1) | (n & 1u)));
                ctx->f[0] = add_s(half, half);
            }
            g.stf(obj + 0x54, ctx->f[0]);
        }
    }
    const uint32_t target = g.ld32(obj + 0x48);
    if (target != 0)
        jal(rdram, ctx, runtime, 0x2D9CF0u, {target, 9u, 1u, g.ld32(obj + 0x68)});
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
