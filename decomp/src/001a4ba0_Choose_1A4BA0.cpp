// 0x1A4BA0 Choose_1A4BA0(table, _, base): rec = base + 0x1510; with rec+0x1290 and rec+0x1294 set and the timer at
// rec+0x1348 not above 0: p = 0x1A4C78(table, rec); when found, 0x1A1768(rec, 1, 0x13C330(p)), the old pick at
// rec+0x1350 loses one use (+0x58, not below 0), p becomes the pick and gains one.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A4BA0, Choose_1A4BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rec = arg(ctx, 2) + 0x1510u;
    setReg(ctx, 2, g.ld32(rec + 0x1290u));
    setReg(ctx, 3, 0);
    if (g.ld32(rec + 0x1290u) != 0)
    {
        setReg(ctx, 2, g.ld32(rec + 0x1294u));
        setReg(ctx, 3, g.ld32(rec + 0x1294u) != 0 ? 1u : 0u);
    }
    if (g.ld32(rec + 0x1290u) == 0 || g.ld32(rec + 0x1294u) == 0)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = 0.0f;
    const bool waiting = FPU_C_OLT_S(0.0f, g.ldf(rec + 0x1348u));
    setReg(ctx, 2, waiting ? 1u : 0u);
    if (waiting)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t pick = call(rdram, ctx, runtime, 0x1A4C78u, {arg(ctx, 0), rec});
    if (pick == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t id = call(rdram, ctx, runtime, 0x13C330u, {pick});
    call(rdram, ctx, runtime, 0x1A1768u, {rec, 1, id});
    const uint32_t old = g.ld32(rec + 0x1350u);
    setReg(ctx, 3, old);
    if (old != 0)
    {
        const uint32_t uses = g.ld32(old + 0x58u) - 1u;
        setReg(ctx, 2, uses);
        g.st32(old + 0x58u, uses);
        if (static_cast<int32_t>(uses) < 0)
            g.st32(old + 0x58u, 0);
    }
    g.st32(rec + 0x1350u, pick);
    setReg(ctx, 2, g.ld32(pick + 0x58u) + 1u);
    g.st32(pick + 0x58u, g.ld32(pick + 0x58u) + 1u);
    retVoid(ctx);
}
