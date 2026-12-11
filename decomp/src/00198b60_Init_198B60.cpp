// 0x198B60 Init_198B60(obj): sets the defaults (+4 = -10.0, +0x10 = +0x14 = 0.2, the rest 0), builds a list of +0x28
// (0x30) nodes of 0x10 bytes (func_2023C0 (0x2023C0)(0x10, 2) each, pushed at the front of the head +0x18: next +8,
// prev +0xC, count +0x1C; capacity +0x2C = 0x30 too), clears the two 0x2C0-byte blocks at +0x30 and +0x2F0 (memset
// 0x3124F4) and sets +0x5B0 = 1, +0x5B4 = 0. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x198B60, Init_198B60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t list = obj + 0x18;
    ctx->f[0] = 0.2f; // 0x3E4CCCCD
    ctx->f[1] = -10.0f;
    g.st32(obj + 0x18, 0);
    g.st32(list + 4, 0);
    g.stf(obj + 4, -10.0f);
    g.stf(obj + 0x14, 0.2f);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0, 0);
    g.st32(obj + 8, 0);
    g.stf(obj + 0x10, 0.2f);
    g.st32(list + 0x14, 0x30);
    g.st32(list + 0x10, 0x30);
    for (uint32_t made = 0; made < g.ld32(list + 0x10);)
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x10, 2});
        const uint32_t head = g.ld32(list);
        g.st32(node + 8, 0);
        g.st32(node + 0xC, 0);
        if (head != 0)
            g.st32(head + 0xC, node);
        ++made;
        g.st32(node + 0xC, 0);
        g.st32(node + 8, g.ld32(list));
        g.st32(list, node);
        g.st32(list + 4, g.ld32(list + 4) + 1);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x30, 0, 0x2C0});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2F0, 0, 0x2C0});
    g.st32(obj + 0x5B0, 1);
    g.st32(obj + 0x5B4, 0);
    ret(ctx, obj);
}
