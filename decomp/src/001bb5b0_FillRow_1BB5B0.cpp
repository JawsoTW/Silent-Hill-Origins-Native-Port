// 0x1BB5B0 FillRow_1BB5B0(menu): clears the five slots +0x33C..+0x34C and the words +0x36C..+0x394 (8 apart); with
// items (+0x324) the selected one (+0x320 into the list *(+0x2DC)) goes to +0x344 through 0x1BE310(menu, item), the
// two before it (chain +8) to +0x340 and +0x33C and the two after it (chain +4) to +0x348 and +0x34C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BB5B0, FillRow_1BB5B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {menu + 0x33Cu, 0, 0x14u});
    for (uint32_t off = 0x394u; off >= 0x36Cu; off -= 8u)
        g.st32(menu + off, 0);
    if (g.ld32(menu + 0x324u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t sel = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (sel != 0)
    {
        const uint32_t want = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != want; ++i)
        {
            sel = g.ld32(sel + 4u);
            if (sel == 0)
                break;
        }
    }
    uint32_t last = call(rdram, ctx, runtime, 0x1BE310u, {menu, sel});
    g.st32(menu + 0x344u, last);
    uint32_t n = g.ld32(sel + 8u);
    for (uint32_t k = 0; k < 2 && n != 0; ++k, n = g.ld32(n + 8u))
    {
        last = call(rdram, ctx, runtime, 0x1BE310u, {menu, n});
        g.st32(menu + 0x340u - k * 4u, last);
    }
    n = g.ld32(sel + 4u);
    for (uint32_t k = 0; k < 2 && n != 0; ++k)
    {
        last = call(rdram, ctx, runtime, 0x1BE310u, {menu, n});
        g.st32(menu + 0x348u + k * 4u, last);
        n = g.ld32(n + 4u);
        if (n != 0 && k == 1)
            last = 0;
    }
    ret(ctx, last);
}
