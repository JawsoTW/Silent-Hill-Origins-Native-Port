// 0x2B19A8 IsWorldLinkVisible (cam, world): 1 when world's flags (+8) have bit 4; 0 unless they have bit 8. Otherwise over its +0xC link entries
// (12 bytes at +0x10: object, joint ref): for each object with a point (0x2A9218 (object, 0, &point); point +0xC radius)
// the reach r = |joint position| + |joint +0x10| * (|ref +8| + radius) (the scale is 0 for a lone type-2 object whose |ref +8|
// is under half the radius) times cam +0; returns 1 for the first one where both half of (object method +0x24's answer +
// 2 * its +0x4C) and radius * cam +0x1C are below that reach, else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B19A8, IsWorldLinkVisible, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const uint32_t cam = arg(ctx, 0), world = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const uint32_t flags = g.ld32(world + 8);
    if (flags & 4)
    {
        ret(ctx, 1);
        return;
    }
    if ((flags & 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t count = g.ld16(world + 0xC);
    const float half = fbits(0x3F000000u);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = g.ld32(world + 0x10) + i * 12;
        const uint32_t obj = g.ld32(entry), ref = g.ld32(entry + 4);
        jal(rdram, ctx, runtime, 0x2A9218u, {obj, 0, sp}); // the object's point (radius at +0xC)
        if (reg64(ctx, 2) == 0)
            continue;
        const auto joint = [&]() { return g.ld32(g.ld32(g.ld32(ref) + 0x10) + 8) + g.ld32(ref + 4) * 32; };
        jal(rdram, ctx, runtime, 0x24EAA0u, {joint()});
        const float place = ctx->f[0];
        jal(rdram, ctx, runtime, 0x24EAA0u, {joint() + 0x10});
        const float scale = ctx->f[0];
        jal(rdram, ctx, runtime, 0x24EAA0u, {ref + 8});
        const float offset = ctx->f[0];
        float f0;
        if (count == 1 && g.ld16(g.ld32(obj + 0x5C)) == 2 && lt_s(offset, mul_s(ld(sp + 0xC), half)))
            f0 = mul_s(scale, 0.0f);
        else
            f0 = mul_s(scale, add_s(offset, ld(sp + 0xC)));
        const uint32_t method = g.ld32(g.ld32(obj + 0x5C) + 0x24);
        const float reach = mul_s(ld(cam), add_s(place, f0));
        setReg(ctx, 4, obj);
        jal(rdram, ctx, runtime, method);
        const float size = ld(obj + 0x4C), far = mul_s(ld(sp + 0xC), ld(cam + 0x1C));
        ctx->f[0] = add_s(ctx->f[0], add_s(size, size));
        if (lt_s(mul_s(ctx->f[0], half), reach) && lt_s(far, reach))
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
