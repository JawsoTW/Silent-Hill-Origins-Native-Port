// 0x132340 PickStickDirectionAnim(obj, out): *out = -1; unless bit 19 of obj->+0xB5C is set returns 0; the
// direction is 0 (none), 1 / 2 for obj->+0x1A5C over 0.2 / under -0.2, 3 / 4 for obj->+0x1A60 (the later test
// wins); obj->+0x1A70 = FindByName32_804 (0x1A0920)(obj + 0x320, the name at 0x338390[dir]); obj->+0x1A7C += 1/30;
// obj->+0x1A68 = FindEntry60ByName (0x101BA0)(obj, the name at 0x3383A8[dir]); returns 1 there when that is
// obj->+0x1A0 or obj->+0x1A4; else *out = it (when obj->+0x1A78 is not 1 or the timer is over 0.2), the timer is
// cleared, Clear20At870 (0x1A0340)(obj + 0x320), obj->+0x1A74 = 0, obj->+0x1A78 = (dir == 0); returns 1
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x132340, PickStickDirectionAnim, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t anim = obj + 0x320;
    const float dead = asFloat(0x3E4CCCCDu), negDead = asFloat(0xBE4CCCCDu);
    g.st32(out, 0xFFFFFFFFu);
    if (((static_cast<int32_t>(g.ld32(anim + 0x83C)) >> 19) & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t dir = 0;
    float stick = g.ldf(obj + 0x1A5C);
    if (setCC(ctx, FPU_C_LT_S(dead, stick)))
        dir = 1;
    if (setCC(ctx, FPU_C_LT_S(stick, negDead)))
        dir = 2;
    stick = g.ldf(obj + 0x1A60);
    if (setCC(ctx, FPU_C_LT_S(dead, stick)))
        dir = 3;
    if (setCC(ctx, FPU_C_LT_S(stick, negDead)))
        dir = 4;
    const uint32_t v = call(rdram, ctx, runtime, 0x1A0920u, {anim, g.ld32(0x338390u + dir * 4)});
    const float timer = g.ldf(obj + 0x1A7C);
    g.st32(obj + 0x1A70, v);
    g.stf(obj + 0x1A7C, FPU_ADD_S(timer, asFloat(0x3D088889u)));
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(0x3383A8u + dir * 4));
    call(rdram, ctx, runtime, 0x101BA0u);
    const uint64_t found = reg64(ctx, 2);
    g.st32(obj + 0x1A68, static_cast<uint32_t>(found));
    if (static_cast<uint64_t>(sext(g.ld32(obj + 0x1A0))) == found || static_cast<uint64_t>(sext(g.ld32(obj + 0x1A4))) == found)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(obj + 0x1A78) != 1 || setCC(ctx, FPU_C_LT_S(dead, g.ldf(obj + 0x1A7C))))
        g.st32(out, static_cast<uint32_t>(found));
    g.st32(obj + 0x1A7C, 0);
    call(rdram, ctx, runtime, 0x1A0340u, {anim});
    g.st32(obj + 0x1A74, 0);
    g.st32(obj + 0x1A78, dir == 0 ? 1u : 0u);
    ret(ctx, 1);
}
