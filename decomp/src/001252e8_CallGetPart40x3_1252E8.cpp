// 0x1252E8 CallGetPart40x3_1252E8(obj, p): res1 = GetPart40_13C340 (0x13C340)(a0 as it came), then *p (float) =
// (*res1 (float) + obj->+0xEF0 (float)), then res2 = GetPart40_13C340 (0x13C340)(obj), then p->+4 (float) = (res2->+4
// (float) + obj->+0xEF4 (float)), then res3 = GetPart40_13C340 (0x13C340)(obj), then p->+8 (float) = (res3->+8
// (float) + obj->+0xEF8 (float)), then p->+0xC (float) = obj->+0xEFC (float), then f0 (returned) = (res3->+8 (float)
// + obj->+0xEF8 (float)); v0 stays what the last call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1252E8, CallGetPart40x3_1252E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const uint32_t res1 = call(rdram, ctx, runtime, 0x13C340u);
    const float t1 = g.ldf(obj + 0xEF0);
    const float t2 = g.ldf(res1);
    const float t3 = FPU_ADD_S(t2, t1);
    g.stf(p, t3);
    setReg64(ctx, 4, objWhole);
    const uint32_t res2 = call(rdram, ctx, runtime, 0x13C340u);
    const float t4 = g.ldf(obj + 0xEF4);
    const float t5 = g.ldf(res2 + 4);
    const float t6 = FPU_ADD_S(t5, t4);
    g.stf(p + 4, t6);
    setReg64(ctx, 4, objWhole);
    const uint32_t res3 = call(rdram, ctx, runtime, 0x13C340u);
    const float t7 = g.ldf(res3 + 8);
    const float t8 = g.ldf(obj + 0xEF8);
    const float t9 = FPU_ADD_S(t7, t8);
    g.stf(p + 8, t9);
    const float t10 = g.ldf(obj + 0xEFC);
    g.stf(p + 0xC, t10);
    ctx->f[0] = t9;
    retVoid(ctx);
}
