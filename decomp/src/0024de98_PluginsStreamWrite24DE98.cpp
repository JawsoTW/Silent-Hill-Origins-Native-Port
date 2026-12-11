// 0x24DE98 PluginsStreamWrite24DE98(registry, stream, object) (RenderWare plugin registry): writes the extension
// chunk header (0x249BD0(stream, 3, 0x24DE20(registry, object), 0x37002, 0x65)), then for each plugin (+0x10, next
// +0x30) with a size (+0x14) and a write (+0x10) callback: size = getSize(object, offset +0, size +4); a positive
// size gets its own chunk header (plugin id +8) and the plugin's write(stream, size, object, offset, size). Returns
// the registry, or NULL when a header or a write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24DE98, PluginsStreamWrite24DE98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t registry = arg(ctx, 0), stream = arg(ctx, 1), object = arg(ctx, 2);
    const uint32_t size = call(rdram, ctx, runtime, 0x24DE20u, {registry, object});
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 3, size, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    for (uint32_t p = g.ld32(registry + 0x10u); p != 0; p = g.ld32(p + 0x30u))
    {
        const uint32_t getSize = g.ld32(p + 0x14u);
        if (getSize == 0)
            continue;
        setReg(ctx, 4, object);
        if (g.ld32(p + 0x10u) == 0)
            continue;
        const uint32_t bytes = call(rdram, ctx, runtime, getSize, {object, g.ld32(p), g.ld32(p + 4u)});
        setReg(ctx, 7, 0x30000u); // the branch's delay slot
        if (static_cast<int32_t>(bytes) <= 0)
            continue;
        const uint32_t okHeader = call(rdram, ctx, runtime, 0x249BD0u, {stream, g.ld32(p + 8u), bytes, 0x37002u, 0x65u});
        setReg(ctx, 5, bytes); // the branch's delay slot
        if (okHeader == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, g.ld32(p + 0x10u), {stream, bytes, object, g.ld32(p), g.ld32(p + 4u)}) == 0)
            return ret(ctx, 0);
    }
    return ret(ctx, registry);
}
