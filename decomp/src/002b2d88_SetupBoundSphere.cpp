// 0x2B2D88 SetupBoundSphere (obj, keepAxes, size f12): measures [obj] with 0x2A9380 (into a 0x20-byte box and a centre on the stack; f0 its
// extent e). A negative size means -size * e. obj +0x10 = size, +4 = the centre; with keepAxes the box's axes (scaled by size
// when it is above FLT_MIN) go to +0x14 / +0x20 and flag 2 of +0x48 is set; else +0x30 = size * the largest of the box's three
// extents (when size > FLT_MIN) and flag 2 is cleared. Returns size / e (f0), or [0x6B3A58] when e is below FLT_MIN
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B2D88, SetupBoundSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = frame.at(0);
    const uint32_t obj = arg(ctx, 0), keepAxes = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    float size = ctx->f[12];
    jal(rdram, ctx, runtime, 0x2A9380u, {g.ld32(obj), sp, sp + 0x20});
    const float extent = ctx->f[0];
    if (lt_s(size, 0.0f))
        size = mul_s(neg_s(size), extent);
    st(obj + 0x10, size);
    for (uint32_t i = 0; i < 12; i += 4)
        g.st32(obj + 4 + i, g.ld32(sp + 0x20 + i));
    uint64_t v0 = g.ldu64(sp + 0x20); // v0 is left as the last word the copies went through
    const float kMin = fbits(0x00800000u); // FLT_MIN
    if (keepAxes != 0)
    {
        if (lt_s(kMin, size))
            for (uint32_t i = 0; i < 12; i += 4)
                st(sp + i, mul_s(ld(sp + i), size));
        for (uint32_t i = 0; i < 12; i += 4)
            g.st32(obj + 0x14 + i, g.ld32(sp + i));
        for (uint32_t i = 0; i < 16; i += 4)
            g.st32(obj + 0x20 + i, g.ld32(sp + 0xC + i));
        g.st32(obj + 0x48, g.ld32(obj + 0x48) | 2);
        v0 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(obj + 0x48))));
    }
    else if (lt_s(kMin, size))
    {
        const float ex = ld(sp), ey = ld(sp + 4), ez = ld(sp + 8);
        const float largest = lt_s(ex, ey) ? max_s(ez, ey) : max_s(ex, ez);
        st(obj + 0x30, mul_s(largest, size));
        g.st32(obj + 0x48, g.ld32(obj + 0x48) & 0xFFFFFFFDu);
        v0 = 0xFFFFFFFFFFFFFFFDull;
    }
    if (le_s(kMin, extent))
        ctx->f[0] = div_s(size, extent);
    else
    {
        ctx->f[0] = ld(0x6B3A58u);
        v0 = 0x6B0000u;
    }
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
