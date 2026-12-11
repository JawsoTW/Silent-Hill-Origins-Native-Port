// 0x124FF0 ToWorld_124FF0(obj, vec): vec is turned by the 3x3 part of the matrix (+0x40)->+0x10 (rows 0x10 bytes
// apart) and moved by the position func_13C330 (0x13C330)(obj) (read again for each axis), then func_150D68
// (0x150D68)(*0x3384FC, vec), whose result it returns.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x124FF0, ToWorld_124FF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), vec = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t out = frame.at(0);
    const uint32_t m = g.ld32(obj + 0x40) + 0x10;
    const float x = g.ldf(vec), y = g.ldf(vec + 4), z = g.ldf(vec + 8);
    for (uint32_t i = 0; i < 3; ++i)
    {
        const float a = FPU_MUL_S(x, g.ldf(m + 4 * i));
        const float b = FPU_MUL_S(y, g.ldf(m + 0x10 + 4 * i));
        const float c = FPU_MUL_S(z, g.ldf(m + 0x20 + 4 * i));
        g.stf(out + 4 * i, FPU_ADD_S(FPU_ADD_S(a, b), c));
    }
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        ctx->f[1] = g.ldf(pos + 4 * i);
        ctx->f[0] = FPU_ADD_S(g.ldf(out + 4 * i), ctx->f[1]);
        g.stf(vec + 4 * i, ctx->f[0]);
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x150D68u, {g.ld32(0x3384FCu), vec})), retVoid(ctx));
}
