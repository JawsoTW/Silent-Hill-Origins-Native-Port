// 0x1324D8 PickTarget_1324D8(obj): picks the enemy the player aims at (+0x153C). Unless obj's +0x44 method +0x80
// says it keeps the current one, every enemy in the global list (IsGlobal3390A0Set_1A4760 (0x1A4760),
// GetGlobal_1A47B0 (0x1A47B0): a count at +8, then the enemies, copied into a local list) that is alive (its +0x40
// method +0x160), targetable (+0x2D1C, its +0x84 method +0xB0 and its +0x30 method +0x48), nearer than its range
// (+0x2D40) and inside the player's view cone (the facing, GetPart30_13C3C0 (0x13C3C0), against its cone +0x2D44) is
// a
// choice; the nearest choice (closer than the distance at 0x68DE08) becomes the target, unless the current target is
// still a choice (then it is kept). With a target the aim slot +0x1610 is set in +0x320 (GetOrAddNamedSlot1_19FF28
// (0x19FF28); first cleared). Returns what the game leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1324D8, PickTarget_1324D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xE0);
    const uint32_t list = frame.at(0), there = frame.at(0x30), here = frame.at(0x40), dir = frame.at(0x50);
    const uint32_t gap = frame.at(0x60);
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1610, 0});
    const uint32_t vtable0 = g.ld32(obj + 0x44 + 0x4);
    const int32_t delta0 = static_cast<int16_t>(g.ld16(vtable0 + 0x80));
    const uint32_t method0 = g.ld32(vtable0 + 0x84);
    setReg(ctx, 3, vtable0);
    setReg(ctx, 2, method0);
    setReg(ctx, 5, obj + 0x44);
    const bool yes0 = call(rdram, ctx, runtime, method0, {obj + 0x44 + delta0}) != 0;
    if (yes0 && g.ld32(obj + 0x153C) != 0)
    {
        ret(ctx, g.ld32(obj + 0x153C));
        return;
    }
    // the local list: +0 the index, +4 the count, +8 the enemies
    call(rdram, ctx, runtime, 0x3124F4u, {list, 0, 0x2C});
    float best = g.ldf(0x68DE08u);
    uint32_t chosen = 0;
    bool replace = true;
    if (call(rdram, ctx, runtime, 0x1A4760u) != 0)
    {
        const uint32_t enemies = call(rdram, ctx, runtime, 0x1A47B0u);
        setReg(ctx, 5, 0);
        const uint32_t n = g.ld32(enemies + 8);
        g.st32(list + 4, n);
        if (n != 0)
            for (uint32_t i = 0; i < g.ld32(list + 4); ++i)
                g.st32(list + 8 + 4 * i, g.ld32(enemies + 0xC + 4 * i));
    }
    auto enemy = [&]() { return g.ld32(list + 8 + 4 * g.ld32(list)); };
    while (g.ld32(list) != g.ld32(list + 4))
    {
        do
        {
            const uint32_t body = enemy() + 0x40;
            const uint32_t vtable1 = g.ld32(body + 0x34);
            const int32_t delta1 = static_cast<int16_t>(g.ld16(vtable1 + 0x160));
            const uint32_t method1 = g.ld32(vtable1 + 0x164);
            setReg(ctx, 3, vtable1);
            setReg(ctx, 2, method1);
            setReg(ctx, 5, delta1);
            const bool yes1 = call(rdram, ctx, runtime, method1, {body + delta1}) != 0;
            if (!yes1 || g.ld32(enemy() + 0x2D1C) == 0)
                break;
            const uint32_t part = enemy() + 0x84;
            const uint32_t vtable2 = g.ld32(part + 0x4);
            const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xB0));
            const uint32_t method2 = g.ld32(vtable2 + 0xB4);
            setReg(ctx, 3, vtable2);
            setReg(ctx, 2, method2);
            setReg(ctx, 5, part);
            const bool yes2 = call(rdram, ctx, runtime, method2, {part + delta2}) != 0;
            if (!yes2)
                break;
            const uint32_t self = enemy();
            const uint32_t vtable3 = g.ld32(self + 0x30);
            const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x48));
            const uint32_t method3 = g.ld32(vtable3 + 0x4C);
            setReg(ctx, 3, vtable3);
            setReg(ctx, 2, method3);
            setReg(ctx, 5, self);
            const bool yes3 = call(rdram, ctx, runtime, method3, {self + delta3}) != 0;
            if (!yes3)
                break;
            const uint32_t e = enemy();
            const float range = g.ldf(e + 0x2D40), cone = g.ldf(e + 0x2D44);
            const uint32_t p = call(rdram, ctx, runtime, 0x13C330u, {e + 0x40});
            g.stu64(there, g.ldu64(p));
            g.st32(there + 8, g.ld32(p + 8));
            const uint32_t q = call(rdram, ctx, runtime, 0x13C330u, {obj});
            g.stu64(here, g.ldu64(q));
            g.st32(here + 8, g.ld32(q + 8));
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(gap + c, FPU_SUB_S(g.ldf(there + c), g.ldf(here + c)));
            g.stu64(dir, g.ldu64(gap));
            setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(gap + 4)) << 32 | g.ld32(gap)); // a3: left from the copy
            g.st32(dir + 8, g.ld32(gap + 8));
            const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
            ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
            const float dist = FPU_SQRT_S(ctx->f[0]);
            if (!setCC(ctx, FPU_C_LT_S(dist, range)))
                break;
            call(rdram, ctx, runtime, 0x1190B0u, {dir, dir});
            ctx->f[1] = FPU_SQRT_S(ctx->f[0]);
            float k = ctx->f[1];
            if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[1])))
                k = FPU_DIV_S(1.0f, ctx->f[1]);
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(dir + c, FPU_MUL_S(g.ldf(dir + c), k));
            const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
            const float fx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(facing + 0));
            const float fy = FPU_MUL_S(g.ldf(dir + 4), g.ldf(facing + 4));
            ctx->f[0] = FPU_MUL_S(g.ldf(dir + 8), g.ldf(facing + 8));
            if (!setCC(ctx, FPU_C_LE_S(cone, FPU_ADD_S(FPU_ADD_S(fx, fy), ctx->f[0]))))
                break;
            if (setCC(ctx, FPU_C_LT_S(dist, best)))
            {
                best = dist;
                chosen = enemy();
            }
            if (enemy() == g.ld32(obj + 0x153C))
                replace = false;
        } while (false);
        if (!replace)
            break;
        const uint32_t index = g.ld32(list);
        if (index < g.ld32(list + 4))
            g.st32(list, index + 1);
    }
    if (replace)
        g.st32(obj + 0x153C, chosen);
    if (g.ld32(obj + 0x153C) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1610, 1});
    retVoid(ctx);
}
