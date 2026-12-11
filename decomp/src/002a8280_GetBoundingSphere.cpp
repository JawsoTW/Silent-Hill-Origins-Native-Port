// 0x2A8280 GetBoundingSphere (obj, out): out.xyz = 0, out.w = 0x24EAA0(the half sizes obj + 0x40 copied to a 0x40-byte stack frame)
// (their length) + obj->+0x4C; returns out, f0 = out.w
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8280, GetBoundingSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1), v = frame.at(0);
    const uint32_t x = g.ld32(obj + 0x40), y = g.ld32(obj + 0x44), z = g.ld32(obj + 0x48);
    g.st32(v + 0, x);
    g.st32(v + 8, z);
    g.st32(v + 4, y);
    g.stf(out + 0, 0.0f);
    g.stf(out + 8, 0.0f);
    g.stf(out + 4, 0.0f);
    ctx->f[0] = 0.0f;
    jal(rdram, ctx, runtime, 0x24EAA0u, {v});
    ctx->f[0] = add_s(ctx->f[0], g.ldf(obj + 0x4C));
    g.stf(out + 0xC, ctx->f[0]);
    ret(ctx, out);
}
