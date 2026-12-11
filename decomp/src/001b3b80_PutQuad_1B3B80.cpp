// 0x1B3B80 PutQuad_1B3B80(verts, p0, p1, p3, p2, f12 z, f13 q, f14 u, f15 v, f16 du, f17 dv, colour): when verts is
// set writes four 0x40-byte vertices: x/y from the point, z at +8, q at +0x18, the texture corner (u or u + du, v or
// v + dv) at +0x10 / +0x14 and the four colour bytes as floats at +0x20..+0x2C. Corners: p0 (u, v), p1 (u, v + dv),
// p2 (u + du, v), p3 (u + du, v + dv).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B3B80, PutQuad_1B3B80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t verts = arg(ctx, 0);
    const uint32_t corner[4] = {arg(ctx, 1), arg(ctx, 2), arg(ctx, 4), arg(ctx, 3)};
    const uint32_t colour = arg(ctx, 5);
    if (verts == 0)
    {
        retVoid(ctx);
        return;
    }
    const float z = ctx->f[12], q = ctx->f[13], u = ctx->f[14], v = ctx->f[15];
    const float v1 = FPU_ADD_S(v, ctx->f[17]);
    const float u1 = FPU_ADD_S(u, ctx->f[16]);
    const float us[4] = {u, u, u1, u1}, vs[4] = {v, v1, v, v1};
    for (uint32_t k = 0; k < 4; ++k, verts += 0x40u)
    {
        g.st32(verts, g.ld32(corner[k]));
        ctx->f[1] = g.ldf(corner[k] + 4u);
        g.stf(verts + 8u, z);
        g.stf(verts + 4u, ctx->f[1]);
        g.stf(verts + 0x18u, q);
        g.stf(verts + 0x10u, us[k]);
        g.stf(verts + 0x14u, vs[k]);
        for (uint32_t c = 0; c < 4; ++c)
        {
            const uint32_t byte = g.ld8(colour + c);
            setReg(ctx, 2, byte);
            ctx->f[0] = static_cast<float>(static_cast<int32_t>(byte));
            g.stf(verts + 0x20u + c * 4u, ctx->f[0]);
        }
    }
    ctx->f[2] = u1;
    ctx->f[3] = v1;
    setReg(ctx, 4, verts - 0x40u);
    retVoid(ctx);
}
