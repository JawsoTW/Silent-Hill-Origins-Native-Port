// 0x1F2460 FindNearOr1F24F8(obj, pos): the first node of the list at obj+0x2720 (next at +0) whose point (+4, +8,
// +0xC) is closer than 1e-4 (squared distance) to pos; if none, returns 0x1F24F8(obj, pos). The differences are kept
// on the stack (0x20-byte frame, return address +0x10).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1F2460, FindNearOr1F24F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0), pos = arg(ctx, 1);
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    uint32_t node = g.ld32(o + 0x2720u);
    setReg(ctx, 2, node);
    if (node != 0)
    {
        const float px = g.ldf(pos), py = g.ldf(pos + 4u), pz = g.ldf(pos + 8u);
        float eps;
        {
            const uint32_t bits = 0x38D1B717u;
            std::memcpy(&eps, &bits, 4);
        }
        ctx->f[5] = px;
        ctx->f[4] = py;
        ctx->f[3] = pz;
        ctx->f[6] = eps;
        for (;;)
        {
            const float dx = FPU_SUB_S(g.ldf(node + 4u), px);
            g.stf(f.at(0), dx);
            const float dy = FPU_SUB_S(g.ldf(node + 8u), py);
            g.stf(f.at(4), dy);
            const float dz = FPU_SUB_S(g.ldf(node + 0xCu), pz);
            g.stf(f.at(8), dz);
            const float xx = FPU_MUL_S(dx, dx), yy = FPU_MUL_S(dy, dy), zz = FPU_MUL_S(dz, dz);
            const float d = FPU_ADD_S(FPU_ADD_S(xx, yy), zz);
            ctx->f[2] = d;
            ctx->f[1] = yy;
            ctx->f[0] = zz;
            if (FPU_C_OLT_S(d, eps))
                return retVoid(ctx);
            node = g.ld32(node);
            setReg(ctx, 2, node);
            if (node == 0)
                break;
        }
    }
    call(rdram, ctx, runtime, 0x1F24F8u);
    retVoid(ctx);
}
