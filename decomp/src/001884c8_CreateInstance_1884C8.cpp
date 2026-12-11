// 0x1884C8 CreateInstance_1884C8(): makes the 0x134-byte object kept in 0x338AC0 (Alloc 0x2023C0 with 2): the first
// 0x100 bytes cleared (memset 0x3124F4), +0x100..+0x10C = 0, an empty list at +0x110 {count, head, tail; +0xC =
// 0x698AA8}, and the floats +0x120 = 3.0, +0x124 = -0.5, +0x128 = 1.0, +0x12C = 0.5, +0x130 = 0x3E841893. The list is
// then emptied as the game does (each node {.., next +4, prev +8} unlinked and freed, OperatorDelete 0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1884C8, CreateInstance_1884C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x134, 2});
    const uint32_t list = obj + 0x110;
    for (uint32_t off = 0x100; off <= 0x10C; off += 4)
        g.st32(obj + off, 0);
    g.st32(list + 0xC, 0x698AA8u);
    g.st32(list, 0);
    g.st32(list + 4, 0);
    g.st32(list + 8, 0);
    ctx->f[0] = 3.0f;
    ctx->f[1] = -0.5f;
    ctx->f[2] = 1.0f;
    ctx->f[3] = 0.5f;
    ctx->f[4] = std::bit_cast<float>(0x3E841893u);
    g.stf(obj + 0x120, ctx->f[0]);
    g.stf(obj + 0x124, ctx->f[1]);
    g.stf(obj + 0x128, ctx->f[2]);
    g.stf(obj + 0x12C, ctx->f[3]);
    g.stf(obj + 0x130, ctx->f[4]);
    call(rdram, ctx, runtime, 0x3124F4u, {obj, 0, 0x100});
    while (const uint32_t node = g.ld32(list + 4))
    {
        const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
        g.st32(prev != 0 ? prev + 4 : list + 4, next);
        const uint32_t next2 = g.ld32(node + 4), prev2 = g.ld32(node + 8);
        g.st32(next2 != 0 ? next2 + 8 : list + 8, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
        setReg(ctx, 2, 0);
    }
    g.st32(0x338AC0u, obj);
    retVoid(ctx);
}
