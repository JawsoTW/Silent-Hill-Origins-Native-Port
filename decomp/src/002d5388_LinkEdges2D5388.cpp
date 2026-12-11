// 0x2D5388 LinkEdges2D5388 (table, mesh): for each of the mesh's +4 0x28-byte parts (+0x10; skipped when +0x18 bits 0-1 are set), walks its
// edges (+4, next +0xDC) and looks each one up in the hash table (+0 buckets, +4 a power of two; key = k1 * 0x3FFD + k2,
// where a u16 vertex key +0xB8 / +0xC0 counts as the owner's +0x20 index * 32 + key, or key + 0x1FFFE0 for 0xFFFF). Of
// the bucket's entries (+4 / +0xC keys, next +0x24) matching the two keys in either order, the one whose normal +0x14
// lies furthest along the edge's +0 vector (above the float at 0x6B3B78) gives its +0x20 to the edge's +0xD0 (else 0).
// Returns table
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D5388, LinkEdges2D5388, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), mesh = arg(ctx, 1);
    float *const f = ctx->f;
    const uint32_t parts = g.ld32(mesh + 4);
    if (parts == 0)
    {
        ret(ctx, table);
        return;
    }
    const uint32_t part0 = g.ld32(mesh + 0x10);
    const float floor = g.ldf(0x6B3B78u);
    auto key = [&](uint32_t edge, uint32_t at, uint32_t owner) {
        const uint32_t k = g.ld16(edge + at);
        return k == 0xFFFF ? k + 0x1FFFE0u : (g.ld16(g.ld32(edge + owner) + 0x20) << 5) + k;
    };
    for (uint32_t i = 0; i < parts; ++i)
    {
        const uint32_t part = part0 + 0x28 * i;
        if (g.ld32(part + 0x18) & 3)
            continue;
        for (uint32_t edge = g.ld32(part + 4); edge != 0; edge = g.ld32(edge + 0xDC))
        {
            float best = floor;
            g.st32(edge + 0xD0, 0);
            const uint32_t k1 = key(edge, 0xB8, 0xB4), k2 = key(edge, 0xC0, 0xBC);
            const uint32_t bucket = g.ld32(table) + (((k1 * 0x3FFD + k2) & (g.ld32(table + 4) - 1)) << 2);
            for (uint32_t e = g.ld32(bucket); e != 0; e = g.ld32(e + 0x24))
            {
                const uint32_t a = g.ld16(e + 4), b = g.ld16(e + 0xC);
                const uint32_t n1 = g.ld16(edge + 0xB8), n2 = g.ld16(edge + 0xC0);
                if (!((a == n1 && b == n2) || (a == n2 && b == n1)))
                    continue;
                const float x = mul_s(g.ldf(edge + 0), g.ldf(e + 0x14)), y = mul_s(g.ldf(edge + 4), g.ldf(e + 0x18));
                f[0] = g.ldf(e + 0x1C);
                const float along = add_s(add_s(x, y), mul_s(g.ldf(edge + 8), f[0]));
                if (lt_s(best, along))
                {
                    f[0] = g.ldf(e + 0x20);
                    g.stf(edge + 0xD0, f[0]);
                    best = along;
                }
            }
        }
    }
    ret(ctx, table);
}
