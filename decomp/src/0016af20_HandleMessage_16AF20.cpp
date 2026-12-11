// 0x16AF20 HandleMessage_16AF20(obj, msg): for the id in obj+0x44 it swaps that ref for the refs 0x6F8880 and 0x6F8898
// (ReleaseRef (0x1FEC30) / Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, ref, 0, 0x8000)), sets obj+0x60 and either adds
// obj+0x54 to the list in 0x33870C (AddEntry_17B168 (0x17B168), when obj+0x68 is set) or drives the player in
// 0x6B4120 by the mode obj+0x58: modes 0 / 1 start it (func_1EFC50 (0x1EFC50)(player, mode == 0, 0, 0, 1) when obj+0x54
// is 0, else func_1EFD78 (0x1EFD78)(player, mode == 0, 0, 1); f12 = 1 / obj+0x5C), mode 2 stops it (ResetState1C
// (0x1EFC08) / ResetSend6BF8C0 (0x1EFB90)). For the id in 0x6F8898 or 0x6F8880, once HasNonZero10_6B4120 (0x1EF8E0)
// answers 0, it drops both refs and reads the ref obj+0x4C (NotifyAndRelease (0x1FF460) on a live one). Returns the
// last callee's answer or the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x16AF20, HandleMessage_16AF20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id); // a1 = the id, as HasNonZero10_6B4120 sees it
    const uint32_t refs = obj + 0x38;
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {refs, obj + 0x44});
        call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8880u, 0, 0x8000});
        call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8898u, 0, 0x8000});
        const uint32_t queued = g.ld32(obj + 0x68);
        g.st32(obj + 0x60, 1);
        if (queued != 0)
            return (static_cast<void>(call(rdram, ctx, runtime, 0x17B168u, {g.ld32(0x33870Cu), obj + 0x54})), retVoid(ctx));

        const bool second = g.ld32(obj + 0x54) != 0;
        const int32_t mode = int32_t(g.ld32(obj + 0x58));
        if (mode == 2)
            return (static_cast<void>(call(rdram, ctx, runtime, second ? 0x1EFB90u : 0x1EFC08u, {g.ld32(0x6B4120u)})), retVoid(ctx));
        if (mode > 2)
            return ret(ctx, 2);
        if (mode < 0)
            return ret(ctx, 1);
        // PS2RECOMP-QUIRK: div.s goes through the recompiler's FPU helpers.
        ctx->f[0] = 1.0f;
        ctx->f[12] = div_s(1.0f, g.ldf(obj + 0x5C));
        const uint32_t player = g.ld32(0x6B4120u);
        const uint32_t first = mode == 0 ? 1 : 0;
        if (second)
            return (static_cast<void>(call(rdram, ctx, runtime, 0x1EFD78u, {player, first, 0, 1})), retVoid(ctx));
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1EFC50u, {player, first, 0, 0, 1})), retVoid(ctx));
    }

    if (id != g.ld32(0x6F8898u) && id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u); // the lui left in v0
    const uint32_t busy = call(rdram, ctx, runtime, 0x1EF8E0u);
    if (busy != 0)
        return ret(ctx, busy);
    call(rdram, ctx, runtime, 0x1FEC30u, {refs, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {refs, 0x6F8880u});
    const uint32_t ref = g.ld32(obj + 0x4C);
    if (ref == g.ld32(0x701A70u))
        return ret(ctx, 0x700000u); // the lui left in v0
    if (g.ld32(ref) == 0)
        return ret(ctx, 0);
    const uint32_t pair = frame.at(0);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {pair})), retVoid(ctx));
}
