// 0x1A8330 WalkFloor_1A8330(mesh, from, tri, to, t0 = triOut*): moves along the floor mesh (triangles of 0x30 bytes
// at mesh +0x8, count +0x4) from (from.x, from.z) towards (to.x, to.z), starting in tri. A segment on the stack
// (start +0x20, end +0x28) is stepped while it is longer than 1e-5 (squared): 0x1A7358 finds the edge it crosses.
// Crossing into a neighbour (edge id, 0xFFFF = none) moves into that triangle with the start just past the crossing
// point (1% of the way to the end, 0x1A57C0). Crossing a wall edge puts the start at the crossing, slides along the
// edge (0x1A78A8) and pulls the end in to 90% (0x1A57D8). Staying inside (0) clamps the start onto the triangle
// (0x1A7B70) and makes it the end too; 1 stops. The end is written back to to.x / to.z and the triangle to *triOut.
// v0 keeps the start's raw words when the segment ran out, else 1; f0 the end's z.
// The function list runs this entry on into the next functions; only this first function is written here.
// x / z pairs, copied as raw words
// dst = a + (b - a) * scale, through the temporaries the original uses (x / y pairs)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A8330, WalkFloor_1A8330, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 3);
    uint32_t tri = arg(ctx, 2);
    const uint32_t triOut = static_cast<uint32_t>(reg64(ctx, 8));
    Frame f(ctx, 0x160);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x140u, 0x130u, 0x120u, 0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0xC0u), q[16]);
        g.st64(f.at(0xC8u), q[17]);
        g.st64(f.at(0xB0u), reg64(ctx, 31));
        g.stf(f.at(0x158u), ctx->f[21]);
        g.stf(f.at(0x150u), ctx->f[20]);
    }
    const uint32_t seg = f.at(0x20u), start = seg, end = f.at(0x28u), edgeId = f.at(0x70u), edgeIndex = f.at(0xA0u);
    const uint32_t hit = f.at(0x40u), step = f.at(0x50u), t60 = f.at(0x60u), t80 = f.at(0x80u), t90 = f.at(0x90u);
    g.st32(f.at(0x0u), g.ld32(from + 0x0u));
    g.st32(f.at(0x4u), g.ld32(from + 0x8u));
    g.st32(f.at(0x10u), g.ld32(to + 0x0u));
    g.st32(f.at(0x14u), g.ld32(to + 0x8u));
    g.st64(start, g.ld64(f.at(0x0u)));
    g.st64(end, g.ld64(f.at(0x10u)));
    g.st32(seg + 0x18u, 0);
    uint32_t index = 0xFFFFu;
    if (tri != 0)
        if (const uint32_t base = g.ld32(mesh + 0x8u); base != 0)
        {
            const uint32_t n = (tri - base) / 0x30u;
            if (static_cast<int32_t>(n) >= 0 && n < g.ld32(mesh + 0x4u))
                index = n;
        }
    g.st16(edgeId, index);
    auto towards = [&](uint32_t a, uint32_t b, float scale)
    {
        g.st64(t80, g.ld64(b));
        g.stf(t80 + 0u, FPU_SUB_S(g.ldf(t80 + 0u), g.ldf(a + 0u)));
        g.stf(t80 + 4u, FPU_SUB_S(g.ldf(t80 + 4u), g.ldf(a + 4u)));
        g.st64(step, g.ld64(t80));
        g.stf(step + 0u, FPU_MUL_S(g.ldf(step + 0u), scale));
        g.stf(step + 4u, FPU_MUL_S(g.ldf(step + 4u), scale));
        g.st64(t90, g.ld64(a));
        g.stf(t90 + 0u, FPU_ADD_S(g.ldf(t90 + 0u), g.ldf(step + 0u)));
        g.stf(t90 + 4u, FPU_ADD_S(g.ldf(t90 + 4u), g.ldf(step + 4u)));
        g.st64(t80, g.ld64(t90));
    };
    for (;;)
    {
        const uint64_t startBits = g.ld64(start);
        g.st64(t60, startBits);
        setReg64(ctx, 2, startBits); // v0 keeps the start's words
        g.stf(t60 + 0u, FPU_SUB_S(g.ldf(t60 + 0u), g.ldf(end + 0u)));
        g.stf(t60 + 4u, FPU_SUB_S(g.ldf(t60 + 4u), g.ldf(end + 4u)));
        g.st64(step, g.ld64(t60));
        const float dx = g.ldf(step + 0u), dz = g.ldf(step + 4u);
        if (!setCC(ctx, FPU_C_LT_S(asFloat(0x3727C5ACu), FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dz, dz)))))
            break;
        const uint32_t result = call(rdram, ctx, runtime, 0x1A7358u, {tri, seg, edgeId, edgeIndex, hit});
        if (result == 2)
        {
            const uint32_t edge = g.ld16(edgeId);
            if (edge != 0xFFFFu)
            {
                const uint32_t base = g.ld32(mesh + 0x8u);
                tri = base != 0 && edge < g.ld32(mesh + 0x4u) ? base + edge * 0x30u : 0u;
                towards(hit, end, asFloat(0x3C23D70Au)); // 0.01
                setReg64(ctx, 6, g.ld64(t90));
                call(rdram, ctx, runtime, 0x1A57C0u, {start, t80});
            }
            else
            {
                call(rdram, ctx, runtime, 0x1A57C0u, {start, hit});
                call(rdram, ctx, runtime, 0x1A78A8u, {tri, seg, g.ld32(edgeIndex)});
                towards(start, end, asFloat(0x3F666666u)); // 0.9
                call(rdram, ctx, runtime, 0x1A57D8u, {start, t80});
            }
            setReg(ctx, 2, 1);
            continue;
        }
        if (result == 0)
        {
            g.st64(step, g.ld64(start));
            setReg64(ctx, 2, g.ld64(start));
            call(rdram, ctx, runtime, 0x1A7B70u, {tri, step});
            call(rdram, ctx, runtime, 0x1A57C0u, {start, step});
            call(rdram, ctx, runtime, 0x1A57D8u, {start, step});
        }
        setReg(ctx, 2, 1);
        if (result == 1)
            break;
    }
    ctx->f[0] = g.ldf(end + 4u);
    g.st32(triOut, tri);
    g.st32(to + 0x8u, g.ld32(end + 4u));
    g.st32(to + 0x0u, g.ld32(end + 0u));
    retVoid(ctx);
}
