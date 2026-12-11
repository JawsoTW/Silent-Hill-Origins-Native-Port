// 0x16A8C0 HandleMessage_16A8C0(obj, msg): by the message id *msg:
// - obj+0x44: with float 9 at least 1 (GetFloat6BF9A0 (0x17E428)) and the count obj+0x74 (unsigned) not above floats
//   0 + 2 + 1, selects option B (SetFloat6BF9A0 (0x17E440): 0xB = 1, 0xA = 0, 0xC = 0) and reads the ref obj+0x5C,
//   else option A (0xA = 1, 0xB = 0, 0xC = 0) and the ref obj+0x54;
// - obj+0x4C: option C (0xC = 1, 0xA = 0, 0xB = 0) and the ref obj+0x64 (NotifyAndRelease (0x1FF460) on a live one);
// - obj+0x6C: sets obj+0x78 and adds the refs 0x6F8880 / 0x6F8898 to obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260));
// - 0x6F8880 / 0x6F8898: func_1B0930 (0x1B0930)(the word 0x339168, 0xA, 0, 0, 1), clears obj+0x78 and drops both refs.
// Returns the last callee's answer or the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x16A8C0, HandleMessage_16A8C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    const auto getFloat = [&](uint32_t k) {
        call(rdram, ctx, runtime, 0x17E428u, {k});
        return ctx->f[0];
    };
    // one option on (1.0) and the other two off
    const auto choose = [&](uint32_t on, uint32_t off1, uint32_t off2) {
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, 0x17E440u, {on});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x17E440u, {off1});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x17E440u, {off2});
    };
    uint32_t ref;
    if (id == g.ld32(obj + 0x44))
    {
        const float level = getFloat(9);
        const float a = getFloat(0);
        const float b = getFloat(2);
        const float c = getFloat(1);
        // PS2RECOMP-QUIRK: add.s / cvt.s.w / c.le.s go through the recompiler's FPU helpers.
        const float sum = add_s(add_s(a, b), c);
        bool optionB = false;
        if (le_s(1.0f, level))
        {
            // the count as an unsigned int: halved (keeping the low bit) and doubled back when the top bit is set
            const uint32_t count = g.ld32(obj + 0x74);
            float n;
            if (int32_t(count) >= 0)
                n = cvtsw(int32_t(count));
            else
            {
                const float half = cvtsw(int32_t((count >> 1) | (count & 1)));
                n = add_s(half, half);
            }
            optionB = le_s(n, sum);
        }
        if (optionB)
        {
            choose(0xB, 0xA, 0xC);
            ref = g.ld32(obj + 0x5C);
        }
        else
        {
            choose(0xA, 0xB, 0xC);
            ref = g.ld32(obj + 0x54);
        }
    }
    else if (id == g.ld32(obj + 0x4C))
    {
        choose(0xC, 0xA, 0xB);
        ref = g.ld32(obj + 0x64);
    }
    else if (id == g.ld32(obj + 0x6C))
    {
        g.st32(obj + 0x78, 1);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8898u, 0, 0x8000})), retVoid(ctx));
    }
    else
    {
        if (id != g.ld32(0x6F8880u))
        {
            const uint32_t second = g.ld32(0x6F8898u);
            if (id != second)
                return ret(ctx, second);
        }
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0xA, 0, 0, 1});
        g.st32(obj + 0x78, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8898u})), retVoid(ctx));
    }

    if (ref == g.ld32(0x701A70u))
        return ret(ctx, 0x700000u); // the lui left in v0
    if (g.ld32(ref) == 0)
        return ret(ctx, 0);
    const uint32_t pair = frame.at(0);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {pair})), retVoid(ctx));
}
