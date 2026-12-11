// 0x11EBC0 StepAlongIfOver(obj, dir, limit f12, y f13): with copies of obj->+0xE0 and dir on its stack,
// z = 0x17AC68((*0x33870C)->+0xC, &first, &second, y in f12); when limit < z: obj->+0xF0 = obj->+0xE0 + dir * z
// and returns 1; else 0 (f0 = z or the last sum)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x11EBC0, StepAlongIfOver, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const float limit = farg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t who = g.ld32(g.ld32(0x33870Cu) + 0xC);
    ctx->f[12] = farg(ctx, 1);
    const uint64_t a = g.ldu64(obj + 0xE0);
    const uint32_t a2 = g.ld32(obj + 0xE8);
    g.stu64(frame.at(0), a);
    g.st32(frame.at(8), a2);
    const uint64_t b = g.ldu64(dir);
    const uint32_t b2 = g.ld32(dir + 8);
    g.stu64(frame.at(0x10), b);
    g.st32(frame.at(0x18), b2);
    call(rdram, ctx, runtime, 0x17AC68u, {who, frame.at(0), frame.at(0x10)});
    const float z = ctx->f[0];
    if (!setCC(ctx, FPU_C_LT_S(limit, z)))
    {
        ret(ctx, 0);
        return;
    }
    const float sz = FPU_MUL_S(g.ldf(dir + 8), z);
    const float sx = FPU_MUL_S(g.ldf(dir + 0), z);
    const float sy = FPU_MUL_S(g.ldf(dir + 4), z);
    const float x = FPU_ADD_S(g.ldf(obj + 0xE0), sx);
    const float y = FPU_ADD_S(g.ldf(obj + 0xE4), sy);
    const float zz = FPU_ADD_S(g.ldf(obj + 0xE8), sz);
    g.stf(obj + 0xF0, x);
    g.stf(obj + 0xF4, y);
    g.stf(obj + 0xF8, zz);
    ctx->f[0] = y;
    ret(ctx, 1);
}
