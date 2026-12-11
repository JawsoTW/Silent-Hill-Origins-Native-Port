// 0x11EE28 SetLookA4(obj, x f12, y f13): with copies of the vectors obj->+0xF0 and obj->+0x100 on its stack,
// z = 0x17AC68((*0x33870C)->+0xC, &first, &second, -x in f12, y in f13 as it came); unless obj->+0xA4 == x and
// obj->+0xB4 == y already: obj->+0xA4 = x, +0xAC = z, +0xB0 and +0xA8 = the old +0xA8, +0xB4 = y, +0xB8 = 0;
// returns obj + 0xA4 (f0 = the last field it compared)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x11EE28, SetLookA4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0), y = farg(ctx, 1);
    float z;
    {
        const Frame frame(ctx, 0x50);
        const uint32_t who = g.ld32(g.ld32(0x33870Cu) + 0xC);
        const uint64_t a = g.ldu64(obj + 0xF0);
        const uint32_t a2 = g.ld32(obj + 0xF8);
        g.stu64(frame.at(0), a);
        g.st32(frame.at(8), a2);
        const uint64_t b = g.ldu64(obj + 0x100);
        const uint32_t b2 = g.ld32(obj + 0x108);
        g.stu64(frame.at(0x10), b);
        g.st32(frame.at(0x18), b2);
        ctx->f[12] = FPU_NEG_S(x);
        call(rdram, ctx, runtime, 0x17AC68u, {who, frame.at(0), frame.at(0x10)});
        z = ctx->f[0];
    }
    const float cur = g.ldf(obj + 0xA4);
    const float old = g.ldf(obj + 0xA8);
    ctx->f[0] = cur;
    if (setCC(ctx, FPU_C_EQ_S(x, cur)))
    {
        const float curY = g.ldf(obj + 0xB4);
        ctx->f[0] = curY;
        if (setCC(ctx, FPU_C_EQ_S(y, curY)))
        {
            ret(ctx, obj + 0xA4);
            return;
        }
    }
    g.stf(obj + 0xA4, x);
    g.stf(obj + 0xAC, z);
    g.stf(obj + 0xB0, old);
    g.stf(obj + 0xB4, y);
    g.st32(obj + 0xB8, 0);
    g.stf(obj + 0xA8, old);
    ret(ctx, obj + 0xA4);
}
