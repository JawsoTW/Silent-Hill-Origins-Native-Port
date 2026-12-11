// 0x171B68 IsNearOrigin_171B68(obj, point): the same test as IsNearOrigin_1725C8 (0x1725C8): point transformed by
// obj's matrix +0x90 (ModuleHookC (0x24EBE8)(&out, point, 1, obj + 0x90)); 1 when x, y, z are all strictly
// between -0.5 and 0.5
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x171B68, IsNearOrigin_171B68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    setReg(ctx, 7, obj + 0x90);
    setReg(ctx, 4, frame.at(0));
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x24EBE8u);
    const float half = 0.5f, minusHalf = -0.5f;
    ctx->f[2] = half;
    setReg(ctx, 2, 0);
    // the game loads the next coordinate into f0 before it knows whether the lower bound held
    float v = g.ldf(frame.at(0));
    ctx->f[0] = v;
    if (!setCC(ctx, lt_s(v, half)))
        return retVoid(ctx);
    ctx->f[1] = minusHalf;
    for (uint32_t i = 0; i < 3; ++i)
    {
        const bool above = setCC(ctx, lt_s(minusHalf, v));
        if (i == 2)
        {
            setReg(ctx, 2, above ? 1u : 0u);
            return retVoid(ctx);
        }
        v = g.ldf(frame.at(4 * (i + 1)));
        ctx->f[0] = v;
        if (!above)
            return retVoid(ctx);
        if (!setCC(ctx, lt_s(v, half)))
            return retVoid(ctx);
    }
    retVoid(ctx);
}
