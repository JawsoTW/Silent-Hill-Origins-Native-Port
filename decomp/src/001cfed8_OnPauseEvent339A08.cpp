// 0x1CFED8 OnPauseEvent339A08(event): an event handler; returns 0. When the flag at 0x339A08 is clear and event is 2:
// the flag is set, the pending send of the object at 0x6B43B8 is made, then 0x1CFCD8(). When the flag is set and
// event is 0: the same with the object at 0x6F86C0, then 0x1CFBD0(). (The send: if the object is not the one at
// 0x701A70 and its first word is set, 0x1FF460(&{obj, 0}, obj) with the record on the stack.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CFED8, OnPauseEvent339A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const uint64_t event = reg64(ctx, 4);
    setReg(ctx, 6, 0x340000u);
    const bool paused = g.ld32(0x339A08u) != 0;
    if (paused ? event != 0 : event != 2)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t objAddr = paused ? 0x6F86C0u : 0x6B43B8u;
    const uint32_t obj = g.ld32(objAddr);
    const uint32_t none = g.ld32(0x701A70u);
    setReg(ctx, 5, obj);
    setReg(ctx, 4, 0x700000u);
    if (paused)
    {
        setReg(ctx, 3, none);
        setReg(ctx, 2, 0x700000u);
    }
    else
    {
        setReg(ctx, 2, none);
        setReg(ctx, 3, 1);
        g.st32(0x339A08u, 1);
    }
    if (obj != none)
    {
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        setReg(ctx, 4, f.at(0));
        if (first != 0)
        {
            g.st32(f.at(0), obj);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    call(rdram, ctx, runtime, paused ? 0x1CFBD0u : 0x1CFCD8u);
    ret(ctx, 0);
}
