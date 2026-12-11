// 0x1CA8D0 StepSelector_1CA8D0(sel, back, step): with step set, starts the turn sound (method 0x50 of *(+0x268),
// vtable +0x34, with 2), +0x3B0 = 0, +0x398 = 1 and moves the next choice +0x3AC one from the current +0x3A8 (back:
// down, wrapping 0 to 3; else up, wrapping 4 to 0). Else plays it with 1, +0x3C0 = 0, +0x3B4 = 1, and starts the
// slide: +0x3B8 = the current choice's position (+0x2E8, 0x28 bytes each), +0x3BC = that minus 120 (back: plus).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1CA8D0, StepSelector_1CA8D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sel = arg(ctx, 0), back = arg(ctx, 1), step = arg(ctx, 2);
    auto sound = [&](uint32_t value, int fnReg, int objReg)
    {
        const uint32_t m = g.ld32(sel + 0x268u);
        const uint32_t vtable = g.ld32(m + 0x34u);
        const uint32_t fn = g.ld32(vtable + 0x54u);
        setReg(ctx, fnReg, fn);
        setReg(ctx, objReg, m);
        call(rdram, ctx, runtime, fn, {m + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x50u)))), value});
    };
    if (step != 0)
    {
        sound(2, 3, 6);
        g.st32(sel + 0x3B0u, 0);
        g.st32(sel + 0x398u, 1);
        if (back != 0)
        {
            int32_t next = static_cast<int32_t>(g.ld32(sel + 0x3A8u)) - 1;
            g.st32(sel + 0x3ACu, static_cast<uint32_t>(next));
            if (next < 0)
            {
                next = 3;
                g.st32(sel + 0x3ACu, 3);
            }
            ret(ctx, static_cast<uint32_t>(next));
            return;
        }
        const int32_t next = static_cast<int32_t>(g.ld32(sel + 0x3A8u)) + 1;
        g.st32(sel + 0x3ACu, static_cast<uint32_t>(next));
        setReg(ctx, 3, next < 4 ? 1u : 0u);
        if (next >= 4)
            g.st32(sel + 0x3ACu, 0);
        ret(ctx, static_cast<uint32_t>(next));
        return;
    }
    sound(1, 6, 3);
    const uint32_t row = g.ld32(sel + 0x3C8u) * 0x28u;
    g.st32(sel + 0x3C0u, 0);
    g.st32(sel + 0x3B4u, 1);
    const uint32_t at = sel + 0x2E8u + row;
    g.st32(sel + 0x3B8u, g.ld32(at));
    ctx->f[1] = 120.0f;
    ctx->f[0] = back != 0 ? FPU_ADD_S(g.ldf(at), 120.0f) : FPU_SUB_S(g.ldf(at), 120.0f);
    g.stf(sel + 0x3BCu, ctx->f[0]);
    setReg(ctx, 3, row);
    setReg(ctx, 4, 1);
    ret(ctx, at);
}
