// 0x2D6500 UpdateGroupBounds2D6500 (group): recomputes the bounds of a group (see CreateGroup2D6758: +0 its 0x60-byte items, +4 their count).
// Sets flags +0x70 bits 2 and 3 (clears bit 1), joins the boxes of the items that have one (0x2A9CC0(item, 0, 1, box);
// the first is copied, the rest merged by 0x2B4168) into +0x10 / +0x20, and from that box makes a sphere (centre the
// box's +0x10 corner plus half the difference, radius half the largest difference). With no box, bit 2 is cleared. Then
// joins the items' spheres (0x2A9218(item, 0, sphere); merged by 0x2B4428) into that sphere and stores it at +0x30; with
// none, bit 3 is cleared. +0x40 = -1.0. The found count is not reset between the two passes, so a first sphere is merged
// with the box's (or, with no box, with stale stack); copied as the game does it
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D6500, UpdateGroupBounds2D6500, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0);
    float *const f = ctx->f;
    const Frame frame(ctx, 0xF0);
    // the boxes are copied as two Quads (lq / sq, which drop the low 4 address bits)
    const uint32_t box = frame.at(0), itemBox = frame.at(0x20), sphere = frame.at(0x40), itemSphere = frame.at(0x50), size = frame.at(0x60);
    g.st32(group + 0x70, (g.ld32(group + 0x70) | 0xC) & 0xFFFFFFFDu);
    uint32_t found = 0;
    uint32_t item = g.ld32(group + 0);
    for (uint32_t i = 0; i < g.ld32(group + 4); ++i, item += 0x60)
    {
        jal(rdram, ctx, runtime, 0x2A9CC0u, {item, 0, 1, itemBox});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1)
        {
            mpeg_mmi::sq(g, box + 0, mpeg_mmi::lq(g, itemBox + 0));
            mpeg_mmi::sq(g, box + 0x10, mpeg_mmi::lq(g, itemBox + 0x10));
        }
        else
            jal(rdram, ctx, runtime, 0x2B4168u, {box, box, itemBox});
    }
    if (found != 0)
    {
        mpeg_mmi::sq(g, group + 0x10, mpeg_mmi::lq(g, box + 0));
        mpeg_mmi::sq(g, group + 0x20, mpeg_mmi::lq(g, box + 0x10));
        const float dx = sub_s(g.ldf(box + 0), g.ldf(box + 0x10));
        const float dy = sub_s(g.ldf(box + 4), g.ldf(box + 0x14));
        const float dz = sub_s(g.ldf(box + 8), g.ldf(box + 0x18));
        g.stf(size + 0, dx);
        g.stf(size + 4, dy);
        g.stf(size + 8, dz);
        const float half = 0.5f;
        g.stf(sphere + 0, add_s(g.ldf(box + 0x10), mul_s(dx, half)));
        g.stf(sphere + 4, add_s(g.ldf(box + 0x14), mul_s(dy, half)));
        g.stf(sphere + 8, add_s(g.ldf(box + 0x18), mul_s(dz, half)));
        g.stf(sphere + 0xC, mul_s(max_s(dx, max_s(dy, dz)), half));
    }
    else
        g.st32(group + 0x70, g.ld32(group + 0x70) & 0xFFFFFFFBu);
    item = g.ld32(group + 0);
    for (uint32_t i = 0; i < g.ld32(group + 4); ++i, item += 0x60)
    {
        jal(rdram, ctx, runtime, 0x2A9218u, {item, 0, itemSphere});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1) // only when no item had a box
            for (uint32_t o = 0; o < 0x10; o += 4)
                g.st32(sphere + o, g.ld32(itemSphere + o));
        else
            jal(rdram, ctx, runtime, 0x2B4428u, {sphere, sphere, itemSphere});
    }
    if (found != 0)
    {
        for (uint32_t o = 0; o < 0x10; o += 4)
            g.st32(group + 0x30 + o, g.ld32(sphere + o));
        setReg64(ctx, 2, g.ld64(sphere + 0)); // left in v0 by the game's ldl / ldr copy
    }
    else
    {
        g.st32(group + 0x70, g.ld32(group + 0x70) & 0xFFFFFFF7u);
        setReg(ctx, 2, 0xFFFFFFF7u);
    }
    f[0] = -1.0f;
    g.stf(group + 0x40, f[0]);
    retVoid(ctx);
}
