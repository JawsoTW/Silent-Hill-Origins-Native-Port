// 0x153F28 StopSoundGetResult_153F28(handle, x): sound = handle->+0; unless it is the "none" handle (the
// word at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, x}); returns the second word of that pair
// afterwards
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153F28, StopSoundGetResult_153F28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u), sound = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, none);
    setReg(ctx, 4, sound);
    g.st32(frame.at(4), arg(ctx, 1));
    g.st32(frame.at(0), sound);
    if (sound != none && g.ld32(sound) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    setReg(ctx, 2, g.ld32(frame.at(4)));
    retVoid(ctx);
}
