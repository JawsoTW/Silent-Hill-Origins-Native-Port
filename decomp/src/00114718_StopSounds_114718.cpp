// 0x114718 StopSounds_114718(obj): obj->+0x50 = 1, then the sounds obj->+0xD0 and +0xD8 are stopped
// (func_1FF460 (0x1FF460) with {handle, &out}, unless a handle is the "none" handle *0x701A70 or its word +0 is 0),
// their out words (0 when not stopped) going to +0xE0 and +0xE4
#include "ps2x_decomp.h"

PS2X_DECOMP(0x114718, StopSounds_114718, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x50, 1);
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t handle = g.ld32(obj + 0xD0 + k * 8), out = frame.at(0x10 + k * 4);
        g.st32(out, 0);
        g.st32(frame.at(4), out);
        g.st32(frame.at(0), handle);
        if (handle != g.ld32(0x701A70u))
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
        g.st32(obj + 0xE0 + k * 4, g.ld32(out));
    }
    ret(ctx, g.ld32(frame.at(0x14)));
}
