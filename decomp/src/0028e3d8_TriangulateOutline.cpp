// 0x28E3D8 TriangulateOutline (outline): ear-clips a polygon outline (ring of points at +4, point count +0xC, output +8: {count, ids}):
// a triangle writes its three point ids (+4 of each point) to the output; otherwise an ear (0x28DEF8; none -> stop) is
// cut off along a diagonal (0x28E048, or the ring's third point) by 0x28E1A0 into a second outline, both halves are
// triangulated again, and the second one's points and itself go back to their pools (free hook 0x7310E4; its +0x10 is
// cleared first, so the buffer free never runs). Returns outline
#include "decomp_d.h"

PS2X_DECOMP(0x28E3D8, TriangulateOutline, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t outline = arg(ctx, 0);
    if (g.ld32(outline + 0xC) == 3)
    {
        const uint32_t out = g.ld32(outline + 8), p0 = g.ld32(outline + 4);
        const uint32_t ids = g.ld32(out + 4);
        const uint32_t id0 = g.ld32(p0 + 4), p1 = g.ld32(p0);
        g.st32(ids + g.ld32(out) * 4, id0);
        const uint32_t p2 = g.ld32(p1);
        uint32_t n = g.ld32(out) + 1;
        g.st32(out, n);
        g.st32(ids + n * 4, g.ld32(p1 + 4));
        n = g.ld32(out) + 1;
        g.st32(out, n);
        const uint32_t id2 = g.ld32(p2 + 4);
        g.st32(ids + n * 4, id2);
        g.st32(out, g.ld32(out) + 1);
        // the registers the game leaves (seen by a caller that recurses straight on)
        setReg(ctx, 4, id2);
        setReg(ctx, 5, out);
        setReg(ctx, 6, ids);
        setReg(ctx, 7, p1);
        setReg(ctx, 8, p2);
        ret(ctx, outline);
        return;
    }
    jal(rdram, ctx, runtime, 0x28DEF8u, {outline});
    const uint32_t ear = static_cast<uint32_t>(reg64(ctx, 2));
    if (ear == 0)
    {
        ret(ctx, outline);
        return;
    }
    jal(rdram, ctx, runtime, 0x28E048u, {outline});
    const uint32_t diagonal = static_cast<uint32_t>(reg64(ctx, 2));
    if (diagonal != 0)
        jal(rdram, ctx, runtime, 0x28E1A0u, {outline, ear, diagonal});
    else
    {
        const uint32_t ring = g.ld32(outline + 4);
        jal(rdram, ctx, runtime, 0x28E1A0u, {outline, ring, g.ld32(g.ld32(ring))});
    }
    const uint32_t half = static_cast<uint32_t>(reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x28E3D8u, {half});
    jal(rdram, ctx, runtime, 0x28E3D8u, {outline});
    g.st32(half + 0x10, 0); // stored even when there is no second half
    if (half == 0)
    {
        ret(ctx, outline);
        return;
    }
    const uint32_t poolHook = 0x7310E4u;
    const uint32_t ring = g.ld32(half + 4);
    g.st32(half, 0);
    if (ring != 0)
    {
        uint32_t point = ring;
        do
        {
            const uint32_t next = g.ld32(point);
            if (point != 0)
            {
                const uint32_t pool = g.ld32(0x7068E4u);
                g.st32(point, 0);
                g.st32(point + 4, 0xFFFFFFFFu);
                jal(rdram, ctx, runtime, g.ld32(poolHook), {pool, point});
            }
            point = next;
        } while (point != ring);
    }
    const uint32_t buffer = g.ld32(half + 0x10);
    if (buffer != 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {buffer});
    const uint32_t pool = g.ld32(0x7068E8u);
    g.st32(half + 4, 0);
    g.st32(half + 0x10, 0);
    g.st32(half + 0xC, 0);
    setReg(ctx, 6, 0x7063B0);
    jal(rdram, ctx, runtime, g.ld32(poolHook), {pool, half});
    ret(ctx, outline);
}
