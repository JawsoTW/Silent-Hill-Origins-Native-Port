// 0x260018 SphereInFrustum(object, out): *out = 2 (outside); takes object's bounding sphere (0x254CF0) and tests
// it against the six planes (stride 0x14: normal, distance) of the current camera (RwEngineInstance +0, plugin
// offset *0x6B4170, planes at +0x60). The first plane whose signed distance is above -radius sets *out = 1 and
// stops. Returns 5 - that plane's index, or -1 when none did.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x260018, SphereInFrustum260018, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t out = arg(ctx, 1);
    g.st32(out, 2);
    const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u);
    const uint32_t camera = g.ld32(rw_engine::kGlobals) + g.ld32(0x6B4170u);
    uint32_t plane = camera + 0x60u;
    // plane 0 keeps the distance in f1 and -radius in f0; the later ones swap them, as the game's code does
    float f1 = mul_s(g.ldf(sphere), g.ldf(camera + 0x60u));
    float f5 = g.ldf(plane + 4u);
    float f4 = mul_s(g.ldf(sphere + 4u), f5);
    float f2 = g.ldf(plane + 8u);
    float f3 = mul_s(g.ldf(sphere + 8u), f2);
    f5 = g.ldf(plane + 0xCu);
    float f0 = neg_s(g.ldf(sphere + 0xCu));
    f1 = add_s(f1, f4);
    f1 = add_s(f1, f3);
    f1 = sub_s(f1, f5);
    bool inside = lt_s(f0, f1);
    int32_t left = 5;
    while (!inside) {
        --left;
        if (left == -1)
            break;
        plane += 0x14u;
        f1 = g.ldf(plane);
        f5 = g.ldf(plane + 4u);
        f0 = mul_s(g.ldf(sphere), f1);
        f4 = mul_s(g.ldf(sphere + 4u), f5);
        f2 = g.ldf(plane + 8u);
        f5 = g.ldf(plane + 0xCu);
        f3 = mul_s(g.ldf(sphere + 8u), f2);
        f1 = neg_s(g.ldf(sphere + 0xCu));
        f0 = add_s(f0, f4);
        f0 = add_s(f0, f3);
        f0 = sub_s(f0, f5);
        inside = lt_s(f1, f0);
    }
    ctx->f[0] = f0; ctx->f[1] = f1; ctx->f[2] = f2; ctx->f[3] = f3; ctx->f[4] = f4; ctx->f[5] = f5;
    if (inside)
        g.st32(out, 1);
    return ret(ctx, static_cast<uint32_t>(left));
}
