// 0x254CF0 AtomicGetWorldBoundingSphere254CF0(atomic) (RenderWare RpAtomicGetWorldBoundingSphere): brings an
// interpolated atomic (+0x4C bit 1) up to date first (0x254B80). When its frame (+4) is dirty (0x226140) or the
// sphere is (byte +3 bit 0), the world sphere (+0x2C centre, +0x38 radius) is made again from the local one (+0x1C,
// radius +0x28) through the frame's LTM (0x226528, 0x24EBA8 for the centre): the radius is scaled by the longest
// axis of a matrix not flagged orthonormal (+0xC & 3 == 3), and the dirty bit is cleared. Returns the world sphere.
#include "upper_fpu.h"
#include <cstring>
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x254CF0, AtomicGetWorldBoundingSphere254CF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t atomic = arg(ctx, 0);
    const uint32_t rwFrame = g.ld32(atomic + 4u), sphere = atomic + 0x2Cu;

    if (g.ld32(atomic + 0x4Cu) & 2u)
        call(rdram, ctx, runtime, 0x254B80u, {atomic});
    if (call(rdram, ctx, runtime, 0x226140u, {rwFrame}) == 0 && (g.ld8(atomic + 3u) & 1u) == 0)
        return ret(ctx, sphere);

    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {rwFrame});
    call(rdram, ctx, runtime, 0x24EBA8u, {sphere, atomic + 0x1Cu, ltm});
    float radius;
    if ((g.ld32(ltm + 0xCu) & 3u) == 3u)
        radius = g.ldf(atomic + 0x28u);
    else
    {
        auto lengthSquared = [&](uint32_t v)
        {
            return add_s(add_s(mul_s(g.ldf(v), g.ldf(v)), mul_s(g.ldf(v + 4u), g.ldf(v + 4u))), mul_s(g.ldf(v + 8u), g.ldf(v + 8u)));
        };
        const float right = lengthSquared(ltm), up = lengthSquared(ltm + 0x10u), at = lengthSquared(ltm + 0x20u);
        // the game's comparisons, kept as they are (NaNs fall through the same way)
        float longest;
        if (le_s(at, up) ? le_s(up, right) : le_s(at, right))
            longest = right;
        else
            longest = le_s(at, up) ? up : at;
        radius = mul_s(g.ldf(atomic + 0x28u), sqrt_s(longest));
    }
    g.stf(atomic + 0x38u, radius);
    ctx->f[0] = radius;
    g.st8(atomic + 3u, static_cast<uint8_t>(g.ld8(atomic + 3u) & 0xFEu));
    return ret(ctx, sphere);
}
