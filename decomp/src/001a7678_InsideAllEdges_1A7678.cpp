// 0x1A7678 InsideAllEdges_1A7678(tri, point): builds the triangle's three edges on the stack (28 bytes each: from
// (x, z) = (+4, +0xC), (+0x10, +0x18), (+0x1C, +0x24) to the next corner, then 8 bytes copied from an unset stack
// slot and a 0 word) and tests point against each with 0x1A5758(edge, point, f12 = 0). Returns 1 when none of the
// three tests returned 1, else 0.
// the corners as raw float bits (the game moves them with lwc1 / swc1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7678, InsideAllEdges_1A7678, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), point = arg(ctx, 1);
    Frame f(ctx, 0x120);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0xC0u), reg64(ctx, 31));
    }
    for (uint32_t k = 0; k < 3; ++k)
        g.st32(f.at(0x18u + k * 28u), 0);
    const uint32_t x0 = g.ld32(tri + 4u), z0 = g.ld32(tri + 0xCu), x1 = g.ld32(tri + 0x10u), z1 = g.ld32(tri + 0x18u);
    auto build = [&](uint32_t to, uint32_t from, uint32_t toCorner) // the game's copies through 0x60..0x78
    {
        g.st64(f.at(0x60u), g.ld64(f.at(from)));
        const uint64_t q = g.ld64(f.at(toCorner));
        g.st64(f.at(0x68u), q);
        g.st32(f.at(0x78u), 0);
        g.st64(f.at(to), g.ld64(f.at(0x60u)));
        g.st64(f.at(to + 8u), g.ld64(f.at(0x68u)));
        g.st64(f.at(to + 0x10u), g.ld64(f.at(0x70u)));
        return q;
    };
    g.st32(f.at(0x80u), x0);
    g.st32(f.at(0x84u), z0);
    g.st32(f.at(0x90u), x1);
    g.st32(f.at(0x94u), z1);
    build(0, 0x80u, 0x90u);
    const uint32_t z2 = g.ld32(tri + 0x24u), x2 = g.ld32(tri + 0x1Cu);
    g.st32(f.at(0x18u), g.ld32(f.at(0x78u)));
    g.st32(f.at(0xA0u), x1);
    g.st32(f.at(0xA4u), z1);
    g.st32(f.at(0xB0u), x2);
    g.st32(f.at(0xB4u), z2);
    build(0x1Cu, 0xA0u, 0xB0u);
    g.st32(f.at(0x80u), x2);
    g.st32(f.at(0x34u), g.ld32(f.at(0x78u)));
    g.st32(f.at(0x84u), z2);
    g.st32(f.at(0x90u), x0);
    g.st32(f.at(0x94u), z0);
    const uint64_t last = build(0x38u, 0x80u, 0x90u);
    g.st32(f.at(0x50u), g.ld32(f.at(0x78u)));
    setReg64(ctx, 6, last);
    int32_t misses = 0;
    for (uint32_t k = 0; k < 3; ++k)
    {
        ctx->f[12] = 0.0f;
        if (call(rdram, ctx, runtime, 0x1A5758u, {f.at(k * 28u), point}) != 1)
            ++misses;
    }
    ret(ctx, misses == 3 ? 1u : 0u);
}
