// 0x123B78 Think_123B78(obj): the AI at obj + 0x320: with the current goal g (its list +0x848 at index +0x80C)
// and the mode from the method at vtable +0x1A8 below 10, a target t = func_101BA0 (0x101BA0)(obj, func_1A0828
// (0x1A0828)(ai)) takes the goal's place (or, when obj->+0xD8 entry t (0x60 bytes) has +0x5C set, becomes the other
// choice); when the goal differs from +0x1A0 or the choice differs from +0x1A8: func_123820 (0x123820)(obj, goal, 1,
// 0, 0)
// and the three times from func_102530 (0x102530), func_102540 (0x102540), func_102578 (0x102578) move along (+0x81C
// ->
// +0x820, +0x828 -> +0x82C, +0x824)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x123B78, Think_123B78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t ai = obj + 0x320;
    const uint32_t none = 0xFFFFFFFFu;
    uint32_t goal = g.ld32(g.ld32(ai + 0x848) + g.ld32(ai + 0x80C) * 4);
    uint32_t choice = none;
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1A8));
    const uint32_t method = g.ld32(vtable + 0x1AC);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    setReg(ctx, 5, vtable);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t mode = static_cast<uint32_t>(reg(ctx, 2));
    setReg(ctx, 5, mode);
    setReg(ctx, 2, mode < 10 ? 1u : 0u);
    if (mode < 10)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1A0828u, {ai});
        if (found != 0)
        {
            const uint32_t t = call(rdram, ctx, runtime, 0x101BA0u, {obj, found});
            uint32_t flag = 0;
            if (t < g.ld32(obj + 0xE4))
                flag = g.ld32(g.ld32(obj + 0xD8) + t * 0x60 + 0x5C);
            setReg(ctx, 2, ~t);
            if (flag != 0)
                choice = t;
            else if (t != none)
                goal = t;
        }
    }
    bool act = false;
    if (goal != none)
    {
        setReg(ctx, 2, g.ld32(obj + 0x1A0));
        act = goal != g.ld32(obj + 0x1A0);
    }
    if (!act)
    {
        if (choice == none)
        {
            retVoid(ctx);
            return;
        }
        setReg(ctx, 2, g.ld32(obj + 0x1A8));
        if (choice == g.ld32(obj + 0x1A8))
        {
            retVoid(ctx);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x123820u, {obj, g.ld32(g.ld32(ai + 0x848) + g.ld32(ai + 0x80C) * 4), 1, 0, 0});
    call(rdram, ctx, runtime, 0x102530u, {obj});
    ctx->f[1] = g.ldf(ai + 0x81C);
    g.stf(ai + 0x81C, ctx->f[0]);
    g.stf(ai + 0x820, ctx->f[1]);
    call(rdram, ctx, runtime, 0x102540u, {obj});
    ctx->f[1] = g.ldf(ai + 0x828);
    g.stf(ai + 0x828, ctx->f[0]);
    g.stf(ai + 0x82C, ctx->f[1]);
    call(rdram, ctx, runtime, 0x102578u, {obj});
    g.stf(ai + 0x824, ctx->f[0]);
    retVoid(ctx);
}
