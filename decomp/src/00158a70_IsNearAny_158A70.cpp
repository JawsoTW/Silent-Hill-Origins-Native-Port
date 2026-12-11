// 0x158A70 IsNearAny_158A70(obj, pos): returns 1 when pos is inside one of the spheres of obj (count from
// GetField4_1590C8 (0x1590C8)(obj->+4), 0x20-byte entries at obj->+8: radius² +0, weight +4, centre +0x10) that has a
// weight above 0; else 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compares follow IEEE rules (NaN, Inf, denormals)
// where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x158A70, IsNearAny_158A70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    for (int32_t i = 0; i < static_cast<int32_t>(call(rdram, ctx, runtime, 0x1590C8u, {g.ld32(obj + 4)})); ++i)
    {
        const uint32_t sphere = g.ld32(obj + 8) + i * 0x20;
        ctx->f[0] = g.ldf(sphere + 4);
        if (!lt_s(0.0f, ctx->f[0]))
            continue;
        // the offset goes through the stack (+0x10, then copied to +0) as the game does
        const float dx = sub_s(g.ldf(sphere + 0x10), g.ldf(pos)), dy = sub_s(g.ldf(sphere + 0x14), g.ldf(pos + 4)),
                    dz = sub_s(g.ldf(sphere + 0x18), g.ldf(pos + 8));
        g.stf(frame.at(0x10), dx);
        g.stf(frame.at(0x14), dy);
        g.stf(frame.at(0x18), dz);
        g.st64(frame.at(0), g.ld64(frame.at(0x10)));
        g.st32(frame.at(8), g.ld32(frame.at(0x18)));
        ctx->f[2] = mul_s(dy, dy);
        ctx->f[1] = mul_s(dz, dz);
        ctx->f[3] = g.ldf(sphere);
        ctx->f[0] = add_s(add_s(mul_s(dx, dx), ctx->f[2]), ctx->f[1]);
        if (lt_s(ctx->f[0], ctx->f[3]))
            return ret(ctx, 1u);
    }
    ret(ctx, 0u);
}
