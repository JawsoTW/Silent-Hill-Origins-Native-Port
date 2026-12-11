// 0x1084D0 StepLight_1084D0(obj, f12): the float clock +0x24 += f12; a countdown +8 runs out to +0x14 = 1
// (with +0xC = 0) unless +0x10 / +0x14 are set; with +0xC set the countdown restarts at 3 once the clock passes the
// float +0; with +0x10 set the light +0x1C is checked (its method +0x34/+0x1C8 against its +0xBDC): when lit both
// +0x1C and
// +0x18 get the method +0x1B0 and func_1B29C8 (0x1B29C8)(*0x339168, 0, 0), else +0x1B8 and func_1B2A98 (0x1B2A98);
// a set +0x14 then also gets the +0x1B8 pair; +0x10 = +0x14 = 0 and returns 1 (else 0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1084D0, StepLight_1084D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x24);
    ctx->f[1] = FPU_ADD_S(ctx->f[0], ctx->f[12]);
    g.stf(obj + 0x24, ctx->f[1]);
    if (g.ld32(obj + 0x8) != 0)
    {
        const uint32_t left = g.ld32(obj + 0x8) - 1;
        g.st32(obj + 0x8, left);
        if (left == 0 && g.ld32(obj + 0x10) == 0 && g.ld32(obj + 0x14) == 0)
        {
            g.st32(obj + 0xC, 0);
            g.st32(obj + 0x14, 1);
        }
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0xC) != 0)
    {
        ctx->f[0] = g.ldf(obj + 0x0);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
        {
            g.st32(obj + 0xC, 0);
            g.st32(obj + 0x8, 3);
        }
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0x10) != 0)
    {
        {
            const uint32_t who = g.ld32(obj + 0x1C);
            const uint32_t vtable = g.ld32(who + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1C8));
            const uint32_t method = g.ld32(vtable + 0x1CC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {who + delta, who});
        }
        ctx->f[1] = g.ldf(g.ld32(obj + 0x1C) + 0xBDC);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
        {
            {
                const uint32_t who = g.ld32(obj + 0x1C);
                const uint32_t vtable = g.ld32(who + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B0));
                const uint32_t method = g.ld32(vtable + 0x1B4);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {who + delta, who});
            }
            {
                const uint32_t who = g.ld32(obj + 0x18);
                const uint32_t vtable = g.ld32(who + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B0));
                const uint32_t method = g.ld32(vtable + 0x1B4);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {who + delta, who});
            }
            call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 0, 0});
        }
        else
        {
            {
                const uint32_t who = g.ld32(obj + 0x1C);
                const uint32_t vtable = g.ld32(who + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B8));
                const uint32_t method = g.ld32(vtable + 0x1BC);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {who + delta, who});
            }
            {
                const uint32_t who = g.ld32(obj + 0x18);
                const uint32_t vtable = g.ld32(who + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B8));
                const uint32_t method = g.ld32(vtable + 0x1BC);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {who + delta, who});
            }
            call(rdram, ctx, runtime, 0x1B2A98u, {g.ld32(0x339168u)});
        }
    }
    if (g.ld32(obj + 0x14) != 0)
    {
        {
            const uint32_t who = g.ld32(obj + 0x1C);
            const uint32_t vtable = g.ld32(who + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B8));
            const uint32_t method = g.ld32(vtable + 0x1BC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {who + delta, who});
        }
        {
            const uint32_t who = g.ld32(obj + 0x18);
            const uint32_t vtable = g.ld32(who + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B8));
            const uint32_t method = g.ld32(vtable + 0x1BC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {who + delta, who});
        }
        call(rdram, ctx, runtime, 0x1B2A98u, {g.ld32(0x339168u)});
    }
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, 0);
    ret(ctx, 1);
}
