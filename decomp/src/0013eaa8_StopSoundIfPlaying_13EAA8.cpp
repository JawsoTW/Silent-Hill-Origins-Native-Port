// 0x13EAA8 StopSoundIfPlaying_13EAA8(obj): sound = obj->+0x1CC; unless it is the "none" handle (the word at
// 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, obj}); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13EAA8, StopSoundIfPlaying_13EAA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u);
    const uint32_t sound = g.ld32(obj + 0x1CC);
    setReg(ctx, 3, none);
    setReg(ctx, 5, sound);
    setReg(ctx, 2, 0x700000u);
    g.st32(frame.at(4), obj);
    g.st32(frame.at(0), sound);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        if (playing != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    retVoid(ctx);
}
