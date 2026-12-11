// 0x1BCAB8 NextStep_1BCAB8(obj): the step index at +0x2C moves on; when the new step's kind (words at +0x20) is 6, or
// 4 while +4 is set, the index goes back and the sound *0x6B43B0 plays, otherwise *0x6B4398 plays. A sound plays
// (0x1FF460 on {sound, 0}) unless it is the current one (*0x701A70) or its first word is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BCAB8, NextStep_1BCAB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's save, which 0x1FF460 sees next to {sound, 0}
    const uint32_t old = g.ld32(obj + 0x2Cu);
    const uint32_t step = old + 1u;
    g.st32(obj + 0x2Cu, step);
    const uint32_t kind = g.ld32(obj + (step << 2) + 0x1Cu);
    uint32_t sound;
    if (kind == 6 || (kind == 4 && g.ld32(obj + 4u) != 0))
    {
        g.st32(obj + 0x2Cu, old);
        sound = g.ld32(0x6B43B0u);
    }
    else
        sound = g.ld32(0x6B4398u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    setReg(ctx, 6, old);
    setReg(ctx, 3, g.ld32(0x701A70u));
    if (sound != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4u), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
        }
    }
    retVoid(ctx);
}
