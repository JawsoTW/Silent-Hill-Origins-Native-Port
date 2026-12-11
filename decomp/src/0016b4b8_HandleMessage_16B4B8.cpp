// 0x16B4B8 HandleMessage_16B4B8(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj, msg), then by the message id:
// - obj+0x44's: takes the refs 0x6F8880 / 0x6F8898 into obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)(.., 0, 0x8000)),
//   then SetFade_16BB70 (0x16BB70)(obj, 1) when +0x5C is set, else Update_16BC10 (0x16BC10)(obj).
// - 0x6F8880's or 0x6F8898's: while +0x68 is set and HasNonZero10_6B4120 (0x1EF8E0) says 0, it resets the sender
//   (ResetSend6BF8C0 (0x1EFB90)(the word 0x6B4120)); if the state 0x339168+0x150 is not 0x1B it calls SetField2C
//   (0x17BB88)(the word 0x33870C, 0) and sets +0x8C, else clears a set +0x8C (SetField2C(.., 1) first), clears
//   +0x68 and calls Update_16BC10 when +0x6C is set. Otherwise: when IsSet_180F90 (0x180F90) and +0x80 is set and
//   PollFlags74 (0x16BCE8)(obj) says so, Get_180F38 (0x180F38) and Stop_16B7F0 (0x16B7F0)(obj); when IsSet_180F90
//   says 0 (asked again) and +0x70 is set, Stop_16B7F0(obj).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16B4B8, HandleMessage_16B4B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8898u, 0, 0x8000});
        if (g.ld32(obj + 0x5C) != 0)
            return (static_cast<void>(call(rdram, ctx, runtime, 0x16BB70u, {obj, 1})), retVoid(ctx));
        return (static_cast<void>(call(rdram, ctx, runtime, 0x16BC10u, {obj})), retVoid(ctx));
    }
    if (id != g.ld32(0x6F8880u) && id != g.ld32(0x6F8898u))
        return ret(ctx, 0x700000u);
    if (g.ld32(obj + 0x68) != 0 && call(rdram, ctx, runtime, 0x1EF8E0u) == 0)
    {
        call(rdram, ctx, runtime, 0x1EFB90u, {g.ld32(0x6B4120u)});
        const uint32_t state = g.ld32(0x339168u);
        if (g.ld32(state + 0x150) != 0x1B)
        {
            call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 0});
            g.st32(obj + 0x8C, 1);
            return ret(ctx, 1);
        }
        if (g.ld32(obj + 0x8C) != 0)
        {
            call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 1});
            g.st32(obj + 0x8C, 0);
        }
        const uint32_t update = g.ld32(obj + 0x6C);
        g.st32(obj + 0x68, 0);
        if (update == 0)
            return ret(ctx, 0);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x16BC10u, {obj})), retVoid(ctx));
    }
    if (call(rdram, ctx, runtime, 0x180F90u) != 0)
    {
        if (g.ld32(obj + 0x80) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x16BCE8u, {obj}) == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x180F38u);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x16B7F0u, {obj})), retVoid(ctx));
    }
    const uint32_t set = call(rdram, ctx, runtime, 0x180F90u);
    if (set != 0)
        return ret(ctx, set);
    if (g.ld32(obj + 0x70) == 0)
        return ret(ctx, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x16B7F0u, {obj})), retVoid(ctx));
}
