// 0x1B7490 Close_1B7490(obj): +0x20 = 0. The sound +0x2B4: 0x1B4C98(it), then its method at vtable(+0x3C) +8/+0xC
// (this adjusted by the halfword at +8) with 3, and +0x2B4 = 0. The raster +0x2DC is destroyed (RwRasterDestroy)
// and cleared. Every node of the list at +0x270 is unlinked and deleted. A stream +0x2B0 is closed (0x190318(
// *0x338B2C, +0x2AC)) and cleared. Unless +0x260 is set, the floats +0x2D4 / +0x2D8 go back to (+0x2A8)->+4 /
// (+0x2A4)->+4. The flag +0x14 of *0x33830C = 0. v0 ends as 0x340000 (an address half the game left there).
#include "ps2x_decomp.h"

namespace
{
    // unlinks the head node of list {count, head, tail} (node: +4 next, +8 prev) and deletes it (0x2022E0)
    void popFront(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u); // read again after the store, as the game does
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        ps2x_decomp::call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1u);
    }
}

PS2X_DECOMP(0x1B7490, Close_1B7490, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0), list = obj + 0x270u;
    g.st32(obj + 0x20u, 0);
    if (const uint32_t sound = g.ld32(obj + 0x2B4u))
    {
        call(rdram, ctx, runtime, 0x1B4C98u, {sound});
        const uint32_t again = g.ld32(obj + 0x2B4u);
        setReg(ctx, 6, again);
        setReg(ctx, 5, 3);
        if (again != 0)
        {
            const uint32_t vt = g.ld32(again + 0x3Cu);
            call(rdram, ctx, runtime, g.ld32(vt + 0xCu),
                 {again + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 8u))), 3u});
        }
        g.st32(obj + 0x2B4u, 0);
    }
    if (const uint32_t raster = g.ld32(obj + 0x2DCu))
    {
        call(rdram, ctx, runtime, 0x228388u, {raster});
        g.st32(obj + 0x2DCu, 0);
    }
    while (g.ld32(list + 4u) != 0)
        popFront(g, rdram, ctx, runtime, list);
    if (g.ld32(obj + 0x2B0u) != 0)
    {
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(0x338B2Cu), g.ld32(obj + 0x2ACu)});
        g.st32(obj + 0x2B0u, 0);
    }
    if (g.ld32(obj + 0x260u) == 0)
    {
        const uint32_t x = g.ld32(obj + 0x2D4u); // copied as bits (lwc1 / swc1)
        std::memcpy(&ctx->f[0], &x, 4);
        g.st32(g.ld32(obj + 0x2A8u) + 4u, x);
        g.st32(g.ld32(obj + 0x2A4u) + 4u, g.ld32(obj + 0x2D8u));
    }
    g.st32(g.ld32(0x33830Cu) + 0x14u, 0);
    ret(ctx, 0x340000u);
}
