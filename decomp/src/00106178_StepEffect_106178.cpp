// 0x106178 StepEffect_106178(obj, f12): for the effect +0x4BC (not -1; entries 0x78 bytes, handle at +0x70) by
// the state +0x4B8: 1 moves to 2; 2 sets the speed func_27EE88 (0x27EE88)(handle, f12 times the float +0x4C0); 3
// stops
// it: func_27F1C0 (0x27F1C0)(h, 0, 0), func_27EBF0 (0x27EBF0)(h, 0), h->+0x48 = the word at h + *0x6B386C + 8 (which
// is
// cleared), the func_27E428 (0x27E428)(h->+0x18) words at func_27F108 (0x27F108)(h) are cleared and +0x18's +0x58 is
// freed (func_24CD58 (0x24CD58)), func_105B48 (0x105B48)(h) and +0x4B8 = 0. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x106178, StepEffect_106178, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = ctx->f[12];
    const uint32_t index = g.ld32(obj + 0x4BC);
    if (index == 0xFFFFFFFFu)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t state = g.ld32(obj + 0x4B8);
    const uint32_t entry = index * 0x78;
    const uint32_t handle = g.ld32(obj + entry + 0x70);
    if (state == 0 || handle == 0)
    {
        ret(ctx, 0x78);
        return;
    }
    if (state == 2)
    {
        ctx->f[12] = FPU_MUL_S(ctx->f[0], g.ldf(obj + 0x4C0));
        (static_cast<void>(call(rdram, ctx, runtime, 0x27EE88u, {handle})), retVoid(ctx));
        return;
    }
    if (static_cast<int32_t>(state) < 3)
    {
        if (state == 1)
            g.st32(obj + 0x4B8, 2);
        ret(ctx, 1);
        return;
    }
    if (state != 3)
    {
        ret(ctx, 3);
        return;
    }
    const uint32_t h = g.ld32(obj + entry + 4 + 0x6C);
    if (h == 0)
    {
        g.st32(obj + 0x4B8, 0);
        ret(ctx, obj + entry + 4);
        return;
    }
    call(rdram, ctx, runtime, 0x27F1C0u, {h, 0, 0});
    call(rdram, ctx, runtime, 0x27EBF0u, {h, 0});
    const uint32_t slot = h + g.ld32(0x6B386Cu);
    g.st32(h + 0x48, g.ld32(slot + 8));
    g.st32(slot + 8, 0);
    const uint32_t sub = g.ld32(h + 0x18);
    if (sub != 0)
    {
        const uint32_t n = call(rdram, ctx, runtime, 0x27E428u, {sub});
        const uint32_t words = call(rdram, ctx, runtime, 0x27F108u, {h});
        for (uint32_t i = 0; i < n; ++i)
            g.st32(words + 4 * i, 0);
        if (g.ld32(sub + 0x58) != 0)
        {
            call(rdram, ctx, runtime, 0x24CD58u, {g.ld32(sub + 0x58)});
            g.st32(sub + 0x58, 0);
        }
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x105B48u, {h});
    g.st32(obj + 0x4B8, 0);
    ret(ctx, v0);
}
