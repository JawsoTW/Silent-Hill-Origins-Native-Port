// 0x119248 CallVec3NormalizeEx_119248(obj): *buf (64-bit) = obj->+0x40->+0x20 (8 bytes), then buf->+8 =
// obj->+0x40->+0x28, then Vec3Normalize (0x24EA20)(obj + 0x1E8, buf, obj->+0x40->+0x28), then obj->+0x200 (float) =
// (FPU_NEG_S((obj->+0x1E8 (float) * obj->+0x40->+0x40 (float)) + (obj->+0x1EC (float) * obj->+0x40->+0x44 (float)) +
// (obj->+0x1F0 (float) * obj->+0x40->+0x48 (float)))), then f0 (returned) = (FPU_NEG_S((obj->+0x1E8 (float) *
// obj->+0x40->+0x40 (float)) + (obj->+0x1EC (float) * obj->+0x40->+0x44 (float)) + (obj->+0x1F0 (float) *
// obj->+0x40->+0x48 (float)))); v0 stays what that call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x119248, CallVec3NormalizeEx_119248, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40); // its stack frame (buffers the callees fill)
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(t1 + 0x20);
    const uint32_t t3 = g.ld32(t1 + 0x28);
    g.stu64(frame.at(0), t2);
    g.st32(frame.at(8), t3);
    call(rdram, ctx, runtime, 0x24EA20u, {obj + 0x1E8, frame.at(0), t3});
    const float t4 = g.ldf(t1 + 0x40);
    const float t5 = g.ldf(t1 + 0x44);
    const float t6 = g.ldf(obj + 0x1E8);
    const float t7 = g.ldf(obj + 0x1EC);
    const float t8 = FPU_MUL_S(t6, t4);
    const float t9 = g.ldf(t1 + 0x48);
    const float t10 = FPU_MUL_S(t7, t5);
    const float t11 = g.ldf(obj + 0x1F0);
    const float t12 = FPU_MUL_S(t11, t9);
    const float t13 = FPU_ADD_S(t8, t10);
    const float t14 = FPU_ADD_S(t13, t12);
    const float t15 = FPU_NEG_S(t14);
    g.stf(obj + 0x200, t15);
    ctx->f[0] = t15;
    retVoid(ctx);
}
