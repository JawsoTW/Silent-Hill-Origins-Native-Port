// 0x1A25A8 MoveTo_1A25A8(obj, pos): unless +0x1210 is set: when +0x1334 and +0x34 are set the move happens only if
// pos is more than 1 away from the last point (+0x1360, squared distance); the move copies pos to +0x1360, runs
// 0x1AAB18(obj+0x10, obj+0x1230, pos, 0) and sets +0x1334.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A25A8, MoveTo_1A25A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1);
    Frame f(ctx, 0x30);
    setReg(ctx, 4, obj + 0x10u);
    setReg(ctx, 3, pos);
    setReg(ctx, 2, g.ld32(obj + 0x1210u));
    if (g.ld32(obj + 0x1210u) != 0)
    {
        retVoid(ctx);
        return;
    }
    float d[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        d[k] = FPU_SUB_S(g.ldf(obj + 0x1360u + k * 4u), g.ldf(pos + k * 4u));
        g.stf(f.at(k * 4u), d[k]);
    }
    ctx->f[0] = g.ldf(pos);
    const float dist2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(d[0], d[0]), FPU_MUL_S(d[1], d[1])), FPU_MUL_S(d[2], d[2]));
    setReg(ctx, 2, g.ld32(obj + 0x1334u));
    if (g.ld32(obj + 0x1334u) != 0)
    {
        setReg(ctx, 2, g.ld32(obj + 0x34u));
        if (g.ld32(obj + 0x34u) != 0)
        {
            ctx->f[0] = 1.0f;
            if (!FPU_C_OLT_S(1.0f, dist2))
            {
                retVoid(ctx);
                return;
            }
        }
    }
    const uint64_t xy = static_cast<uint64_t>(g.ld32(pos)) | (static_cast<uint64_t>(g.ld32(pos + 4u)) << 32);
    const uint32_t z = g.ld32(pos + 8u);
    g.st32(obj + 0x1360u, static_cast<uint32_t>(xy));
    g.st32(obj + 0x1364u, static_cast<uint32_t>(xy >> 32));
    g.st32(obj + 0x1368u, z);
    setReg64(ctx, 8, xy);
    setReg(ctx, 9, z);
    call(rdram, ctx, runtime, 0x1AAB18u, {obj + 0x10u, obj + 0x1230u, pos, 0});
    setReg(ctx, 2, 1);
    g.st32(obj + 0x1334u, 1);
    retVoid(ctx);
}
