// 0x1A7E40 PushFromEdge_1A7E40(tri, i, pos): edge i of the triangle (points of 12 bytes from +4, x and z, to the
// next point, wrapping after 2) as a 2D segment; 0x1A5828(&edge, pos) gives the distance. Further than 0.001:
// returns 0. Else pos (+0/+4) moves out along 0x1A57F0(&edge) by the distance (minus 0.001 when not above 0, as a
// size, at least 0.001) and returns 1.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A7E40, PushFromEdge_1A7E40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = arg(ctx, 0), i = arg(ctx, 1), pos = arg(ctx, 2);
    uint32_t j = i + 1u;
    if (2u < j)
        j = 0;
    const uint32_t pi = tri + 4u + i * 12u, pj = tri + 4u + j * 12u;
    Frame f(ctx, 0x80);
    const uint32_t edge = f.at(0);
    g.stf(f.at(0x34u), g.ldf(pj + 8u));
    g.stf(f.at(0x20u), g.ldf(pi));
    g.stf(f.at(0x24u), g.ldf(pi + 8u));
    g.stf(f.at(0x30u), g.ldf(pj));
    g.st64(edge, g.ld64(f.at(0x20u)));
    g.st64(edge + 8u, g.ld64(f.at(0x30u)));
    g.st32(f.at(0x18u), 0);
    call(rdram, ctx, runtime, 0x1A5828u, {edge, pos, tri + 0xCu + i * 12u, j * 12u, 12u});
    float dist = ctx->f[0];
    ctx->f[1] = asFloat(0x3A83126Fu);
    if (!FPU_C_OLE_S(dist, ctx->f[1]))
    {
        ret(ctx, 0);
        return;
    }
    if (FPU_C_OLE_S(dist, 0.0f))
        dist = FPU_SUB_S(dist, ctx->f[1]);
    dist = FPU_ABS_S(dist);
    if (FPU_C_OLT_S(dist, ctx->f[1]))
        dist = ctx->f[1];
    const uint32_t dir = call(rdram, ctx, runtime, 0x1A57F0u, {edge});
    const uint64_t d = g.ld64(dir);
    g.st64(f.at(0x20u), d);
    g.st64(f.at(0x40u), d);
    setReg64(ctx, 7, d);
    const float px = g.ldf(pos), py = g.ldf(pos + 4u);
    g.stf(f.at(0x40u), FPU_MUL_S(g.ldf(f.at(0x40u)), dist));
    g.stf(f.at(0x44u), FPU_MUL_S(g.ldf(f.at(0x44u)), dist));
    g.st64(f.at(0x30u), g.ld64(f.at(0x40u)));
    setReg64(ctx, 5, g.ld64(f.at(0x40u)));
    ctx->f[0] = g.ldf(f.at(0x30u));
    ctx->f[1] = g.ldf(f.at(0x34u));
    g.stf(pos, FPU_ADD_S(px, ctx->f[0]));
    g.stf(pos + 4u, FPU_ADD_S(py, ctx->f[1]));
    ret(ctx, 1);
}
