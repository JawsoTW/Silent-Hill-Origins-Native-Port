// 0x1F18B8 BuildMesh_1F18B8(mesh, verts, &vertCount, indices, &indexCount): writes the points of the list +0x2720
// (next +0, position +4..+0xC) as 0x24-byte vertices (position, then colour 0xFFFFFFFF at +0xC) and numbers them
// (+0x18). For every polygon of the list +0x2718 (next +0, edge count +4, edges from +0xC; an edge has its two
// points at +4 / +8) it first turns each edge to follow the one before (swaps an edge's points when its end is
// not a point of the next edge), then writes a fan of triangles (u16 point numbers: first, k+2, k+1).
// vertCount = the points, indexCount = 3 * the sum of (edges - 2). The registers it leaves are mirrored.
// registers as the game leaves them
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F18B8, BuildMesh_1F18B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), countOut = arg(ctx, 2), indexOut = arg(ctx, 4);
    uint32_t verts = arg(ctx, 1), indices = arg(ctx, 3);
    Frame f(ctx, 0x10);
    uint32_t points = 0;
    for (uint32_t p = g.ld32(mesh + 0x2720u); p != 0; p = g.ld32(p))
        ++points;
    int32_t triangles = 0;
    uint32_t lastEdges = 0;
    for (uint32_t poly = g.ld32(mesh + 0x2718u); poly != 0; poly = g.ld32(poly))
    {
        lastEdges = g.ld32(poly + 4u);
        triangles += static_cast<int32_t>(lastEdges) - 2;
    }
    g.st32(countOut, points);
    g.st32(indexOut, static_cast<uint32_t>(triangles * 3));
    uint32_t v0 = 0, v1 = lastEdges, a0 = mesh, a2 = 0, t1 = 0, t2 = static_cast<uint32_t>(triangles);
    uint64_t t0 = 0;
    uint32_t number = 0;
    for (uint32_t p = g.ld32(mesh + 0x2720u); p != 0; p = g.ld32(p), ++number)
    {
        const uint32_t x = g.ld32(p + 4u), y = g.ld32(p + 8u), z = g.ld32(p + 0xCu);
        g.st32(f.at(0), x);
        g.st32(f.at(4u), y);
        g.st32(f.at(8u), z);
        g.st32(verts, x);
        g.st32(verts + 4u, y);
        g.st32(verts + 8u, z);
        g.st32(verts + 0xCu, 0xFFFFFFFFu); // colour: four 0xFF bytes
        g.st32(p + 0x18u, number);
        std::memcpy(&ctx->f[0], &z, 4);
        std::memcpy(&ctx->f[1], &y, 4);
        t1 = z;
        v1 = 0xFFu;
        verts += 0x24u;
    }
    if (number != 0)
        setReg(ctx, 5, verts + 0xCu);
    a2 = number;
    uint32_t a1 = 0;
    bool anyPoly = false;
    for (uint32_t poly = g.ld32(mesh + 0x2718u); poly != 0; poly = g.ld32(poly))
    {
        anyPoly = true;
        const uint32_t edges = poly + 0xCu;
        const int32_t n = static_cast<int32_t>(g.ld32(poly + 4u));
        a1 = static_cast<uint32_t>(n);
        v1 = a1;
        if (n >= 2)
        {
            for (int32_t i = 0; i < n; ++i)
            {
                const uint32_t at = edges + static_cast<uint32_t>(i) * 4u;
                const uint32_t edge = g.ld32(at);
                const uint32_t end = g.ld32(edge + 8u);
                const uint32_t next = g.ld32(edges + static_cast<uint32_t>((i + 1) % n) * 4u);
                if (end != g.ld32(next + 4u) && end != g.ld32(next + 8u))
                {
                    g.st32(edge + 8u, g.ld32(edge + 4u));
                    g.st32(g.ld32(at) + 4u, end);
                }
                a2 = end;
                a1 = g.ld32(poly + 4u);
                v1 = a1;
                a0 = static_cast<uint32_t>(i + 1);
                t2 = a0;
            }
        }
        v0 = a1 - 2u;
        t1 = 0;
        if (static_cast<int32_t>(v0) > 0)
        {
            uint32_t fan = poly + 0x14u;
            do
            {
                const auto pointNumber = [&](uint32_t edge) { return g.ld16(g.ld32(edge + 4u) + 0x18u); };
                ++t1;
                g.st16(indices, pointNumber(g.ld32(poly + 0xCu)));
                a0 = pointNumber(g.ld32(fan - 4u));
                g.st16(indices + 4u, static_cast<uint16_t>(a0));
                a1 = g.ld32(fan);
                fan += 4u;
                v1 = pointNumber(a1);
                g.st16(indices + 2u, static_cast<uint16_t>(v1));
                indices += 6u;
                v0 = static_cast<int32_t>(t1) < static_cast<int32_t>(g.ld32(poly + 4u) - 2u) ? 1u : 0u;
            } while (v0 != 0);
            a2 = fan;
        }
    }
    setReg(ctx, 4, a0);
    setReg(ctx, 6, a2);
    setReg(ctx, 7, indices);
    if (anyPoly)
        setReg(ctx, 5, a1);
    else
        setReg(ctx, 2, 0);
    setReg64(ctx, 8, t0);
    setReg(ctx, 9, t1);
    setReg(ctx, 10, t2);
    setReg(ctx, 11, points);
    setReg(ctx, 3, v1);
    ret(ctx, anyPoly ? v0 : 0u);
}
