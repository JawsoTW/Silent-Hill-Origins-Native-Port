// 0x170388 StopSound11C_170388(obj, x): sound = obj->+0x11C; unless it is the
// "none" handle (the word at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, x}); returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170388, StopSound11C_170388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u), sound = g.ld32(arg(ctx, 0) + 0x11C);
    setReg(ctx, 3, none);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, sound);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        if (playing != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), arg(ctx, 1));
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
