// 0x2AB048 CollectGridTriangles (owner, box, pool): adds the triangles of owner's grid (the object at owner + the offset at gp-0x7828;
// none -> nothing) that overlap box (min +0, max +0x10) to the contact pool, as 0x4C-byte records like 0x2AB738's:
// 0x3094E0 starts a cell walk on a stack iterator, 0x3092F8 hands out runs (first, count) of triangle slots, each
// mapped through the grid's u16 remap table (+0x24) when there is one; triangles are 8 bytes of u16 corner indices
// (owner+4) into 12-byte vertices (owner+8). Stops when the pool is full. Returns owner
#include "decomp_d.h"

PS2X_DECOMP(0x2AB048, CollectGridTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x200);
    const uint32_t owner = arg(ctx, 0), box = arg(ctx, 1), pool = arg(ctx, 2);
    const uint32_t grid = g.ld32(owner + g.ld32(0x6BB070u - 0x7828u));
    const uint32_t tris = g.ld32(owner + 4), verts = g.ld32(owner + 8);
    if (grid == 0)
    {
        ret(ctx, owner);
        return;
    }
    const uint32_t remap = g.ld32(grid + 0x24);
    const uint32_t sp = frame.at(0), walk = sp + 0x20, end = sp + 0x5C;
    const uint32_t runFirst = sp + 0x170, runCount = sp + 0x172;
    {
        const uint64_t hi = g.ldu64(box + 0x10);
        const uint32_t hiZ = g.ld32(box + 0x18);
        g.stu64(sp + 0xC, hi);
        g.st32(sp + 0x14, hiZ);
        const uint64_t lo = g.ldu64(box);
        const uint32_t loZ = g.ld32(box + 8);
        g.stu64(sp, lo);
        g.st32(sp + 8, loZ);
        setReg64(ctx, 9, lo);
        setReg(ctx, 10, loZ);
        jal(rdram, ctx, runtime, 0x3094E0u, {walk, grid, sp, sp});
    }
    const auto room = [&]() { return g.ld32(pool + 4) < g.ld32(pool + 8); };
    while (end < g.ld32(sp + 0x164) && room())
    {
        jal(rdram, ctx, runtime, 0x3092F8u, {walk, runFirst, runCount, sp + 0x174});
        for (uint32_t slot = g.ld16(runFirst); static_cast<int32_t>(slot) < static_cast<int32_t>(g.ld16(runFirst) + g.ld16(runCount)) && room(); slot = (slot + 1) & 0xFFFF)
        {
            const uint32_t id = remap != 0 ? g.ld16(remap + slot * 2) : slot;
            const uint32_t n = g.ld32(pool + 4);
            const uint32_t tri = tris + id * 8;
            const uint32_t rec = g.ld32(pool) + n * 0x4C;
            g.st32(pool + 4, n + 1);
            for (uint32_t k = 0; k < 3; ++k)
            {
                const uint32_t v = verts + g.ld16(tri + k * 2) * 12;
                const uint64_t xy = g.ldu64(v);
                const uint32_t z = g.ld32(v + 8);
                g.stu64(rec + k * 0x10, xy);
                g.st32(rec + k * 0x10 + 8, z);
            }
            g.st32(rec + 0x40, owner);
            const uint32_t materials = g.ld32(pool + 0x10);
            g.st32(rec + 0x44, id);
            g.st32(rec + 0x48, materials != 0 ? (g.ld32(g.ld32(materials) + ((id >> 3) & 0xFFFF) * 4) >> ((id & 7) * 4)) & 0xF : 0xF);
        }
    }
    ret(ctx, owner);
}
