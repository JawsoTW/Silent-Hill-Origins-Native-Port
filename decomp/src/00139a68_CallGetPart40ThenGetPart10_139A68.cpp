// 0x139A68 CallGetPart40ThenGetPart10_139A68(obj, p): calls GetPart40 (0x13C330), GetPart30 (0x13C3C0), GetPart20
// (0x13C388), GetPart10 (0x13C350) with float vector math on its stack frame in between (see the code: it follows the
// game step by step)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x139A68, CallGetPart40ThenGetPart10_139A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 2);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const uint64_t valueWhole = reg64(ctx, 5); // a1, all 64 bits
    const Frame frame(ctx, 0xB0); // its stack frame (buffers the callees fill)
    setReg64(ctx, 4, valueWhole);
    const uint32_t res1 = call(rdram, ctx, runtime, 0x13C330u);
    const uint64_t t1 = g.ldu64(res1);
    const uint32_t t2 = g.ld32(res1 + 8);
    g.stu64(frame.at(0), t1);
    g.st32(frame.at(8), t2);
    setReg64(ctx, 4, valueWhole);
    setReg(ctx, 5, t2);
    const uint32_t res2 = call(rdram, ctx, runtime, 0x13C3C0u);
    const uint64_t t3 = g.ldu64(res2);
    const uint32_t t4 = g.ld32(res2 + 8);
    g.stu64(frame.at(0x10), t3);
    g.st32(frame.at(0x18), t4);
    setReg64(ctx, 4, valueWhole);
    setReg(ctx, 5, t4);
    const uint32_t res3 = call(rdram, ctx, runtime, 0x13C388u);
    const uint64_t t5 = g.ldu64(res3);
    const uint32_t t6 = g.ld32(res3 + 8);
    g.stu64(frame.at(0x20), t5);
    g.st32(frame.at(0x28), t6);
    setReg64(ctx, 4, valueWhole);
    setReg(ctx, 5, t6);
    const uint32_t res4 = call(rdram, ctx, runtime, 0x13C350u);
    const uint64_t t7 = g.ldu64(res4);
    const uint32_t t8 = g.ld32(res4 + 8);
    g.stu64(frame.at(0x30), t7);
    g.st32(frame.at(0x38), t8);
    const float t9 = g.ldf(p);
    const float t10 = g.ldf(p + 8);
    const float t11 = g.ldf(p + 4);
    const float t12 = g.ldf(frame.at(0));
    const float t13 = g.ldf(frame.at(4));
    const float t14 = g.ldf(frame.at(8));
    const float t15 = FPU_SUB_S(t9, t12);
    const float t16 = FPU_SUB_S(t11, t13);
    const float t17 = FPU_SUB_S(t10, t14);
    g.stf(frame.at(0x50), t15);
    g.stf(frame.at(0x54), t16);
    g.stf(frame.at(0x58), t17);
    const uint64_t t18 = g.ldu64(frame.at(0x50));
    const uint32_t t19 = g.ld32(frame.at(0x58));
    g.stu64(frame.at(0x40), t18);
    g.st32(frame.at(0x48), t19);
    const float t20 = g.ldf(frame.at(0x44));
    const float t21 = g.ldf(frame.at(0x14));
    const float t22 = g.ldf(frame.at(0x24));
    const float t23 = g.ldf(frame.at(0x34));
    const float t24 = FPU_MUL_S(t21, t20);
    const float t25 = g.ldf(frame.at(0x40));
    const float t26 = FPU_MUL_S(t22, t20);
    const float t27 = g.ldf(frame.at(0x10));
    const float t28 = FPU_MUL_S(t23, t20);
    const float t29 = g.ldf(frame.at(0x20));
    const float t30 = g.ldf(frame.at(0x30));
    const float t31 = FPU_MUL_S(t27, t25);
    const float t32 = g.ldf(frame.at(0x48));
    const float t33 = FPU_MUL_S(t29, t25);
    const float t34 = FPU_MUL_S(t30, t25);
    const float t35 = g.ldf(frame.at(0x28));
    const float t36 = g.ldf(frame.at(0x38));
    const float t37 = FPU_ADD_S(t31, t24);
    const float t38 = g.ldf(frame.at(0x18));
    const float t39 = FPU_MUL_S(t35, t32);
    const float t40 = FPU_MUL_S(t36, t32);
    const float t41 = FPU_ADD_S(t33, t26);
    const float t42 = FPU_ADD_S(t34, t28);
    const float t43 = FPU_MUL_S(t38, t32);
    const float t44 = FPU_ADD_S(t41, t39);
    const float t45 = FPU_ADD_S(t42, t40);
    const float t46 = FPU_ADD_S(t37, t43);
    const float t47 = FPU_MUL_S(t27, t46);
    const float t48 = FPU_MUL_S(t38, t46);
    g.stf(frame.at(0x60), t47);
    const float t49 = FPU_MUL_S(t21, t46);
    g.stf(frame.at(0x68), t48);
    g.stf(frame.at(0x64), t49);
    const uint64_t t50 = g.ldu64(frame.at(0x60));
    const uint32_t t51 = g.ld32(frame.at(0x68));
    g.stu64(frame.at(0x50), t50);
    g.st32(frame.at(0x58), t51);
    const float t52 = g.ldf(frame.at(0));
    const float t53 = g.ldf(frame.at(4));
    const float t54 = g.ldf(frame.at(8));
    const float t55 = g.ldf(frame.at(0x50));
    const float t56 = g.ldf(frame.at(0x54));
    const float t57 = g.ldf(frame.at(0x58));
    const float t58 = FPU_SUB_S(t52, t55);
    const float t59 = FPU_SUB_S(t53, t56);
    const float t60 = FPU_SUB_S(t54, t57);
    g.stf(frame.at(0), t58);
    g.stf(frame.at(4), t59);
    g.stf(frame.at(8), t60);
    const float t61 = g.ldf(frame.at(0x20));
    const float t62 = g.ldf(frame.at(0x24));
    const float t63 = FPU_MUL_S(t61, t44);
    const float t64 = g.ldf(frame.at(0x28));
    const float t65 = FPU_MUL_S(t62, t44);
    const float t66 = FPU_MUL_S(t64, t44);
    g.stf(frame.at(0x60), t63);
    g.stf(frame.at(0x64), t65);
    g.stf(frame.at(0x68), t66);
    const uint64_t t67 = g.ldu64(frame.at(0x60));
    const uint32_t t68 = g.ld32(frame.at(0x68));
    g.stu64(frame.at(0x50), t67);
    g.st32(frame.at(0x58), t68);
    const float t69 = g.ldf(frame.at(0));
    const float t70 = g.ldf(frame.at(4));
    const float t71 = g.ldf(frame.at(8));
    const float t72 = g.ldf(frame.at(0x50));
    const float t73 = g.ldf(frame.at(0x54));
    const float t74 = g.ldf(frame.at(0x58));
    const float t75 = FPU_ADD_S(t69, t72);
    const float t76 = FPU_ADD_S(t70, t73);
    const float t77 = FPU_ADD_S(t71, t74);
    g.stf(frame.at(0), t75);
    g.stf(frame.at(4), t76);
    g.stf(frame.at(8), t77);
    const float t78 = g.ldf(frame.at(0x30));
    const float t79 = g.ldf(frame.at(0x34));
    const float t80 = FPU_MUL_S(t78, t45);
    const float t81 = g.ldf(frame.at(0x38));
    const float t82 = FPU_MUL_S(t79, t45);
    const float t83 = FPU_MUL_S(t81, t45);
    g.stf(frame.at(0x60), t80);
    g.stf(frame.at(0x64), t82);
    g.stf(frame.at(0x68), t83);
    const uint64_t t84 = g.ldu64(frame.at(0x60));
    const uint32_t t85 = g.ld32(frame.at(0x68));
    g.stu64(frame.at(0x50), t84);
    g.st32(frame.at(0x58), t85);
    const float t86 = g.ldf(frame.at(0));
    const float t87 = g.ldf(frame.at(4));
    const float t88 = g.ldf(frame.at(8));
    const float t89 = g.ldf(frame.at(0x50));
    const float t90 = g.ldf(frame.at(0x54));
    const float t91 = g.ldf(frame.at(0x58));
    const float t92 = FPU_ADD_S(t86, t89);
    const float t93 = FPU_ADD_S(t87, t90);
    const float t94 = FPU_ADD_S(t88, t91);
    g.stf(frame.at(0), t92);
    g.stf(frame.at(4), t93);
    g.stf(frame.at(8), t94);
    const uint64_t t95 = g.ldu64(frame.at(0));
    const uint32_t t96 = g.ld32(frame.at(8));
    g.stu64(obj, t95);
    g.st32(obj + 8, t96);
    ctx->f[0] = t92;
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
