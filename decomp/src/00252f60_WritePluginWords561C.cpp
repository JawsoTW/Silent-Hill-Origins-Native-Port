// 0x252F60 WritePluginWords561C(stream, unused, obj): remembers obj at 0x735618 and writes two 4-byte words of obj's
// plugin data (obj + the offset at 0x73561C: +0 and +0x14) with 0x249E08(stream, word, 4); returns stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252F60, WritePluginWords561C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    const uint32_t offset = g.ld32(0x73561Cu);
    g.st32(0x735618u, obj);
    const uint32_t data = obj + offset;
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, 0x735618u);
    call(rdram, ctx, runtime, 0x249E08u, {stream, data, 4});
    call(rdram, ctx, runtime, 0x249E08u, {stream, data + 0x14u, 4});
    return ret(ctx, stream);
}
