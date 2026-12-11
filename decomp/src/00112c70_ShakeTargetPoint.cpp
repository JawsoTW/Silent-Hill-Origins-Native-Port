// 0x112C70 ShakeTargetPoint(obj, dt f12): when Global339CE0 (0x1D7550) is set and the shake time obj->+0xBC
// is running (0 < obj->+0xC8 < it): the point GetPart40 (0x13C330)(obj->+0xD8[obj->+8]) is saved at obj->+0xCC and
// moved by two random amounts (rand 0x281910, -256..255 / 256) along the +0x20 and +0x10 axes of that part's +0x40,
// scaled by obj->+0xB8 * fade^2 (fade = 1 - elapsed / time when obj->+0xC4 is set, else 1); the elapsed time
// grows by dt; returns the last random amount (or the early result)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x112C70, ShakeTargetPoint, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = farg(ctx, 0);
    call(rdram, ctx, runtime, 0x1D7550u);
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float time = g.ldf(obj + 0xBC);
    ctx->f[0] = time;
    if (!setCC(ctx, FPU_C_LT_S(0.0f, time)))
    {
        retVoid(ctx);
        return;
    }
    const float elapsed = g.ldf(obj + 0xC8);
    if (!setCC(ctx, FPU_C_LT_S(elapsed, time)))
    {
        retVoid(ctx);
        return;
    }
    if (setCC(ctx, FPU_C_LT_S(time, elapsed)))
    {
        g.stf(obj + 0xBC, 0.0f);
        retVoid(ctx);
        return;
    }
    const uint32_t parts = obj + 0xD8;
    const uint32_t point = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(parts + g.ld32(obj + 8) * 4)});
    const uint32_t axes = g.ld32(g.ld32(parts + g.ld32(obj + 8) * 4) + 0x40);
    g.stu64(obj + 0xCC, g.ldu64(point));
    g.st32(obj + 0xD4, g.ld32(point + 8));
    float fade = 1.0f;
    if (g.ld32(obj + 0xC4) != 0)
        fade = FPU_SUB_S(1.0f, FPU_DIV_S(g.ldf(obj + 0xC8), g.ldf(obj + 0xBC)));
    const float size = FPU_MUL_S(FPU_MUL_S(g.ldf(obj + 0xB8), fade), fade);
    const int32_t r1 = static_cast<int32_t>(call(rdram, ctx, runtime, 0x281910u) & 0x1FF) - 0x100;
    const int32_t r2 = static_cast<int32_t>(call(rdram, ctx, runtime, 0x281910u) & 0x1FF) - 0x100;
    const float k = asFloat(0x3B800000u); // 1/256
    const float a = FPU_MUL_S(FPU_MUL_S(FPU_CVT_S_W(static_cast<uint32_t>(r1)), k), size);
    const float b = FPU_MUL_S(FPU_MUL_S(FPU_CVT_S_W(static_cast<uint32_t>(r2)), k), size);
    float x = g.ldf(point + 0), y = g.ldf(point + 4), z = g.ldf(point + 8);
    x = FPU_ADD_S(x, FPU_MUL_S(g.ldf(axes + 0x20), a));
    g.stf(point + 0, x);
    y = FPU_ADD_S(y, FPU_MUL_S(g.ldf(axes + 0x24), a));
    g.stf(point + 4, y);
    z = FPU_ADD_S(z, FPU_MUL_S(g.ldf(axes + 0x28), a));
    g.stf(point + 8, z);
    x = FPU_ADD_S(x, FPU_MUL_S(g.ldf(axes + 0x10), b));
    g.stf(point + 0, x);
    y = FPU_ADD_S(y, FPU_MUL_S(g.ldf(axes + 0x14), b));
    g.stf(point + 4, y);
    z = FPU_ADD_S(z, FPU_MUL_S(g.ldf(axes + 0x18), b));
    g.stf(point + 8, z);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0xC8), dt);
    g.stf(obj + 0xC8, ctx->f[0]);
    ret(ctx, static_cast<uint32_t>(r2));
}
