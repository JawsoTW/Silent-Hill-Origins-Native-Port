// 0x273060 FindDeviceForPath273060(path) (PS2 file layer): when devices are registered (0x7053D0), for every ':' in
// path (strlen hook, engine globals + 0xF4) the prefix up to and including it is copied to the stack (0x312FA8,
// then a 0 byte) and compared (strcmp hook +0xF0) with each device's name (+0xC) on the list at 0x7053C8 (next +0);
// the first match is returned. No match: the word at gp-0x707C when set; else the error hook at 0x7053DC (when set)
// gets 6, and NULL is returned.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x273060, FindDeviceForPath273060, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x110);
    const uint32_t path = arg(ctx, 0), gl = rw_engine::kGlobals, prefix = frame.at(0);
    if (g.ld32(0x7053D0u) != 0)
    {
        const uint32_t length = call(rdram, ctx, runtime, g.ld32(gl + 0xF4u), {});
        for (uint32_t i = 0; i < length; ++i)
        {
            if (static_cast<int8_t>(g.ld8(path + i)) != ':')
                continue;
            call(rdram, ctx, runtime, 0x312FA8u, {prefix, path, i + 1u});
            g.st8(prefix + i + 1u, 0);
            for (uint32_t device = g.ld32(0x7053C8u); device != 0; device = g.ld32(device))
            {
                if (call(rdram, ctx, runtime, g.ld32(gl + 0xF0u), {prefix, g.ld32(device + 0xCu)}) == 0)
                    return ret(ctx, device);
            }
        }
        const uint32_t fallback = g.ld32(reg(ctx, 28) - 0x707Cu);
        if (fallback != 0)
            return ret(ctx, fallback);
    }
    const uint32_t hook = g.ld32(0x7053DCu);
    if (hook != 0)
        call(rdram, ctx, runtime, hook, {6u});
    return ret(ctx, 0);
}
