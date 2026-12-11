// 0x11F598 OnMessage_11F598(obj, msg): func_1291D0 (0x1291D0)(obj, msg); for the message *0x6F8880 while
// +0x2DA4 is set: +0x2DA8 -= 2, and when it goes below 0 both are cleared and func_13BBC0 (0x13BBC0)(obj + 0x40,
// +0x104,
// 0) and func_1672B8 (0x1672B8)(+0xEEC, 0) run; then, with +0xEEC set, func_167328 (0x167328)(+0xEEC, f12 = +0x2DA8 /
// 256) and always func_1DD808 (0x1DD808)(+0x104, +0x2DA8), whose result it returns.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11F598, OnMessage_11F598, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1291D0u, {obj, msg});
    const uint32_t want = g.ld32(0x6F8880u);
    if (g.ld32(msg) != want)
    {
        ret(ctx, want);
        return;
    }
    if (g.ld32(obj + 0x2DA4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const int32_t left = static_cast<int32_t>(g.ld32(obj + 0x2DA8)) - 2;
    g.st32(obj + 0x2DA8, static_cast<uint32_t>(left));
    if (left < 0)
    {
        g.st32(obj + 0x2DA8, 0);
        g.st32(obj + 0x2DA4, 0);
        call(rdram, ctx, runtime, 0x13BBC0u, {obj + 0x40, g.ld32(obj + 0x104), 0});
        if (g.ld32(obj + 0xEEC) != 0)
            call(rdram, ctx, runtime, 0x1672B8u, {g.ld32(obj + 0xEEC), 0});
    }
    if (g.ld32(obj + 0xEEC) != 0)
    {
        ctx->f[0] = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(obj + 0x2DA8)));
        ctx->f[12] = FPU_MUL_S(ctx->f[0], asFloat(0x3B800000u)); // 1/256
        call(rdram, ctx, runtime, 0x167328u, {g.ld32(obj + 0xEEC)});
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1DD808u, {g.ld32(obj + 0x104), g.ld32(obj + 0x2DA8)})), retVoid(ctx));
}
