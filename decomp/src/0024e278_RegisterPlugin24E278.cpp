// 0x24E278 RegisterPlugin24E278(registry, size, pluginId, constructor, destructor, copy) (RenderWare's
// _rwPluginRegistryAddPlugin): returns -1 without the plugin heap (0x6B3F78) and reports error 0x80000017 (0x24A120 /
// 0x24A068) when the engine is already started (0x225780). Unless the engine's memory hooks are the default one
// (0x730FC8 +0x118 == 0x24C458), a registry not yet in the global list (gp - 0x7A98, count gp - 0x7A94) is added:
// the list is reallocated one longer (0x730FC8 +0x108, hint 0x40000, no NULL check), copied and the old one freed
// (+0x10C). A plugin id already in the registry's chain (+0x10, entries linked at +0x30) reports 0x80000017 and returns
// that plugin's offset. Otherwise the size rounded up to 4 is added to the registry's size (+0); one past the
// registry's limit (+8, when set) returns -1. The entry (0x3C bytes from the plugin heap, 0x730FC8 +0x118) gets the
// old size as its offset, the size, the id, the three callbacks (defaults 0x24E228 / 0x24E230 / 0x24E238) and the
// registry, and is linked at the chain's tail (+0x14, back link +0x34). The plugin's offset is returned.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24E278, RegisterPlugin24E278, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    static const uint32_t kAt[8] = {0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        std::memcpy(&ctx->r[30], &rdram[frame.at(0x20)], 16);
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0), gp = reg(ctx, 28);
    const uint32_t registry = reg(ctx, 4), size = reg(ctx, 5), pluginId = reg(ctx, 6);
    const uint32_t constructor = reg(ctx, 7), destructor = reg(ctx, 8), copy = reg(ctx, 9);
    const uint32_t engine = 0x730FC8u, heap = 0x6B3F78u;
    const uint32_t listAt = gp - 0x7A98u, countAt = gp - 0x7A94u;
    auto reportError = [&]()
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000017u}));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
    };

    if (g.ld32(heap) == 0)
        return finish(0xFFFFFFFFu);
    if (call(rdram, ctx, runtime, 0x225780u) != 0) // the engine is started: too late
    {
        reportError();
        return finish(0xFFFFFFFFu);
    }

    if (g.ld32(engine + 0x118u) != 0x24C458u)
    {
        const uint32_t count = g.ld32(countAt);
        uint32_t found = 0; // the registry's index in the global list (count when it is not there)
        if (count != 0 && g.ld32(g.ld32(listAt)) != registry)
        {
            uint32_t at = g.ld32(listAt);
            setReg(ctx, 6, count); // a2 keeps the count
            for (;;)
            {
                ++found;
                at += 4u;
                if (found >= count || g.ld32(at) == registry)
                    break;
            }
        }
        if (count == found) // not there: the list grows by one
        {
            setReg(ctx, 5, 0x40000u);
            const uint32_t list = call(rdram, ctx, runtime, g.ld32(engine + 0x108u), {(count + 1u) << 2});
            uint32_t i = 0;
            if (g.ld32(listAt) != 0)
            {
                uint32_t to = list;
                for (; i < g.ld32(countAt); ++i, to += 4u)
                    g.st32(to, g.ld32((i << 2) + g.ld32(listAt)));
                setReg(ctx, 5, to);
                setReg(ctx, 4, g.ld32(listAt));
                call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu));
                g.st32(listAt, 0);
            }
            g.st32((i << 2) + list, registry);
            g.st32(listAt, list);
            g.st32(countAt, g.ld32(countAt) + 1u);
        }
    }

    for (uint32_t p = g.ld32(registry + 0x10u); p != 0; p = g.ld32(p + 0x30u))
        if (g.ld32(p + 8u) == pluginId) // already registered: its offset
        {
            reportError();
            return finish(g.ld32(p));
        }

    const uint32_t newSize = g.ld32(registry) + ((size + 3u) & ~3u);
    const uint32_t limit = g.ld32(registry + 8u);
    if (limit != 0 && static_cast<int32_t>(limit) < static_cast<int32_t>(newSize))
        return finish(0xFFFFFFFFu);
    setReg(ctx, 5, 0x40000u);
    const uint32_t plugin = call(rdram, ctx, runtime, g.ld32(engine + 0x118u), {g.ld32(heap)});
    if (plugin == 0)
        return finish(0xFFFFFFFFu);
    g.st32(plugin + 0u, g.ld32(registry));
    g.st32(registry, newSize);
    g.st32(plugin + 4u, size);
    g.st32(plugin + 8u, pluginId);
    for (uint32_t o = 0xC; o <= 0x1C; o += 4)
        g.st32(plugin + o, 0);
    g.st32(plugin + 0x20u, constructor != 0 ? constructor : 0x24E228u);
    g.st32(plugin + 0x24u, destructor != 0 ? destructor : 0x24E230u);
    g.st32(plugin + 0x28u, copy != 0 ? copy : 0x24E238u);
    g.st32(plugin + 0x2Cu, 0);
    g.st32(plugin + 0x30u, 0);
    g.st32(plugin + 0x34u, 0);
    g.st32(plugin + 0x38u, registry);
    const uint32_t first = g.ld32(registry + 0x10u);
    if (first == 0)
    {
        g.st32(registry + 0x14u, plugin);
        g.st32(registry + 0x10u, plugin);
    }
    else
    {
        g.st32(g.ld32(registry + 0x14u) + 0x30u, plugin);
        g.st32(plugin + 0x34u, g.ld32(registry + 0x14u));
        g.st32(registry + 0x14u, plugin);
    }
    finish(g.ld32(plugin));
}
