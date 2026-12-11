// 0x2872E8 PluginStreamReadList(stream, length, object, offset): RenderWare plugin "read" callback: reads the entry
// count (4 bytes, 0x249EF8 RwStreamRead) into the plugin (object + offset: +0 count, +4 16-byte entries allocated
// with RwEngineInstance malloc 0x7310D0, hint 0x3011F) and reads each entry (0x2863B0(entry, stream), which returns the
// stream to go on with). Returns stream (also when the read fails; no plugin: nothing is read).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2872E8, PluginStreamReadList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: the count is read into its +0
    const uint32_t stream = arg(ctx, 0);
    const uint32_t plugin = arg(ctx, 2) + arg(ctx, 3);
    if (plugin == 0)
        return ret(ctx, stream);
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, stackFrame.at(0), 4}) == 0)
        return ret(ctx, stream);
    const uint32_t count = g.ld32(stackFrame.at(0));
    g.st32(plugin, count);
    setReg(ctx, 6, count); // the game's a2 still holds the count at the malloc call
    g.st32(plugin + 4u, call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count << 4, 0x3011F}));
    uint32_t from = stream;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(plugin)); ++i)
        from = call(rdram, ctx, runtime, 0x2863B0u, {g.ld32(plugin + 4u) + static_cast<uint32_t>(i) * 16u, from});
    return ret(ctx, stream);
}
