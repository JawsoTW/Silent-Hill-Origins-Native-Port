// 0x17B488 CallStrncpyThenDoNothingWithFrame_17B488(obj): strncpy (0x312FA8)(buf, obj->+0xC, 2), then buf->+2 (byte)
// = 0, then DoNothingWithFrame (0x190250)(*0x338B2C, buf), then returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B488, CallStrncpyThenDoNothingWithFrame_17B488, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const Frame frame(ctx, 0x20); // its stack frame (buffers the callees fill)
    call(rdram, ctx, runtime, 0x312FA8u, {frame.at(0), g.ld32(obj + 0xC), 2});
    g.st8(frame.at(2), 0);
    call(rdram, ctx, runtime, 0x190250u, {g.ld32(0x338B2Cu), frame.at(0)});
    ret(ctx, 1);
}
