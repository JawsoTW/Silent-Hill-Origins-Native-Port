// 0x1BC0A8 Choose_1BC0A8(menu): for the selected item (+0x320 into the list *(+0x2DC), node +0 = item, +4 = next):
// kind 5/14 (+0x50/+0x54) toggles through 0x191148(*0x338B2C, item) and 0x1911B0(*0x338B2C, item, it), others are
// picked with 0x18F520(*0x338B2C, item) (on: the item was already the current one, +0x6C). When that works it plays
// 0x6B4458 (on) or 0x6B4460 (off) through 0x1FF460({sound, 0}) unless it is already playing (*0x701A70) or empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BC0A8, Choose_1BC0A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0x50);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x40u), q[0]); // the prologue's saves, which 0x1FF460 sees next to the request
        g.st64(f.at(0x48u), q[1]);
        g.st64(f.at(0x30u), q[2]);
        g.st64(f.at(0x38u), q[3]);
        g.st64(f.at(0x20u), q[4]);
        g.st64(f.at(0x28u), q[5]);
        g.st64(f.at(0x10u), reg64(ctx, 31));
    }
    const uint32_t kMenus = 0x338B2Cu;
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != sel; ++i)
        {
            node = g.ld32(node + 4u);
            if (node == 0)
                break;
        }
    }
    const uint32_t item = g.ld32(node);
    uint32_t on, done;
    if (g.ld32(item + 0x50u) == 5u && g.ld32(item + 0x54u) == 0xEu)
    {
        on = call(rdram, ctx, runtime, 0x191148u, {g.ld32(kMenus), item});
        done = call(rdram, ctx, runtime, 0x1911B0u, {g.ld32(kMenus), item, on});
    }
    else
    {
        const uint32_t m = g.ld32(kMenus);
        on = g.ld32(m + 0x6Cu) == item ? 1u : 0u;
        done = call(rdram, ctx, runtime, 0x18F520u, {m, item});
    }
    if (done == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t sound = g.ld32(on != 0 ? 0x6B4458u : 0x6B4460u), playing = g.ld32(0x701A70u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 3, playing);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, sound);
    if (sound != playing)
    {
        setReg(ctx, 2, g.ld32(sound));
        setReg(ctx, 4, f.at(0));
        if (g.ld32(sound) != 0)
        {
            g.st32(f.at(0), sound);
            g.st32(f.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {f.at(0), sound});
        }
    }
    retVoid(ctx);
}
