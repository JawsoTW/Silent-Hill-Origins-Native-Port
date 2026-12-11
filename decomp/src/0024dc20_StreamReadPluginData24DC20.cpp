// 0x24DC20 StreamReadPluginData24DC20(plugins, stream, object): reads an object's plugin extension chunk (type 3,
// versions 0x35000-0x37002, else error 0x80000004). Each sub-chunk goes to the registered plugin of that id
// (plugins+0x10, linked by +0x30: +0 offset, +4 size, +8 id, +0xC read callback(stream, length, object, offset,
// size)); a sub-chunk with no plugin or no read callback is skipped (0x24D880). Afterwards every plugin's
// +0x18 callback(object, offset, size) runs. Returns the plugin list, or NULL when anything fails.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24DC20, StreamReadPluginData24DC20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plugins = arg(ctx, 0), stream = arg(ctx, 1), object = arg(ctx, 2);
    Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t left = frame.at(0x10), version = frame.at(0x14), type = frame.at(0x18), length = frame.at(0x1C);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 3u, left, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        g.st32(frame.at(0), 1);
        const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {0x80000004u});
        g.st32(frame.at(4), code);
        call(rdram, ctx, runtime, 0x24A068u, {frame.at(0)});
        return ret(ctx, 0);
    }
    uint64_t a3 = sext(version), t0 = reg64(ctx, 8); // a3 / t0 as the game leaves them for the +0x18 callbacks
    if (g.ld32(left) != 0)
    {
        do
        {
            if (call(rdram, ctx, runtime, 0x249AA8u, {stream, type, length, 0u, 0u}) == 0)
                return ret(ctx, 0);
            a3 = 0;
            t0 = 0;
            uint32_t plugin = g.ld32(plugins + 0x10u);
            while (plugin != 0 && g.ld32(plugin + 8u) != g.ld32(type))
                plugin = g.ld32(plugin + 0x30u);
            const uint32_t read = plugin != 0 ? g.ld32(plugin + 0xCu) : 0u;
            if (read != 0)
            {
                a3 = sext(g.ld32(plugin));
                t0 = sext(g.ld32(plugin + 4u));
                if (call(rdram, ctx, runtime, read,
                         {stream, g.ld32(length), object, static_cast<uint32_t>(a3), static_cast<uint32_t>(t0)}) == 0)
                    return ret(ctx, 0);
            }
            else
            {
                setReg(ctx, 6, length);
                setReg(ctx, 7, 0);
                setReg(ctx, 8, 0);
                if (call(rdram, ctx, runtime, 0x24D880u, {stream, g.ld32(length)}) == 0)
                    return ret(ctx, 0);
            }
            g.st32(left, g.ld32(left) - 12u - g.ld32(length));
        } while (g.ld32(left) != 0);
    }
    for (uint32_t plugin = g.ld32(plugins + 0x10u); plugin != 0; plugin = g.ld32(plugin + 0x30u))
    {
        const uint32_t done = g.ld32(plugin + 0x18u);
        if (done == 0)
            continue;
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        if (call(rdram, ctx, runtime, done, {object, g.ld32(plugin), g.ld32(plugin + 4u)}) == 0)
            return ret(ctx, 0);
    }
    return ret(ctx, plugins);
}
