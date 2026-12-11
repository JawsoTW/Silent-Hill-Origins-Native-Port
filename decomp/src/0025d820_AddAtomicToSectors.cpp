// 0x25D820 AddAtomicToSectors(atomic): links atomic into every world sector its bounding cube touches. With the
// plugin data at atomic + (word gp-0x79FC): its +4 callback runs first (the arguments as they came); 0 from it reports
// error 0x80000016 (0x24A120, then 0x24A068 with {2, that} on the frame). Nothing more is done when byte atomic +1 is
// below 0x80, without a world (data +0) or without a frame (atomic +4).
// Otherwise 0x25D7C8(atomic), the frame's matrix (0x226528) gives the position, and with r = atomic +0x14 the cube
// pos - r (frame +0x100) .. pos + r (+0x110) walks the world's tree from its root (world +0x1C) with a node stack on
// the frame: a plane node (type >= 0, the axis offset) at +0x10 / +0x14 goes left (+8) when the cube's min is below
// +0x10 and right (+0xC) when +0x14 is below its max (both: right pushed); neither pops. A sector (type < 0) gets a
// link from the free list at (word 0x6B3FE8) + 0x730FC8 +4 (the allocator at 0x7310E0, hint 0x30507): {+0 / +4 into
// the sector's list at +0x40, +8 atomic, +0xC / +0x10 into atomic's list at +0x2C, +0x14 the sector}, then the stack is
// popped. The walk ends when the stack runs out.
// Returns atomic. 0x1D0-byte frame: the stack +0, the cube +0x100 / +0x110, ra +0x120, fp +0x130, s7..s0
// +0x140..+0x1B0, f20 +0x1C0. Reached only through a pointer.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x25D820, AddAtomicToSectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t atomicReg = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x1D0);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    uint64_t fp[2];
    std::memcpy(fp, &ctx->r[30], sizeof fp);
    const uint32_t slotOf[8] = {0x1B0u, 0x1A0u, 0x190u, 0x180u, 0x170u, 0x160u, 0x150u, 0x140u}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x130u, fp[0]);
    g.st64(sp + 0x138u, fp[1]);
    g.st64(sp + 0x120u, reg64(ctx, 31));
    g.stf(sp + 0x1C0u, ctx->f[20]);
    const uint32_t atomic = static_cast<uint32_t>(atomicReg);
    const uint32_t data = atomic + g.ld32(gp - 0x79FCu);
    const auto finish = [&]() {
        setReg64(ctx, 2, atomicReg);
        for (int i = 0; i < 8; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        fp[0] = g.ld64(sp + 0x130u);
        fp[1] = g.ld64(sp + 0x138u);
        std::memcpy(&ctx->r[30], fp, sizeof fp);
        setReg64(ctx, 31, g.ld64(sp + 0x120u));
        ctx->f[20] = g.ldf(sp + 0x1C0u);
        retVoid(ctx);
    };
    call(rdram, ctx, runtime, g.ld32(data + 4u));
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 4, 0x80000016u);
        g.st32(sp, 2);
        call(rdram, ctx, runtime, 0x24A120u);
        g.st32(sp + 4u, reg(ctx, 2));
        setReg64(ctx, 4, reg64(ctx, 29));
        call(rdram, ctx, runtime, 0x24A068u);
        return finish();
    }
    if (g.ld8(atomic + 1u) < 0x80u)
        return finish();
    const uint32_t world = g.ld32(data);
    if (world == 0)
        return finish();
    const uint32_t frame = g.ld32(atomic + 4u);
    if (frame == 0)
        return finish();
    const float r = g.ldf(atomic + 0x14u);
    ctx->f[20] = r;
    setReg64(ctx, 4, atomicReg);
    call(rdram, ctx, runtime, 0x25D7C8u);
    setReg(ctx, 4, frame);
    call(rdram, ctx, runtime, 0x226528u);
    const uint32_t matrix = reg(ctx, 2);
    const uint32_t lo = sp + 0x100u, hi = sp + 0x110u;
    uint8_t pos[12];
    for (uint32_t i = 0; i < 12u; ++i)
        pos[i] = g.ld8(matrix + 0x30u + i);
    for (uint32_t i = 0; i < 12u; ++i)
        g.st8(lo + i, pos[i]);
    for (uint32_t i = 0; i < 12u; ++i)
        pos[i] = g.ld8(lo + i);
    for (uint32_t i = 0; i < 12u; ++i)
        g.st8(hi + i, pos[i]);
    {
        const float hx = add_s(g.ldf(hi), r), hy = add_s(g.ldf(hi + 4u), r), hz = add_s(g.ldf(hi + 8u), r);
        const float lx = sub_s(g.ldf(lo), r), ly = sub_s(g.ldf(lo + 4u), r), lz = sub_s(g.ldf(lo + 8u), r);
        g.stf(hi, hx);
        g.stf(hi + 4u, hy);
        g.stf(hi + 8u, hz);
        g.stf(lo, lx);
        g.stf(lo + 4u, ly);
        g.stf(lo + 8u, lz);
        ctx->f[0] = lz;
    }
    const uint32_t links = 0x730FC8u;
    uint32_t node = g.ld32(world + 0x1Cu), top = sp;
    int32_t depth = 0;
    uint32_t type = g.ld32(node);
    for (;;)
    {
        if (static_cast<int32_t>(type) >= 0)
        {
            const float plane = g.ldf(node + 0x10u), low = g.ldf(lo + type);
            ctx->f[0] = low;
            if (lt_s(low, plane))
            {
                const uint32_t axis = g.ld32(node);
                const float plane2 = g.ldf(node + 0x14u), high = g.ldf(hi + axis);
                ctx->f[0] = high;
                const uint32_t left = g.ld32(node + 8u);
                if (lt_s(plane2, high))
                {
                    const uint32_t right = g.ld32(node + 0xCu);
                    top += 4u;
                    ++depth;
                    g.st32(top, right);
                }
                node = left;
            }
            else
            {
                const float plane2 = g.ldf(node + 0x14u), high = g.ldf(hi + type);
                ctx->f[0] = high;
                if (lt_s(plane2, high))
                    node = g.ld32(node + 0xCu);
                else
                {
                    node = g.ld32(top);
                    --depth;
                    top -= 4u;
                }
            }
        }
        else
        {
            --depth;
            const uint32_t list = g.ld32(0x6B3FE8u) + links;
            setReg(ctx, 4, g.ld32(list + 4u));
            setReg(ctx, 5, 0x30507u);
            call(rdram, ctx, runtime, g.ld32(links + 0x118u));
            const uint32_t link = reg(ctx, 2);
            g.st32(link + 0x14u, node);
            g.st32(link + 8u, atomic);
            const uint32_t head = g.ld32(node + 0x40u);
            g.st32(link + 4u, node + 0x40u);
            g.st32(link, head);
            g.st32(g.ld32(node + 0x40u) + 4u, link);
            g.st32(node + 0x40u, link);
            const uint32_t mine = g.ld32(atomic + 0x2Cu);
            g.st32(link + 0x10u, atomic + 0x2Cu);
            g.st32(link + 0xCu, mine);
            g.st32(g.ld32(atomic + 0x2Cu) + 4u, link + 0xCu);
            g.st32(atomic + 0x2Cu, link + 0xCu);
            node = g.ld32(top);
            top -= 4u;
        }
        if (depth < 0)
            break;
        type = g.ld32(node);
    }
    finish();
}
