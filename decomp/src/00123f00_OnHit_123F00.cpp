// 0x123F00 OnHit_123F00(obj, motion, point, hit, noReact): the player is hit at point by hit (+0 the attacker
// words, +4 flags). Unless obj is busy (+0xF54 not 2, or +0xF68 set; that is returned), obj's method +0x2A0 runs, the
// point goes to +0xBE4 and hit's first 8 bytes to +0xF78. The side hit is from behind (the flat direction to the
// point
// against the facing under -0.7, GetPart30_13C3C0 (0x13C3C0)) or FacesDirection_126718 (0x126718) /
// SideOfAxes_126770 (0x126770) (flag 0x200) of +0xE00. Unless flag 0x20 the hit sounds +0xEB8 (and +0xEBC with flag
// 0x400) play at the point (CallOnMain3_10F1F0 (0x10F1F0) in +0x310). Whether obj reacts comes from its +0x44 methods
// +0x90 / +0x70 and its method +0x180 (with flag 0x400; flag 0x10 turns it round), always with noReact; a hit that
// only
// knocks calls Settle_1270E0 (0x1270E0). A reaction marks +0xDE8 / +0xDE4 (by +0xBB8) when +0xC94 is set, else obj's
// method +0x158 picks the reaction motion for {motion, hit's word 1} and the side, and method +0xB0 plays it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x123F00, OnHit_123F00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), motion = arg(ctx, 1), point = arg(ctx, 2), hit = arg(ctx, 3);
    const uint32_t noReact = arg(ctx, 4); // t0
    const Frame frame(ctx, 0xA0);
    const uint32_t dir = frame.at(0), pick = frame.at(0x10);
    const uint32_t state = g.ld32(obj + 0xF54) ^ 2;
    if (state != 0)
    {
        ret(ctx, state);
        return;
    }
    if (g.ld32(obj + 0xF68) != 0)
    {
        ret(ctx, g.ld32(obj + 0xF68));
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2A0));
    const uint32_t method = g.ld32(vtable + 0x2A4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    g.stu64(obj + 0xBE4, g.ldu64(point));
    g.st32(obj + 0xBEC, g.ld32(point + 8));
    g.stu64(obj + 0xF78, g.ldu64(hit));
    g.stu64(dir, g.ldu64(point));
    g.st32(dir + 8, g.ld32(point + 8));
    setReg64(ctx, 5, g.ldu64(point));
    setReg(ctx, 6, g.ld32(point + 8));
    const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {obj});
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(dir + c, FPU_SUB_S(g.ldf(dir + c), g.ldf(at + c)));
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
    ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
    float k = ctx->f[1];
    if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
        k = FPU_DIV_S(1.0f, ctx->f[1]);
    for (uint32_t c = 0; c < 0xC; c += 4)
        g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
    const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
    const float xx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(facing + 0)), yy = FPU_MUL_S(g.ldf(dir + 4), g.ldf(facing + 4));
    ctx->f[0] = FPU_ADD_S(FPU_ADD_S(xx, yy), FPU_MUL_S(g.ldf(dir + 8), g.ldf(facing + 8)));
    uint32_t side = 1;
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], asFloat(0xBF333333u)))) // -0.7: from behind
    {
        side = call(rdram, ctx, runtime, 0x126718u, {obj, obj + 0xE00});
        if (g.ld32(hit + 4) & 0x200)
            side = call(rdram, ctx, runtime, 0x126770u, {obj, obj + 0xE00});
    }
    if ((g.ld32(hit + 4) & 0x20) == 0)
    {
        call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0xEB8), point});
        if (g.ld32(hit + 4) & 0x400)
            call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x310, g.ld32(obj + 0xEBC), point});
    }
    bool react = false, knock = false;
    if (noReact != 0)
    {
        react = true;
    }
    else
    {
        const uint32_t parts = obj + 0x44;
        const uint32_t vtable2 = g.ld32(parts + 0x4);
        const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x90));
        const uint32_t method2 = g.ld32(vtable2 + 0x94);
        setReg(ctx, 3, vtable2);
        setReg(ctx, 2, method2);
        call(rdram, ctx, runtime, method2, {parts + delta2});
        const uint32_t answer2 = reg(ctx, 2);
        bool blocked = answer2 != 0;
        if (!blocked)
        {
            const uint32_t vtable3 = g.ld32(parts + 0x4);
            const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x70));
            const uint32_t method3 = g.ld32(vtable3 + 0x74);
            setReg(ctx, 3, vtable3);
            setReg(ctx, 2, method3);
            call(rdram, ctx, runtime, method3, {parts + delta3});
            const uint32_t answer3 = reg(ctx, 2);
            blocked = answer3 != 0;
        }
        if ((g.ld32(hit + 4) & 0x400) == 0)
        {
            if (blocked)
                knock = true;
            else
                react = true;
        }
        else
        {
            bool turn = false;
            if (!blocked)
            {
                const uint32_t vtable4 = g.ld32(obj + 0x34);
                const int32_t delta4 = static_cast<int16_t>(g.ld16(vtable4 + 0x180));
                const uint32_t method4 = g.ld32(vtable4 + 0x184);
                setReg(ctx, 3, vtable4);
                setReg(ctx, 2, method4);
                call(rdram, ctx, runtime, method4, {obj + delta4});
                const uint32_t answer4 = reg(ctx, 2);
                turn = answer4 != 0;
            }
            const bool round = (g.ld32(hit + 4) & 0x10) != 0;
            if (turn)
            {
                if (round)
                    react = true;
                else
                    knock = true;
            }
            else if (round)
            {
                knock = true;
            }
        }
    }
    if (knock)
    {
        call(rdram, ctx, runtime, 0x1270E0u, {obj});
        retVoid(ctx);
        return;
    }
    if (!react)
    {
        ret(ctx, 0);
        return;
    }
    g.stu64(pick, g.ldu64(hit));
    g.st32(pick, motion);
    if (g.ld32(obj + 0xC94) != 0)
    {
        g.st32(obj + (g.ld32(obj + 0xBB8) != 0 ? 0xDE4 : 0xDE8), 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t vtable5 = g.ld32(obj + 0x34);
    const int32_t delta5 = static_cast<int16_t>(g.ld16(vtable5 + 0x158));
    const uint32_t method5 = g.ld32(vtable5 + 0x15C);
    setReg(ctx, 3, vtable5);
    setReg(ctx, 2, method5);
    call(rdram, ctx, runtime, method5, {obj + delta5, pick, side});
    const uint32_t answer5 = reg(ctx, 2);
    if (answer5 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t vtable6 = g.ld32(obj + 0x34);
    const int32_t delta6 = static_cast<int16_t>(g.ld16(vtable6 + 0xB0));
    const uint32_t method6 = g.ld32(vtable6 + 0xB4);
    setReg(ctx, 3, vtable6);
    setReg(ctx, 2, method6);
    call(rdram, ctx, runtime, method6, {obj + delta6, answer5});
    retVoid(ctx);
}
