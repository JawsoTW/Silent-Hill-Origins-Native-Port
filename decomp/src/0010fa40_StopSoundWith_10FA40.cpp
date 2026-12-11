// 0x10FA40 StopSoundWith_10FA40(x): sound = the word at 0x6B4370; unless it is the "none" handle (the word at
// 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, x}, sound, x); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10FA40, StopSoundWith_10FA40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    const Frame frame(ctx, 0x20);
    const uint32_t sound = g.ld32(0x6B4370u), none = g.ld32(0x701A70u);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 5, sound);
    setReg(ctx, 2, none);
    setReg64(ctx, 6, x);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        setReg(ctx, 4, frame.at(0));
        if (playing != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), static_cast<uint32_t>(x));
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    retVoid(ctx);
}
