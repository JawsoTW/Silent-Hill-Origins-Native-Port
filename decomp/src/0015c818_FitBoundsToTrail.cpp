// 0x15C818 FitBoundsToTrail(obj): the bounding box of the obj->+0x30 points (0xC bytes) of every frame in
// the trail ring obj->+0x20 (frames of 0x14 bytes at +0, count +8, size +0xC, start +0x18; read newest first);
// when bit 2 of (obj->+0x3C)->+0x4C is set 0x254B80 is called first; the box centre goes to model +0x1C and the
// length of its half size (0x24EAA0) to +0x28, and bit 1 of the model's byte +3 is set; returns that byte
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x15C818, FitBoundsToTrail, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10), pt = frame.at(0x20);
    // the frame for step i: the ring is read from its newest entry back, clamped to the frames there are
    auto frameAt = [&](uint32_t ring, int32_t i) {
        const int32_t count = static_cast<int32_t>(g.ld32(ring + 8)), size = static_cast<int32_t>(g.ld32(ring + 0xC));
        const int32_t idx = i < count ? i : count - 1;
        int32_t pos = size < idx + 1 ? (size - 1) - (idx - static_cast<int32_t>(g.ld32(ring + 0x18))) : (size - 1) - idx;
        if (!(pos < static_cast<int32_t>(g.ld32(ring + 8))))
            pos = 0;
        return g.ld32(ring) + static_cast<uint32_t>(pos) * 0x14;
    };
    const uint32_t ring = g.ld32(obj + 0x20);
    const int32_t frames = static_cast<int32_t>(g.ld32(ring + 8));
    const uint32_t points = g.ld8(obj + 0x30);
    {
        const uint32_t first = g.ld32(frameAt(ring, 0));
        g.stu64(lo, g.ldu64(first));
        g.st32(lo + 8, g.ld32(first + 8));
        g.stu64(hi, g.ldu64(lo));
        g.st32(hi + 8, g.ld32(lo + 8));
    }
    for (int32_t i = 0; i < frames; ++i)
    {
        const uint32_t entry = frameAt(g.ld32(obj + 0x20), i);
        for (uint32_t k = 0; k < points; ++k)
        {
            const uint32_t p = g.ld32(entry) + k * 0xC;
            g.stu64(pt, g.ldu64(p));
            g.st32(pt + 8, g.ld32(p + 8));
            for (uint32_t c = 0; c < 12; c += 4)
                if (setCC(ctx, FPU_C_LT_S(g.ldf(pt + c), g.ldf(lo + c))))
                    g.stf(lo + c, g.ldf(pt + c));
            for (uint32_t c = 0; c < 12; c += 4)
                if (setCC(ctx, FPU_C_LT_S(g.ldf(hi + c), g.ldf(pt + c))))
                    g.stf(hi + c, g.ldf(pt + c));
        }
    }
    const uint32_t model0 = g.ld32(obj + 0x3C);
    if ((g.ld32(model0 + 0x4C) & 2) != 0)
        call(rdram, ctx, runtime, 0x254B80u, {model0});
    const float half = 0.5f;
    const uint32_t model = g.ld32(obj + 0x3C);
    const uint32_t centre = model + 0x1C;
    g.stf(centre + 0, FPU_MUL_S(FPU_ADD_S(g.ldf(lo + 0), g.ldf(hi + 0)), half));
    g.stf(centre + 4, FPU_MUL_S(FPU_ADD_S(g.ldf(lo + 4), g.ldf(hi + 4)), half));
    g.stf(centre + 8, FPU_MUL_S(FPU_ADD_S(g.ldf(lo + 8), g.ldf(hi + 8)), half));
    for (uint32_t c = 0; c < 12; c += 4)
        g.stf(lo + c, FPU_SUB_S(g.ldf(hi + c), g.ldf(centre + c)));
    call(rdram, ctx, runtime, 0x24EAA0u, {lo});
    g.stf(centre + 0xC, ctx->f[0]);
    const uint32_t m = g.ld32(obj + 0x3C);
    const uint8_t flags = static_cast<uint8_t>(g.ld8(m + 3) | 1);
    g.st8(m + 3, flags);
    ret(ctx, flags);
}
