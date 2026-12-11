// 0x283380 PackSkinWeights(geometry): unless the geometry's flags (+8) have bit 24, packs each vertex's bone indices
// into its 4 skin weights (skin = 0x282E70(geometry); +0x14 indices, 4 bytes per vertex, +0x18 weights, 4 floats;
// geometry +0x14 = vertex count): the low 10 bits of a weight become (bone + 1) * 4, a 0 weight becomes 0 (the first
// weight is never checked). When skin +0x30 is set the bones go through the byte table at skin +0x38 first.
// skin +0x1C ... +0x28 count the vertices with 1 ... 4 weights in use. Returns the geometry.
// PS2RECOMP-QUIRK: c.eq.s follows IEEE rules here (upper_fpu.h): -0 equals 0, NaN never equals; the EE FPU has no NaN.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x283380, PackSkinWeights, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t geometry = arg(ctx, 0);
    if (g.ld32(geometry + 8u) & 0x01000000u)
        return ret(ctx, geometry);
    const uint32_t skin = call(rdram, ctx, runtime, 0x282E70u, {geometry});
    const uint32_t vertices = g.ld32(geometry + 0x14u);
    const bool remapped = g.ld32(skin + 0x30u) != 0;
    const uint32_t weights = g.ld32(skin + 0x18u), indices = g.ld32(skin + 0x14u);
    for (uint32_t o = 0x1Cu; o <= 0x28u; o += 4)
        g.st32(skin + o, 0);
    if (vertices == 0)
        return ret(ctx, geometry);

    constexpr uint32_t kKeep = 0xFFFFFC00u;
    const uint32_t firstRemap = g.ld32(skin + 0x38u);
    ctx->f[1] = 0.0f;
    for (uint32_t i = 0; i < vertices; ++i)
    {
        const uint32_t weight = weights + i * 16u, index = indices + i * 4u;
        // the bone of weight k (the table is read once for the first two, again for the others)
        auto bone = [&](uint32_t k) {
            const uint32_t b = g.ld8(index + k);
            if (!remapped)
                return b;
            return static_cast<uint32_t>(g.ld8((k < 2 ? firstRemap : g.ld32(skin + 0x38u)) + b));
        };
        uint32_t counter = skin + 0x1Cu; // moves on for every weight in use after the first
        ctx->f[0] = g.ldf(weight + 4u);
        g.st32(weight, (g.ld32(weight) & kKeep) | ((bone(0) + 1u) << 2));
        for (uint32_t k = 1; k < 4; ++k)
        {
            uint32_t packed = g.ld32(weight + 4u * k) & kKeep;
            if (eq_s(ctx->f[0], 0.0f))
                packed = 0;
            else
            {
                packed |= (bone(k) + 1u) << 2;
                counter += 4u;
            }
            if (k < 3)
                ctx->f[0] = g.ldf(weight + 4u * (k + 1));
            g.st32(weight + 4u * k, packed);
        }
        g.st32(counter, g.ld32(counter) + 1u);
    }
    return ret(ctx, geometry);
}
