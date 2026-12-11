// 0x1366F0 CameraCue_1366F0(obj): 0 when *0x3384D8 is 1 or when the place func_1A0860 (0x1A0860)(obj +
// 0x320) is in none of the lists 0x68DF58, 0x68DF70, 0x68DF88, 0x68DFA0 (func_1971A0 (0x1971A0)); otherwise, by the
// first of the flags +0x1BBC, +0x1BC0, +0x1BC4 that is set, the camera *0x338B2C gives a cue c from func_18FC10
// (0x18FC10), func_18FD30 (0x18FD30) or func_18FE68 (0x18FE68), the sound *0x6B46D0 / *0x6B46D8 / *0x6B46E0 goes to
// func_1FF460 (0x1FF460)(&{sound, &c}) unless it is the "none" sound *0x701A70 or its +0 is 0, and c is returned (0
// with no flag set)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1366F0, CameraCue_1366F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t msg = frame.at(0), cue = frame.at(0x10);
    if (g.ld32(0x3384D8u) == 1)
    {
        ret(ctx, 0);
        return;
    }
    bool found = false;
    for (const uint32_t list : {0x68DF58u, 0x68DF70u, 0x68DF88u, 0x68DFA0u})
    {
        const uint32_t place = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
        if (call(rdram, ctx, runtime, 0x1971A0u, {place, list}) != 0)
        {
            found = true;
            break;
        }
    }
    if (!found)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(cue, 0);
    uint32_t pick = 0, sound = 0;
    if (g.ld32(obj + 0x1BBC) != 0)
    {
        pick = 0x18FC10u;
        sound = 0x6B46D0u;
    }
    else if (g.ld32(obj + 0x1BC0) != 0)
    {
        pick = 0x18FD30u;
        sound = 0x6B46D8u;
    }
    else if (g.ld32(obj + 0x1BC4) != 0)
    {
        pick = 0x18FE68u;
        sound = 0x6B46E0u;
    }
    if (pick != 0)
    {
        g.st32(cue, call(rdram, ctx, runtime, pick, {g.ld32(0x338B2Cu)}));
        const uint32_t handle = g.ld32(sound);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(msg, handle);
            g.st32(msg + 4, cue);
            setReg(ctx, 5, handle); // a1 and a2 still hold the sound and &c
            setReg(ctx, 6, cue);
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        }
    }
    ret(ctx, g.ld32(cue));
}
