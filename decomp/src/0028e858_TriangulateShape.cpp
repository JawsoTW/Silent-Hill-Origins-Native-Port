// 0x28E858 TriangulateShape (x, count, arg): gets the shape's outline (0x28E5B0; none -> nothing), resets the vertex counter at 0x7068EC and
// hangs it (+8) with arg on the outline, triangulates it (0x28E3D8) and sets *count = vertices / 3. Then the ring of
// outline points (+4) goes back to its pool (0x7068E4) and the outline itself to 0x7068E8 (free hook at 0x7310E4), its
// buffer (+0x10) through 0x7310D4. Returns x
#include "decomp_d.h"

PS2X_DECOMP(0x28E858, TriangulateShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t x = arg(ctx, 0), count = arg(ctx, 1), userArg = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x28E5B0u);
    const uint32_t outline = static_cast<uint32_t>(reg64(ctx, 2));
    if (outline == 0)
    {
        ret(ctx, x);
        return;
    }
    const uint32_t counter = 0x7068ECu, poolHook = 0x7310E4u;
    g.st32(counter, 0);
    g.st32(outline + 8, counter);
    g.st32(counter + 4, userArg);
    jal(rdram, ctx, runtime, 0x28E3D8u, {outline});
    const int32_t vertices = static_cast<int32_t>(g.ld32(counter));
    const uint32_t ring = g.ld32(outline + 4);
    g.st32(outline, 0);
    g.st32(count, static_cast<uint32_t>(vertices / 3));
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
    const uint32_t buffer = g.ld32(outline + 0x10);
    if (buffer != 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {buffer});
    const uint32_t pool = g.ld32(0x7068E8u);
    g.st32(outline + 4, 0);
    g.st32(outline + 0x10, 0);
    g.st32(outline + 0xC, 0);
    setReg(ctx, 6, 0x7063B0);
    jal(rdram, ctx, runtime, g.ld32(poolHook), {pool, outline});
    ret(ctx, x);
}
