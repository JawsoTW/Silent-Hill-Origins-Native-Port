// 0x1515F8 RunSteps_1515F8(menu): reads the pad ref 0x6CBDA8 (NotifyAndRelease (0x1FF460) on a live one) for the
// buttons, keeps them in 0x3385B8 and takes the newly pressed ones (none while func_1AE480 (0x1AE480) answers
// non-zero). The step list at 0x338500 has 12-byte entries {kind, arg, -} indexed by menu+8. While menu+0x10 is 0 the
// current step's kind 0-3 waits on CycleSelection_151EC0 / StepParityC (0x151F80) / HasFlags120IfSlot (0x152240) /
// CallAndFlip_1521F0 (menu, pressed), storing the answer in menu+0x10. Once it is set, the step ends (kind 0-3:
// Call1F31D0_151F50 / SelectEntryAndRefresh_152148 / Call180F38_152280 / DoNothing_152218 (menu)), menu+0x10 is
// cleared and menu+8 moves on; the next step's kind 0-3 starts with RefreshTable338558 (0x151E28) /
// ClearFieldC_Ret1 (0x151F70) / CallWithSecond_152220 (menu, arg) / RestartState13_1521C0 (menu+0x10 = answer is 0),
// kind 4 with Init1FECD8_701A80 (0x1FF308)(menu). Returns the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1515F8, RunSteps_1515F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    // EE mult: the low 32 bits of the product (sign-extended) in lo and the result register, the high ones in hi
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t kSteps = 0x338500u;
    const auto step = [&]() { return kSteps + mult(g.ld32(menu + 8), 0xC); };

    // the pad buttons: a {ref, answer} pair on the stack
    const uint32_t pair = frame.at(0);
    const uint32_t pad = g.ld32(0x6CBDA8u);
    setReg(ctx, 5, pad);
    g.st32(pair, pad);
    g.st32(pair + 4, 0);
    if (pad != g.ld32(0x701A70u) && g.ld32(pad) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    const uint32_t buttons = g.ld32(pair + 4);
    const uint32_t previous = g.ld32(0x3385B8u);
    g.st32(0x3385B8u, buttons);
    uint32_t pressed = buttons & ~previous;
    if (call(rdram, ctx, runtime, 0x1AE480u) != 0)
        pressed = 0;

    if (g.ld32(menu + 0x10) == 0)
    {
        static const uint32_t kWait[4] = {0x151EC0u, 0x151F80u, 0x152240u, 0x1521F0u};
        const uint32_t kind = g.ld32(step());
        if (kind < 4)
            g.st32(menu + 0x10, call(rdram, ctx, runtime, kWait[kind], {menu, pressed}));
    }
    if (g.ld32(menu + 0x10) == 0)
        return ret(ctx, 0);

    static const uint32_t kEnd[4] = {0x151F50u, 0x152148u, 0x152280u, 0x152218u};
    const uint32_t kind = g.ld32(step());
    if (kind < 4)
        call(rdram, ctx, runtime, kEnd[kind], {menu});
    g.st32(menu + 0x10, 0);
    const uint32_t next = g.ld32(menu + 8) + 1;
    g.st32(menu + 8, next);
    const uint32_t entry = kSteps + mult(next, 0xC);
    uint32_t done;
    switch (g.ld32(entry))
    {
    case 0:
        done = call(rdram, ctx, runtime, 0x151E28u, {menu}) == 0;
        break;
    case 1:
        done = call(rdram, ctx, runtime, 0x151F70u, {menu}) == 0;
        break;
    case 2:
        done = call(rdram, ctx, runtime, 0x152220u, {menu, g.ld32(step() + 4)}) == 0;
        break;
    case 3:
        done = call(rdram, ctx, runtime, 0x1521C0u, {menu}) == 0;
        break;
    case 4:
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF308u, {menu})), retVoid(ctx));
    default:
        return ret(ctx, 0x690000u); // the lui left in v0
    }
    g.st32(menu + 0x10, done);
    ret(ctx, done);
}
