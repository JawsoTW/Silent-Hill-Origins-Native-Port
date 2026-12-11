// 0x252580 BuildLeafBounds(node, box): walks a split tree. An inner node (+0 >= 0) splits box at the plane value +4
// (0x252418(box, left, right) with f12 = the value, into two 0x18-byte boxes in the frame) and recurses into the
// children +8 (left) and +0xC (right). A leaf (+0 < 0) gets its data block at node + the word at 0x735620: the box
// corners at +0x1C / +0x28 (each axis put in order, the larger first, as c.lt.s picks), the leaf's extent from
// node+0x48 (+0x54.. to +0x40, +0x48.. to +0x34) and +0x4C = 0x252530(block+0x1C). Returns node.
// 0x70-byte frame: left box +0, right box +0x20, ra +0x40, s1 +0x50, s0 +0x60.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

static void buildLeafBounds(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t node64 = reg64(ctx, 4);
    const uint32_t node = static_cast<uint32_t>(node64);
    const uint32_t box = reg(ctx, 5);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t s0[2], s1[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    std::memcpy(s1, &ctx->r[17], sizeof s1);
    g.st64(f.at(0x50u), s1[0]);
    g.st64(f.at(0x58u), s1[1]);
    g.st64(f.at(0x60u), s0[0]);
    g.st64(f.at(0x68u), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x40u), ra);
    setReg64(ctx, 17, node64);
    const uint32_t type = g.ld32(node);
    setReg(ctx, 7, type);
    setReg64(ctx, 4, reg64(ctx, 5));
    if (static_cast<int32_t>(type) < 0)
    {
        // a leaf: its block, the box corners in order, the extent, and the value from 0x252530
        setReg(ctx, 3, 0x730000u);
        const uint32_t offset = g.ld32(0x735620u);
        setReg(ctx, 2, offset);
        const uint32_t blk = node + offset;
        const float hiX = g.ldf(box + 0xCu);
        g.stf(blk + 0x28u, hiX);
        g.stf(blk + 0x2Cu, g.ldf(box + 0x10u));
        g.stf(blk + 0x30u, g.ldf(box + 0x14u));
        const float loX = g.ldf(box);
        g.stf(blk + 0x1Cu, loX);
        const bool swapX = lt_s(loX, hiX);
        ctx->f[0] = g.ldf(box + 4u);
        g.stf(blk + 0x20u, ctx->f[0]);
        ctx->f[1] = g.ldf(box + 8u);
        g.stf(blk + 0x24u, ctx->f[1]);
        ctx->f[2] = loX;
        ctx->f[3] = hiX;
        if (swapX)
        {
            g.stf(blk + 0x1Cu, hiX);
            g.stf(blk + 0x28u, loX);
        }
        for (uint32_t axis = 4; axis <= 8; axis += 4) // y, then z
        {
            const float lo = g.ldf(blk + 0x1Cu + axis), hi = g.ldf(blk + 0x28u + axis);
            ctx->f[1] = lo;
            ctx->f[0] = hi;
            if (lt_s(lo, hi))
            {
                g.stf(blk + 0x1Cu + axis, hi);
                g.stf(blk + 0x28u + axis, lo);
            }
        }
        const uint32_t ext = node + 0x48u;
        setReg(ctx, 2, ext);
        g.stf(blk + 0x40u, g.ldf(ext + 0xCu));
        g.stf(blk + 0x44u, g.ldf(ext + 0x10u));
        ctx->f[0] = g.ldf(ext + 0x14u);
        g.stf(blk + 0x48u, ctx->f[0]);
        g.stf(blk + 0x34u, g.ldf(node + 0x48u));
        ctx->f[0] = g.ldf(ext + 4u);
        g.stf(blk + 0x38u, ctx->f[0]);
        ctx->f[1] = g.ldf(ext + 8u);
        g.stf(blk + 0x3Cu, ctx->f[1]);
        setReg(ctx, 16, blk);
        setReg(ctx, 4, blk + 0x1Cu);
        call(rdram, ctx, runtime, 0x252530u);
        g.stf(blk + 0x4Cu, ctx->f[0]);
    }
    else
    {
        // an inner node: split the box, then each side
        setReg(ctx, 16, sp + 0x20u);
        ctx->f[12] = g.ldf(node + 4u);
        setReg(ctx, 5, sp);
        setReg(ctx, 6, sp + 0x20u);
        call(rdram, ctx, runtime, 0x252418u);
        setReg(ctx, 4, g.ld32(node + 8u));
        setReg(ctx, 5, sp);
        setReg(ctx, 31, 0x25268Cu);
        buildLeafBounds(rdram, ctx, runtime);
        setReg(ctx, 4, g.ld32(node + 0xCu));
        setReg(ctx, 5, sp + 0x20u);
        setReg(ctx, 31, 0x252698u);
        buildLeafBounds(rdram, ctx, runtime);
    }
    setReg64(ctx, 2, node64);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    std::memcpy(&ctx->r[17], s1, sizeof s1);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}

PS2X_DECOMP(0x252580, BuildLeafBounds, ps2x_decomp::Calls)
{
    buildLeafBounds(rdram, ctx, runtime);
}
