// 0x13E818 GetPos1A0AndAvgE0E8(obj, p): copies the 12 bytes at obj+0x1A0 to p (any alignment) and p+0xC = (obj+0xE8 +
// obj+0xE0) * 0.5 (f0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13E818, GetPos1A0AndAvgE0E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(obj + 0x1A0);
    const uint32_t t2 = g.ld32(obj + 0x1A8);
    g.stu64(p, t1);
    g.st32(p + 8, t2);
    const float t3 = g.ldf(obj + 0xE0);
    const float t4 = g.ldf(obj + 0xE8);
    const float t5 = FPU_ADD_S(t4, t3);
    const float t6 = FPU_MUL_S(t5, 0.5f);
    g.stf(p + 0xC, t6);
    ctx->f[0] = t6;
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
