// 0x231710 WriteShort14OfPlugin(stream, unused, holder): 0 when holder or *holder is NULL; else writes the short at
// +0x14 of *holder's plugin data (offset at gp - 0x6F04), as a 4-byte word on the stack, with 0x249E08(stream, &word,
// 4); returns stream when that worked, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x231710, WriteShort14OfPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), holder = arg(ctx, 2);
    if (reg64(ctx, 6) == 0)
        return ret(ctx, 0);
    const uint32_t obj = g.ld32(holder);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x6F04u);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, offset);
    if (obj == 0)
        return ret(ctx, 0);
    const uint32_t value = g.ld16(obj + offset + 0x14u);
    g.st32(stackFrame.at(0), value);
    setReg(ctx, 3, obj + offset);
    call(rdram, ctx, runtime, 0x249E08u, {stream, stackFrame.at(0), 4});
    return ret(ctx, reg64(ctx, 2) != 0 ? stream : 0u);
}
