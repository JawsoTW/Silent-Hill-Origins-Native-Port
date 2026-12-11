// 0x108798 StepFloat28(obj): obj+0x28 += obj+0x30 * obj+0x34 (f0 = the sum); then sets +0x22C of the object at
// 0x339168 to 1.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x108798, StepFloat28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t1 = g.ldf(obj + 0x30);
    const float t2 = g.ldf(obj + 0x34);
    const float t3 = g.ldf(obj + 0x28);
    const float t4 = FPU_MUL_S(t1, t2);
    const float t5 = FPU_ADD_S(t3, t4);
    g.stf(obj + 0x28, t5);
    const uint32_t t6 = g.ld32(0x339168u);
    g.st32(t6 + 0x22C, 1);
    ctx->f[0] = t5;
    ret(ctx, t6);
}
