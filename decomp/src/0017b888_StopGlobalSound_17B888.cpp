// 0x17B888 StopGlobalSound_17B888(): sound = the word at 0x6BF8B0; unless it is the "none" handle (the word
// at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, 0}); returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B888, StopGlobalSound_17B888, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t sound = g.ld32(0x6BF8B0u), none = g.ld32(0x701A70u);
    setReg(ctx, 3, none);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, 0x700000u);
    if (sound != none)
    {
        setReg(ctx, 4, frame.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    ret(ctx, 1);
}
