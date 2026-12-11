// 0x1A78A8 SlideAlongEdge_1A78A8(tri, move, edge): edge `edge` of the triangle runs from corner edge to the next
// (corners: x at +4, z at +0xC, 12 bytes apart; after corner 2 comes 0). The move's end (move+8, 2D) is projected
// onto the edge's direction from its start (move+0): end = start + dir * ((end - start) . dir), with a zero-length
// edge giving dir 0. Then 0x1A57D8(move, end) stores it, 0x1A7B70(tri, start) and 0x1A57C0(move, start) pull the
// start inside, 0x1A7E40(tri, edge, end) clips the end, and 0x1A57D8(move, end) stores it again.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// 2D vectors (x, z) live in stack pairs as in the game: sp+0x20 the direction, sp+0x30 / 0x40 / 0x50 temporaries.
// a2 / a3 / t0 still hold the offset, the direction and the end as 64-bit pairs.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A78A8, SlideAlongEdge_1A78A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), move = arg(ctx, 1), edge = arg(ctx, 2);
    Frame f(ctx, 0xB0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0xA0u), q[0]);
        g.st64(f.at(0xA8u), q[1]);
        g.st64(f.at(0x90u), q[2]);
        g.st64(f.at(0x98u), q[3]);
        g.st64(f.at(0x80u), q[4]);
        g.st64(f.at(0x88u), q[5]);
        g.st64(f.at(0x70u), q[6]);
        g.st64(f.at(0x78u), q[7]);
        g.st64(f.at(0x60u), reg64(ctx, 31));
    }
    const uint32_t s0 = f.at(0), s8 = f.at(8u), s20 = f.at(0x20u), s30 = f.at(0x30u), s40 = f.at(0x40u), s50 = f.at(0x50u);
    auto copy2 = [&](uint32_t to, uint32_t from) { g.st32(to, g.ld32(from)); g.st32(to + 4u, g.ld32(from + 4u)); };
    const uint32_t next = edge + 1 > 2 ? 0u : edge + 1;
    const uint32_t a = tri + edge * 12u, b = tri + next * 12u;
    g.stf(s30, g.ldf(b + 4u));
    g.stf(s30 + 4u, g.ldf(b + 0xCu));
    g.stf(s20, g.ldf(a + 4u));
    g.stf(s20 + 4u, g.ldf(a + 0xCu));
    copy2(s0, s20);
    copy2(s8, s30);
    g.st32(f.at(0x18u), 0);
    copy2(s30, s8);
    g.stf(s30, FPU_SUB_S(g.ldf(s30), g.ldf(s0)));
    g.stf(s30 + 4u, FPU_SUB_S(g.ldf(s30 + 4u), g.ldf(s0 + 4u)));
    copy2(s20, s30);
    const float dx = g.ldf(s20), dz = g.ldf(s20 + 4u);
    const float length2 = FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dz, dz));
    ctx->f[12] = length2; // left in f12 for the calls below
    if (setCC(ctx, FPU_C_EQ_S(length2, 0.0f)))
    {
        g.stf(s20 + 4u, 0.0f);
        g.stf(s20, 0.0f);
    }
    else
    {
        float length = FPU_SQRT_S(length2);
        if (!setCC(ctx, FPU_C_EQ_S(length, length))) // NaN: the library sqrtf
        {
            ctx->f[12] = length2;
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            length = ctx->f[0];
        }
        const float inv = FPU_DIV_S(1.0f, length);
        g.stf(s20, FPU_MUL_S(g.ldf(s20), inv));
        g.stf(s20 + 4u, FPU_MUL_S(g.ldf(s20 + 4u), inv));
    }
    copy2(s40, move + 8u);
    g.stf(s40, FPU_SUB_S(g.ldf(s40), g.ldf(move)));
    g.stf(s40 + 4u, FPU_SUB_S(g.ldf(s40 + 4u), g.ldf(move + 4u)));
    copy2(s30, s40);
    const float along = FPU_ADD_S(FPU_MUL_S(g.ldf(s30), g.ldf(s20)), FPU_MUL_S(g.ldf(s30 + 4u), g.ldf(s20 + 4u)));
    const uint64_t dir64 = g.ld64(s20);
    copy2(s50, s20);
    g.stf(s50 + 4u, FPU_MUL_S(g.ldf(s50 + 4u), along));
    g.stf(s50, FPU_MUL_S(g.ldf(s50), along));
    const uint64_t offset64 = g.ld64(s50);
    copy2(s40, s50);
    copy2(s30, s40);
    copy2(s50, move);
    g.stf(s50, FPU_ADD_S(g.ldf(s50), g.ldf(s30)));
    g.stf(s50 + 4u, FPU_ADD_S(g.ldf(s50 + 4u), g.ldf(s30 + 4u)));
    copy2(s40, s50);
    setReg64(ctx, 6, offset64);
    setReg64(ctx, 7, dir64);
    setReg64(ctx, 8, g.ld64(s50));
    call(rdram, ctx, runtime, 0x1A57D8u, {move, s40});
    copy2(s40, move);
    setReg64(ctx, 7, g.ld64(move));
    call(rdram, ctx, runtime, 0x1A7B70u, {tri, s40});
    call(rdram, ctx, runtime, 0x1A57C0u, {move, s40});
    copy2(s40, move + 8u);
    setReg64(ctx, 7, g.ld64(move + 8u));
    call(rdram, ctx, runtime, 0x1A7E40u, {tri, edge, s40});
    call(rdram, ctx, runtime, 0x1A57D8u, {move, s40});
    retVoid(ctx);
}
