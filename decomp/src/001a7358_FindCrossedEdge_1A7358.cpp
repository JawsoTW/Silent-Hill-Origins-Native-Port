// 0x1A7358 FindCrossedEdge_1A7358(tri, seg, edgeOut, indexOut, mode): builds the floor triangle's three edges
// (A-B, B-C, C-A from the x/z pairs at +0x4/+0xC, +0x10/+0x18, +0x1C/+0x24) as 0x1C-byte records on the stack and
// tests each one against the moving segment: 0x1A5758 with the end point (seg +8) and the start point (seg), then
// 0x1A55D8 for the crossing. On a crossing (2 or 3) it stores the edge's neighbour id (+0x28 + i*2) and the edge
// number and returns 2. With no crossing it returns 1 when the end point is outside all three edges, else 0.
// The function list runs this entry on into the next functions; only this first function is written here.
// The corner words are copied as raw bits (lwc1 / swc1).
// Each record's +0x10 / +0x14 come from a temporary whose last 8 bytes are never set (stack leftovers).
// The temporaries as the copies leave them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7358, FindCrossedEdge_1A7358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), seg = arg(ctx, 1), edgeOut = arg(ctx, 2), indexOut = arg(ctx, 3);
    const uint32_t mode = static_cast<uint32_t>(reg64(ctx, 8));
    Frame f(ctx, 0x170);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x160u, 0x150u, 0x140u, 0x130u, 0x120u, 0x110u, 0x100u, 0xF0u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0xE0u), q[16]);
        g.st64(f.at(0xE8u), q[17]);
        g.st64(f.at(0xD0u), reg64(ctx, 31));
    }
    g.st32(f.at(0xC0u), indexOut);
    for (uint32_t k = 0; k < 3; ++k)
        g.st32(f.at(0x18u + k * 0x1Cu), 0);
    const uint32_t ax = g.ld32(tri + 0x4u), az = g.ld32(tri + 0xCu), bx = g.ld32(tri + 0x10u), bz = g.ld32(tri + 0x18u);
    const uint32_t cx = g.ld32(tri + 0x1Cu), cz = g.ld32(tri + 0x24u);
    const uint32_t spare0 = g.ld32(f.at(0x70u)), spare1 = g.ld32(f.at(0x74u));
    auto putEdge = [&](uint32_t e, uint32_t x0, uint32_t z0, uint32_t x1, uint32_t z1)
    {
        g.st32(e + 0x0u, x0); g.st32(e + 0x4u, z0); g.st32(e + 0x8u, x1); g.st32(e + 0xCu, z1);
        g.st32(e + 0x10u, spare0); g.st32(e + 0x14u, spare1); g.st32(e + 0x18u, 0);
    };
    putEdge(f.at(0x00u), ax, az, bx, bz);
    putEdge(f.at(0x1Cu), bx, bz, cx, cz);
    putEdge(f.at(0x38u), cx, cz, ax, az);
    const uint32_t temps[][2] = {{0x60u, cx}, {0x64u, cz}, {0x68u, ax}, {0x6Cu, az}, {0x78u, 0}, {0x80u, cx}, {0x84u, cz},
                                 {0x90u, ax}, {0x94u, az}, {0xA0u, bx}, {0xA4u, bz}, {0xB0u, cx}, {0xB4u, cz}};
    for (const auto &t : temps)
        g.st32(f.at(t[0]), t[1]);
    setReg64(ctx, 6, (static_cast<uint64_t>(az) << 32) | ax); // a2 keeps the last copied pair
    uint32_t outside = 0;
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t edge = f.at(i * 0x1Cu);
        ctx->f[12] = 0.0f;
        if (call(rdram, ctx, runtime, 0x1A5758u, {edge, seg + 8u}) == 2)
        {
            ++outside;
            continue;
        }
        ctx->f[12] = 0.0f;
        if (call(rdram, ctx, runtime, 0x1A5758u, {edge, seg}) == 1)
            continue;
        const uint32_t crossing = call(rdram, ctx, runtime, 0x1A55D8u, {seg, edge, mode});
        if (crossing - 2u < 2u)
        {
            g.st16(edgeOut, g.ld16(tri + 0x28u + i * 2u));
            g.st32(g.ld32(f.at(0xC0u)), i);
            ret(ctx, 2);
            return;
        }
    }
    ret(ctx, outside == 3 ? 1u : 0u);
}
