// 0x25B3D8 BuildSortedMesh(geometry): builds a mesh from the geometry's triangles (+4 the count, +8 the array of 0x14-
// byte triangles: indices +0 / +2 / +4, the material +8). A table of pointers to them (from the allocator at
// 0x7310D0, hint 0x10502) is sorted with qsort 0x315650(table, count, 4, CompareDrawItems 0x259070); the materials in
// a row are counted, and the mesh (0x2586E8(materials * 0xC + count * 6 + 0x10)) gets +0 = 0, the half +4 = the
// material count, +6 = the half at (word 0x6B41A8) + 0x730FC8 (which then goes up by one), +8 = count * 3, +0xC = 0,
// one {indices, count, material} entry per material at +0x10 and the indices after them (+0x10 points there). Then
// 0x258BC0(mesh, ReorderTriangles 0x2591C8, 0) and the table is freed (0x7310D4).
// Returns the mesh, or 0 when either block is missing (error 0x80000013 with the size: 0x24A120, then 0x24A068 with
// {2, that} on the frame; a missing mesh frees the table first). 0x80-byte frame: the error +0, ra +0x10, s5..s0
// +0x20..+0x70. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B3D8, BuildSortedMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t geoReg = reg64(ctx, 4);
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t geo = static_cast<uint32_t>(geoReg), heap = 0x730FC8u;
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 6; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    const auto fail = [&](uint32_t size) {
        g.st32(sp, 2);
        setReg(ctx, 4, 0x80000013u);
        setReg(ctx, 5, size);
        call(rdram, ctx, runtime, 0x24A120u);
        g.st32(sp + 4u, reg(ctx, 2));
        setReg64(ctx, 4, reg64(ctx, 29));
        call(rdram, ctx, runtime, 0x24A068u);
        finish(0);
    };
    setReg(ctx, 4, g.ld32(geo + 4u) << 2);
    setReg(ctx, 5, 0x10502u);
    call(rdram, ctx, runtime, g.ld32(heap + 0x108u));
    const uint32_t table = reg(ctx, 2);
    if (table == 0)
        return fail(g.ld32(geo + 4u) << 2);
    uint32_t i = 0;
    for (; i < g.ld32(geo + 4u); ++i)
        g.st32(table + i * 4u, g.ld32(geo + 8u) + i * 0x14u);
    setReg(ctx, 4, table);
    setReg(ctx, 5, g.ld32(geo + 4u));
    setReg(ctx, 6, 4);
    setReg(ctx, 7, 0x259070u);
    setReg(ctx, 8, i);
    call(rdram, ctx, runtime, 0x315650u);
    const uint32_t count = g.ld32(geo + 4u);
    uint32_t materials = 1;
    if (count >= 2u)
    {
        uint32_t material = g.ld32(g.ld32(table) + 8u), k = 1;
        for (; k < count; ++k)
        {
            const uint32_t m = g.ld32(g.ld32(table + k * 4u) + 8u);
            if (m != material)
            {
                material = m;
                ++materials;
            }
        }
        setReg(ctx, 5, material);
        setReg(ctx, 8, k);
    }
    setReg(ctx, 6, materials);
    const uint32_t entriesBytes = materials * 0xCu;
    const uint32_t size = entriesBytes + (g.ld32(geo + 4u) * 6u + 0x10u);
    setReg(ctx, 4, size);
    call(rdram, ctx, runtime, 0x2586E8u);
    const uint64_t meshReg = reg64(ctx, 2);
    const uint32_t mesh = static_cast<uint32_t>(meshReg);
    const auto release = [&]() {
        setReg(ctx, 4, table);
        call(rdram, ctx, runtime, g.ld32(heap + 0x10Cu));
    };
    if (mesh == 0)
    {
        release();
        return fail(size);
    }
    g.st32(mesh, 0);
    g.st16(mesh + 4u, 1);
    uint32_t entry = mesh + 0x10u, out = entry + entriesBytes, at = table;
    const uint32_t counter = g.ld32(0x6B41A8u) + heap;
    const uint32_t serial = g.ld16(counter);
    g.st32(mesh + 0xCu, 0);
    g.st16(mesh + 6u, serial);
    g.st32(mesh + 8u, g.ld32(geo + 4u) * 3u);
    {
        const uint32_t c = g.ld32(0x6B41A8u) + heap;
        g.st16(c, g.ld16(c) + 1u);
    }
    g.st32(entry + 4u, 0);
    g.st32(entry + 8u, g.ld32(g.ld32(table) + 8u));
    g.st32(mesh + 0x10u, out);
    uint32_t done = 0;
    do
    {
        if (g.ld32(g.ld32(at) + 8u) != g.ld32(entry + 8u))
        {
            entry += 0xCu;
            g.st32(entry + 4u, 0);
            const uint32_t m = g.ld32(g.ld32(at) + 8u);
            g.st32(entry, out);
            g.st32(entry + 8u, m);
            g.st16(mesh + 4u, g.ld16(mesh + 4u) + 1u);
        }
        ++done;
        for (uint32_t k = 0; k < 3u; ++k)
        {
            g.st16(out, g.ld16(g.ld32(at) + k * 2u));
            out += 2u;
        }
        at += 4u;
        g.st32(entry + 4u, g.ld32(entry + 4u) + 3u);
    } while (done < g.ld32(geo + 4u));
    setReg64(ctx, 4, meshReg);
    setReg(ctx, 5, 0x2591C8u);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, entry);
    setReg(ctx, 8, done);
    setReg(ctx, 9, at);
    call(rdram, ctx, runtime, 0x258BC0u);
    release();
    finish(meshReg);
}
