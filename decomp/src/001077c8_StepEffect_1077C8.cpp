// 0x1077C8 StepEffect_1077C8(effect, motion): with a motion speed (+0x18) and func_203480 (0x203480) allowing
// it, the effect (when not yet started, +0x34, and its model +0x20 has the part found with func_255168 (0x255168)(..,
// 0x107D78, &found)) steps by step = motion +8 * +0x24: its method +0x38/+0x30 runs, then for model +0x20: in mode 1
// (+0x18) the motion +0x1C advances (func_275930 (0x275930), func_250BC8 (0x250BC8)), the model follows the player's
// view (func_1DEDE0 (0x1DEDE0)) and steps (func_1DBEA8 (0x1DBEA8), func_1DBDD8 (0x1DBDD8)), the trail +0x30 too
// (func_1ED700
// (0x1ED700)) when +0x2C, and the time +0x28 grows; once time + step reaches the motion's length ((+0x1C)->+0x20->+0
// ->+0xC) it ends with func_1074A0 (0x1074A0)(effect, the length for kinds 2 and 3, else 0). In mode 0 only the steps
// flagged by +0 / +4 and the trail (with 0) run. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1077C8, StepEffect_1077C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t effect = arg(ctx, 0), motion = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t found = frame.at(4);
    if (g.ld32(motion + 0x18) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x203480u, {effect});
    if (v0 == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(effect + 0x34) == 0)
    {
        const uint32_t model = g.ld32(effect + 0x20);
        if (model != 0)
        {
            g.st32(found, 0);
            v0 = call(rdram, ctx, runtime, 0x255168u, {model, 0x107D78u, found});
            if (g.ld32(found) == 0)
            {
                ret(ctx, v0);
                return;
            }
        }
        else
            setReg(ctx, 5, 0x100000u); // a1: set in the branch's delay slot
    }
    ctx->f[1] = g.ldf(motion + 0x24);
    ctx->f[0] = g.ldf(motion + 8);
    const float step = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    const uint32_t vtable2 = g.ld32(effect + 0x38);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x30));
    const uint32_t method2 = g.ld32(vtable2 + 0x34);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {effect + delta2});
    v0 = reg(ctx, 2);
    const uint32_t model = g.ld32(effect + 0x20);
    setReg(ctx, 4, model);
    if (model == 0)
    {
        ret(ctx, v0);
        return;
    }
    const uint32_t mode = g.ld32(effect + 0x18);
    if (mode == 1)
    {
        const uint32_t anim = g.ld32(effect + 0x1C);
        if (anim != 0)
        {
            ctx->f[12] = step;
            call(rdram, ctx, runtime, 0x275930u, {g.ld32(anim + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(effect + 0x1C)});
        }
        const uint32_t player = call(rdram, ctx, runtime, 0x1D8030u);
        const uint32_t view = g.ld32(g.ld32(player + 0xC) + 4);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(effect + 0x20) + 4), view});
        ctx->f[12] = step;
        call(rdram, ctx, runtime, 0x1DBEA8u, {g.ld32(effect + 0x20)});
        ctx->f[12] = step;
        call(rdram, ctx, runtime, 0x1DBDD8u, {g.ld32(effect + 0x20)});
        const uint32_t trail = g.ld32(effect + 0x30);
        if (trail != 0)
        {
            ctx->f[12] = step;
            if (g.ld32(effect + 0x2C) != 0)
            {
                ctx->f[13] = step;
                call(rdram, ctx, runtime, 0x1ED700u, {trail});
            }
        }
        ctx->f[0] = FPU_ADD_S(g.ldf(effect + 0x28), step);
        ctx->f[1] = 0.0f;
        ctx->f[12] = FPU_ADD_S(ctx->f[0], step);
        g.stf(effect + 0x28, ctx->f[0]);
        // the motion's length, when there is one
        auto length = [&]() {
            uint32_t at = g.ld32(effect + 0x1C);
            v0 = at;
            if (at == 0)
                return false;
            at = g.ld32(at + 0x20);
            v0 = at;
            if (at == 0)
                return false;
            at = g.ld32(at);
            v0 = at;
            return at != 0;
        };
        if (length())
            ctx->f[1] = g.ldf(v0 + 0xC);
        if (!setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[12])))
        {
            ret(ctx, v0);
            return;
        }
        ctx->f[12] = 0.0f;
        if (g.ld32(effect + 0x14) - 2 < 2 && length())
            ctx->f[12] = g.ldf(v0 + 0xC);
        (static_cast<void>(call(rdram, ctx, runtime, 0x1074A0u, {effect})), retVoid(ctx));
        return;
    }
    if (mode != 0)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(effect + 0) != 0)
    {
        ctx->f[12] = step;
        v0 = call(rdram, ctx, runtime, 0x1DBEA8u, {model});
    }
    v0 = g.ld32(effect + 4);
    if (v0 != 0)
    {
        ctx->f[12] = step;
        v0 = call(rdram, ctx, runtime, 0x1DBDD8u, {g.ld32(effect + 0x20)});
    }
    const uint32_t trail = g.ld32(effect + 0x30);
    setReg(ctx, 4, trail);
    if (trail == 0)
    {
        ret(ctx, v0);
        return;
    }
    v0 = g.ld32(effect + 0x2C);
    if (v0 == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = 0.0f;
    ctx->f[13] = step;
    (static_cast<void>(call(rdram, ctx, runtime, 0x1ED700u, {trail})), retVoid(ctx));
}
