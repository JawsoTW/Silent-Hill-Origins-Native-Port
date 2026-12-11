// 0x28E5B0 CreatePolygonFromPoints(source): source = {points, count} or {array, -1} (then 0x24A4A8 / 0x24A530 give
// them); the points are 0x18 bytes with {x, y} at +4, and the last one repeats the first, so count - 1 are used.
// Makes a polygon (pool *(0x7063B0 + 0x538), the free-list allocator at *(0x730FC8 + 0x118), flags 0x30190) with
// a 2D point array of (count - 1) * 8 bytes (*(0x730FC8 + 0x108)) and a ring of nodes {next, index} (pool
// *(0x7063B0 + 0x534)), one per point in order: +4 = the last node, +0xC = the count, +0x10 = the points.
// Returns the polygon (0 when it can't be allocated; without points when their array can't be).
// The node allocations are not checked (a failed one is written at address 0), as in the game.
// The game unrolls the loop by two; the values it leaves in a2 / a3 for the allocator are kept.
#include "ps2x_decomp.h"
#include <optional>

PS2X_DECOMP(0x28E5B0, CreatePolygonFromPoints, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kRw = 0x730FC8u, kPools = 0x7063B0u, kFlags = 0x30190u;
    const uint32_t source = arg(ctx, 0);

    const uint32_t data = g.ld32(source + 4u) != 0xFFFFFFFFu ? g.ld32(source)
                                                            : call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(source)});
    int32_t used;
    if (g.ld32(source + 4u) != 0xFFFFFFFFu)
        used = static_cast<int32_t>(g.ld32(source + 4u)) - 1;
    else
        used = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(source)})) - 1;

    setReg(ctx, 4, g.ld32(kPools + 0x538u));
    setReg(ctx, 5, kFlags);
    const uint32_t polygon = call(rdram, ctx, runtime, g.ld32(kRw + 0x118u));
    if (polygon == 0)
        return ret(ctx, 0);
    g.st32(polygon + 0x0u, 0);
    g.st32(polygon + 0x4u, 0);
    g.st32(polygon + 0x10u, 0);
    g.st32(polygon + 0xCu, 0);
    setReg(ctx, 4, static_cast<uint32_t>(used) * 8u);
    setReg(ctx, 5, kFlags);
    const uint32_t pointArray = call(rdram, ctx, runtime, g.ld32(kRw + 0x108u));
    g.st32(polygon + 0x10u, pointArray);
    if (pointArray == 0)
        return ret(ctx, polygon);

    // one node: allocated with the game's a2 / a3, set up, its point copied, appended after `last`
    uint32_t last = 0;
    auto addNode = [&](int32_t index, uint32_t from, std::optional<uint32_t> a2, std::optional<uint32_t> a3,
                       bool firstNode) {
        setReg(ctx, 4, g.ld32(kPools + 0x534u));
        setReg(ctx, 5, kFlags);
        if (a2)
            setReg(ctx, 6, *a2);
        if (a3)
            setReg(ctx, 7, *a3);
        const uint32_t node = call(rdram, ctx, runtime, g.ld32(kRw + 0x118u));
        if (node != 0)
        {
            g.st32(node + 0u, 0);
            g.st32(node + 4u, 0xFFFFFFFFu);
        }
        const uint32_t to = g.ld32(polygon + 0x10u) + static_cast<uint32_t>(index) * 8u;
        g.st32(node + 4u, static_cast<uint32_t>(index));
        uint64_t point = 0; // an unaligned 8-byte copy (ldl / ldr, sdl / sdr), left in a3 by the game
        for (uint32_t b = 0; b < 8; ++b)
            point |= static_cast<uint64_t>(g.ld8(from + b)) << (8 * b);
        for (uint32_t b = 0; b < 8; ++b)
            g.st8(to + b, static_cast<uint8_t>(point >> (8 * b)));
        if (firstNode)
            g.st32(node, node);
        else if (last == 0)
            g.st32(node, node);
        else
        {
            g.st32(node, g.ld32(last));
            g.st32(last, node);
        }
        last = node;
        return point;
    };

    int32_t index = 0;
    if (used > 0)
    {
        if (used & 1) // the odd first point, on its own
        {
            setReg64(ctx, 7, addNode(0, data + 4u, kPools, std::nullopt, true));
            index = 1;
        }
        for (; index < used; index += 2)
        {
            addNode(index, data + 4u + static_cast<uint32_t>(index) * 0x18u, std::nullopt, kRw, false);
            setReg64(ctx, 7, addNode(index + 1, data + 4u + static_cast<uint32_t>(index + 1) * 0x18u, kPools,
                                     std::nullopt, false));
        }
    }
    g.st32(polygon + 4u, last);
    g.st32(polygon + 0xCu, static_cast<uint32_t>(used));
    return ret(ctx, polygon);
}
