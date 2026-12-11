// 0x11E0F0 Call24B670x2_11E0F0(obj, p): calls 0x24B670 with float vector math on its stack frame in between (see the
// code: it follows the game step by step)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x11E0F0, Call24B670x2_11E0F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const Frame frame(ctx, 0x100); // its stack frame (buffers the callees fill)
    call(rdram, ctx, runtime, 0x24B670u, {frame.at(0), g.ld32(obj + 0x120), g.ld32(g.ld32(obj + 0x110) + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x24B670u, {frame.at(0x40), g.ld32(obj + 0x124), g.ld32(g.ld32(obj + 0x114) + 0x80) + 0x10});
    const uint64_t t1 = g.ldu64(frame.at(0x30));
    const uint32_t t2 = g.ld32(frame.at(0x38));
    g.stu64(frame.at(0x80), t1);
    g.st32(frame.at(0x88), t2);
    const uint64_t t3 = g.ldu64(frame.at(0x70));
    const uint32_t t4 = g.ld32(frame.at(0x78));
    g.stu64(frame.at(0x90), t3);
    g.st32(frame.at(0x98), t4);
    const float t5 = g.ldf(frame.at(0x90));
    const float t6 = g.ldf(frame.at(0x80));
    const float t7 = g.ldf(frame.at(0x94));
    const float t8 = FPU_SUB_S(t5, t6);
    const float t9 = g.ldf(frame.at(0x84));
    const float t10 = g.ldf(frame.at(0x98));
    const float t11 = g.ldf(frame.at(0x88));
    const float t12 = FPU_SUB_S(t7, t9);
    g.stf(frame.at(0xC0), t8);
    const float t13 = FPU_SUB_S(t10, t11);
    g.stf(frame.at(0xC4), t12);
    g.stf(frame.at(0xC8), t13);
    const uint64_t t14 = g.ldu64(frame.at(0xC0));
    const uint32_t t15 = g.ld32(frame.at(0xC8));
    g.stu64(frame.at(0xB0), t14);
    g.st32(frame.at(0xB8), t15);
    const float t16 = g.ldf(frame.at(0xB0));
    const float t17 = g.ldf(frame.at(0xB4));
    const float t18 = FPU_MUL_S(t16, 0.5f);
    const float t19 = g.ldf(frame.at(0xB8));
    const float t20 = FPU_MUL_S(t17, 0.5f);
    const float t21 = FPU_MUL_S(t19, 0.5f);
    g.stf(frame.at(0xC0), t18);
    g.stf(frame.at(0xC4), t20);
    g.stf(frame.at(0xC8), t21);
    const uint64_t t22 = g.ldu64(frame.at(0xC0));
    const uint32_t t23 = g.ld32(frame.at(0xC8));
    g.stu64(frame.at(0xA0), t22);
    g.st32(frame.at(0xA8), t23);
    const float t24 = g.ldf(frame.at(0x80));
    const float t25 = g.ldf(frame.at(0xA0));
    const float t26 = g.ldf(frame.at(0x84));
    const float t27 = FPU_ADD_S(t24, t25);
    const float t28 = g.ldf(frame.at(0xA4));
    const float t29 = g.ldf(frame.at(0x88));
    const float t30 = g.ldf(frame.at(0xA8));
    const float t31 = FPU_ADD_S(t26, t28);
    g.stf(frame.at(0xC0), t27);
    const float t32 = FPU_ADD_S(t29, t30);
    g.stf(frame.at(0xC4), t31);
    g.stf(frame.at(0xC8), t32);
    const uint64_t t33 = g.ldu64(frame.at(0xC0));
    const uint32_t t34 = g.ld32(frame.at(0xC8));
    g.stu64(frame.at(0xB0), t33);
    g.st32(frame.at(0xB8), t34);
    const uint64_t t35 = g.ldu64(frame.at(0xB0));
    const uint32_t t36 = g.ld32(frame.at(0xB8));
    g.stu64(p, t35);
    g.st32(p + 8, t36);
    ctx->f[0] = t32;
    ret(ctx, 1);
}
