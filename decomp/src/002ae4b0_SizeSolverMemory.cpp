// 0x2AE4B0 SizeSolverMemory (solver): adds up the bytes the physics solver needs: the workspace (0x2AE2C0) plus every array, each rounded up to
// 16 and stored in its own size field (+0x40 bodies*4, +0x6C joints*0x14, +0x68, +0x4C, +0x70, +0x78, +0x5C, +0x58 from
// the counts at +8/+0xC/+0x10/+0x1C/+0x20/+0x3C) and the parts sized by their own functions (+0x64, +0x74, +0x50, +0x60,
// +0x44/+0x48). Flags at +0 bits 1/2/3/4/5/6 skip parts. Returns the total
#include "decomp_d.h"

PS2X_DECOMP(0x2AE4B0, SizeSolverMemory, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t s = arg(ctx, 0);
    const auto align16 = [](uint32_t n) { return (n + 15) & 0xFFFFFFF0u; };
    uint32_t total = jal(rdram, ctx, runtime, 0x2AE2C0u);
    const uint32_t bodies = align16(g.ld32(s + 0x10) * 4), joints = align16(g.ld32(s + 0x1C) * 0x14);
    const uint32_t flags0 = g.ld32(s);
    g.st32(s + 0x40, bodies);
    total += bodies + joints;
    g.st32(s + 0x6C, joints);
    if ((flags0 & 2) == 0)
    {
        const uint32_t n = jal(rdram, ctx, runtime, 0x2C0328u, {s, 0});
        g.st32(s + 0x64, n);
        total += n;
    }
    const uint32_t nBodies = g.ld32(s + 0x10), nC = g.ld32(s + 0xC), nShapes = g.ld32(s + 0x20);
    const uint32_t bodyArrays = align16(nBodies * 4) + align16(nC * 4) + align16(nBodies * 0x28);
    const uint32_t shapeRecords = align16(nShapes * 0xE0);
    const uint32_t flags1 = g.ld32(s);
    total += bodyArrays;
    g.st32(s + 0x68, bodyArrays);
    total += shapeRecords;
    g.st32(s + 0x4C, shapeRecords);
    if ((flags1 & 0x20) == 0)
    {
        const uint32_t n = align16(nShapes * 16) + align16(nShapes * 4);
        g.st32(s + 0x54, n);
        total += n;
    }
    const uint32_t cWords = align16(g.ld32(s + 0xC) * 4);
    total += cWords;
    g.st32(s + 0x70, cWords);
    setReg(ctx, 5, shapeRecords); // a1 / a2 still hold these
    setReg(ctx, 6, nShapes);
    uint32_t n = jal(rdram, ctx, runtime, 0x2D5570u, {g.ld32(s + 0x20)});
    const uint32_t flags2 = g.ld32(s);
    total += n;
    g.st32(s + 0x74, n);
    if ((flags2 & 8) == 0)
    {
        n = jal(rdram, ctx, runtime, 0x2C5130u, {s});
        g.st32(s + 0x50, n);
        total += n;
    }
    const uint32_t links = align16(g.ld32(s + 0x20) * 0x14);
    const uint32_t flags3 = g.ld32(s);
    total += links;
    g.st32(s + 0x78, links);
    if ((flags3 & 4) == 0)
    {
        const uint32_t m = g.ld32(s + 0x3C) + 1, n8 = g.ld32(s + 8);
        const uint32_t words = align16(m * 4), quads = align16(m * 16);
        const uint32_t v = words + align16(m * 12) + quads + align16(m * 32) + words + align16(n8 * 2);
        setReg(ctx, 5, quads);
        setReg(ctx, 6, words);
        g.st32(s + 0x5C, v);
        total += v;
    }
    if ((g.ld32(s) & 1) == 0)
    {
        n = jal(rdram, ctx, runtime, 0x2C4938u, {s});
        g.st32(s + 0x60, n);
        total += n;
    }
    if ((g.ld32(s) & 0x10) == 0)
    {
        g.st32(s + 0x44, jal(rdram, ctx, runtime, 0x2C0748u, {s}));
        n = jal(rdram, ctx, runtime, 0x2C0368u, {s});
        const uint32_t a = g.ld32(s + 0x44);
        g.st32(s + 0x48, n);
        total += a + n;
    }
    if ((g.ld32(s) & 0x40) == 0)
    {
        const uint32_t v = align16(g.ld32(s + 0x20) * 64);
        g.st32(s + 0x58, v);
        total += v;
    }
    ret(ctx, total);
}
