// 0x1B82D8 DrawModel_1B82D8(self): when self has a model (+0x2B4), DrawModelView_1B4718(model, +0x2B0, 1, 1.0,
// +0x2E4).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B82D8, DrawModel_1B82D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t model = g.ld32(self + 0x2B4u);
    setReg(ctx, 4, model);
    setReg(ctx, 6, 1u);
    if (model != 0)
    {
        ctx->f[13] = g.ldf(self + 0x2E4u);
        ctx->f[12] = fbits(0x3F800000u); // 1.0
        setReg(ctx, 5, g.ld32(self + 0x2B0u));
        call(rdram, ctx, runtime, 0x1B4718u, {}); // DrawModelView_1B4718(model, +0x2B0, 1, 1.0, +0x2E4)
    }
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
