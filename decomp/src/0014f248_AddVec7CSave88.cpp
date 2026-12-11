// 0x14F248 AddVec7CSave88(obj, p): obj+0x7C..+0x84 += the 3 floats at p (each added as the original does), then
// copies the result to obj+0x88.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14F248, AddVec7CSave88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float t1 = g.ldf(obj + 0x7C);
    const float t2 = g.ldf(p);
    const float t3 = g.ldf(obj + 0x80);
    const float t4 = FPU_ADD_S(t1, t2);
    const float t5 = g.ldf(obj + 0x84);
    g.stf(obj + 0x7C, t4);
    const float t6 = g.ldf(p + 4);
    const float t7 = FPU_ADD_S(t3, t6);
    g.stf(obj + 0x80, t7);
    const float t8 = g.ldf(p + 8);
    const float t9 = FPU_ADD_S(t5, t8);
    g.stf(obj + 0x84, t9);
    const uint64_t t10 = g.ldu64(obj + 0x7C);
    const uint32_t t11 = g.ld32(obj + 0x84);
    g.stu64(obj + 0x88, t10);
    g.st32(obj + 0x90, t11);
    ctx->f[0] = t8;
    setReg64(ctx, 2, t10);
    retVoid(ctx);
}
