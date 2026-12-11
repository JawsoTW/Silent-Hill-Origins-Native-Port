// 0x25FE80 UpdateMeshDirtyFlags25FE80(atomic, inst): rebuilds the instance key (+0x18) from the geometry
// (mesh-header short +6, geometry flag byte & 0x9F, geometry byte +0x18) and clears bit 0 of the instance flags
// (+0x14). With a cached copy (inst+0x10 -> +4, +0x18 in), a changed key sets 8 (format bytes differ) or 4,
// a geometry with locked lists (+0xC) sets 8 or 2 | count << 3, and a moved atomic (+0x4C bit 0, shorts
// +0x52/+0x50 against copy +0x28/+0x24) sets 4. Native geometry (flag 0x1000000) is left alone.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25FE80, UpdateMeshDirtyFlags25FE80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t atomic = arg(ctx, 0), inst = arg(ctx, 1);
    const uint32_t geom = g.ld32(atomic + 0x18u);
    const uint32_t native = g.ld32(geom + 8u) & 0x1000000u;
    if (native != 0)
        return ret(ctx, native);
    const uint32_t key = g.ld16(g.ld32(inst + 0xCu) + 6u) | ((g.ld8(geom + 8u) & 0x9Fu) << 16) |
                         (static_cast<uint32_t>(g.ld8(geom + 0x18u)) << 24);
    const uint32_t flags = g.ld32(inst + 0x14u) & 0xFFFFFFFEu;
    g.st32(inst + 0x18u, key);
    g.st32(inst + 0x14u, flags);
    const uint32_t cachedBase = g.ld32(g.ld32(inst + 0x10u) + 4u);
    if (cachedBase == 0)
        return ret(ctx, 0);
    const uint32_t cached = cachedBase + 0x18u;
    const uint32_t oldKey = g.ld32(cached + 0x10u);
    if (key != oldKey)
    {
        const bool formatChanged = ((key >> 16) & 0xFFu) != ((oldKey >> 16) & 0xFFu) || (key >> 24) != (oldKey >> 24);
        g.st32(inst + 0x14u, flags | (formatChanged ? 8u : 4u));
    }
    const uint32_t locked = g.ld16(geom + 0xCu);
    if (locked != 0)
    {
        if ((locked & 1u) != 0)
            g.st32(inst + 0x14u, g.ld32(inst + 0x14u) | 8u);
        else
        {
            uint32_t f = g.ld32(inst + 0x14u) | 2u;
            g.st32(inst + 0x14u, f);
            f |= static_cast<uint32_t>(g.ld16(geom + 0xCu)) << 3;
            g.st32(inst + 0x14u, f);
        }
    }
    const uint32_t moved = g.ld32(atomic + 0x4Cu) & 1u;
    if (moved == 0)
        return ret(ctx, 0);
    if (g.ld32(cached + 0x28u) != static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(atomic + 0x52u)))))
    {
        const uint32_t f = g.ld32(inst + 0x14u) | 4u;
        g.st32(inst + 0x14u, f);
        return ret(ctx, f);
    }
    const uint32_t y = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(atomic + 0x50u))));
    if (g.ld32(cached + 0x24u) == y)
        return ret(ctx, y);
    const uint32_t f = g.ld32(inst + 0x14u) | 4u;
    g.st32(inst + 0x14u, f);
    return ret(ctx, f);
}
