// 0x276930 PluginStreamWrite276930(stream, length, object, offset, size): RenderWare plugin "write" callback. When the
// plugin's pointer (object + offset) is set, writes the 4-byte value 0x225788 gives (0x249E08 RwStreamWrite) and then
// the plugin data (0x27CE68(data, stream)); returns stream, or 0 when a write fails. Nothing to write: returns stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276930, PluginStreamWrite276930, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t slot = arg(ctx, 2) + arg(ctx, 3);
    if (g.ld32(slot) == 0)
        return ret(ctx, stream);
    g.st32(stackFrame.at(0), call(rdram, ctx, runtime, 0x225788u));
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, stackFrame.at(0), 4}) == 0)
        return ret(ctx, 0);
    const uint32_t written = call(rdram, ctx, runtime, 0x27CE68u, {g.ld32(slot), stream});
    setReg(ctx, 3, written);
    return ret(ctx, written != 0 ? stream : 0u);
}
