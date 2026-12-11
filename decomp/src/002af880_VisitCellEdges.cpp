// 0x2AF880 VisitCellEdges (vis, cell): walks the edge links of cell (list [world +0x20] at the cell's +0x20 index, world = cell +0x24; link
// +0 edge, +4 next). The cell on an edge's other side (+0x50 / +0x58 unless their +0x54 / +0x5C is 0xFFFF; when neither side
// is cell the last one found stays, at first the caller's s1) is visited with 0x2AF730(vis, other) after the edge is added
// to vis's list (+0xB4 words, +0xB8 count, +0xBC room) when it is open (bit index in its world's +0x64 mask), there is room,
// the visit budget +0x78 < +0x7C allows and the bit is not yet set in this world's +0x74 mask; a closed or missing other
// side only adds the edge when there is room
#include "decomp_d.h"

PS2X_DECOMP(0x2AF880, VisitCellEdges, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t vis = arg(ctx, 0), cell = arg(ctx, 1);
    const uint32_t world = g.ld32(cell + 0x24);
    const uint32_t lists = g.ld32(world + 0x20);
    if (lists == 0)
    {
        retVoid(ctx);
        return;
    }
    uint64_t other = reg64(ctx, 17); // the game keeps the other side in s1, which starts as the caller's
    // v0 is left as the last value the game's code put there (it returns nothing)
    const auto setV0 = [&](uint32_t v) { setReg64(ctx, 2, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v)))); };
    const auto add = [&](uint32_t edge) {
        const uint32_t count = g.ld32(vis + 0xB8);
        const bool room = count < g.ld32(vis + 0xBC);
        setV0(room);
        if (room)
        {
            const uint32_t list = g.ld32(vis + 0xB4);
            setV0(list);
            g.st32(list + count * 4, edge);
            g.st32(vis + 0xB8, count + 1);
        }
    };
    uint32_t link = g.ld32(lists + g.ld16(cell + 0x20) * 4);
    setV0(lists + g.ld16(cell + 0x20) * 4);
    for (; link != 0; link = g.ld32(link + 4))
    {
        const uint32_t edge = g.ld32(link);
        const uint32_t sideA = g.ld16(edge + 0x54) != 0xFFFF ? g.ld32(edge + 0x50) : 0;
        const uint32_t sideB = g.ld16(edge + 0x5C) != 0xFFFF ? g.ld32(edge + 0x58) : 0;
        setV0(sideB ^ cell);
        if (sideA == cell)
            other = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sideB)));
        else if (sideB == cell)
            other = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sideA)));
        const uint32_t o = static_cast<uint32_t>(other);
        const uint32_t oWorld = other != 0 ? g.ld32(o + 0x24) : 0;
        if (oWorld == 0)
        {
            add(edge);
            continue;
        }
        const uint32_t index = g.ld16(o + 0x20), word = (index >> 5) * 4, bit = 1u << (index & 31);
        if ((g.ld32(g.ld32(oWorld + 0x64) + word) & bit) == 0)
        {
            add(edge);
            continue;
        }
        const uint32_t count = g.ld32(vis + 0xB8);
        if (count >= g.ld32(vis + 0xBC) || g.ld32(vis + 0x78) >= g.ld32(vis + 0x7C))
        {
            setV0(0);
            continue;
        }
        const uint32_t seen = g.ld32(g.ld32(world + 0x74) + word) & bit;
        if (seen != 0)
        {
            setV0(g.ld32(world + 0x74) + word);
            continue;
        }
        g.st32(g.ld32(vis + 0xB4) + count * 4, edge);
        g.st32(vis + 0xB8, count + 1);
        setReg(ctx, 6, count + 1);
        setReg(ctx, 7, edge);
        jal(rdram, ctx, runtime, 0x2AF730u, {vis, o});
    }
    retVoid(ctx);
}
