// 0x1B26D0 Push_1B26D0(obj, a, b, f12): a new 12-byte node {a, f12, b} (0x2023C0(0xC, 2)) goes into the ring at
// obj+0x18 {+0 slots, +4 size, +8 count, +0xC start}; when the ring is full it is freed (0x2022E0), and when there
// is no ring it is kept as it is.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B26D0, Push_1B26D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float value = ctx->f[12];
    const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0xCu, 2});
    const uint32_t ring = g.ld32(obj + 0x18u);
    setReg(ctx, 7, node);
    setReg(ctx, 9, node);
    setReg(ctx, 6, ring);
    g.st32(node, a);
    g.stf(node + 4u, value);
    g.st32(node + 8u, b);
    if (ring == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t count = g.ld32(ring + 8u), size = g.ld32(ring + 4u);
    setReg(ctx, 4, count);
    setReg(ctx, 3, size);
    setReg(ctx, 8, 1);
    if (count == size)
    {
        setReg(ctx, 8, 0);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        retVoid(ctx);
        return;
    }
    uint32_t at = g.ld32(ring + 0xCu) + count;
    setReg(ctx, 4, at - size);
    if (static_cast<int32_t>(at) >= static_cast<int32_t>(size))
        at -= size;
    setReg(ctx, 5, g.ld32(ring));
    setReg(ctx, 2, (at << 2) + g.ld32(ring));
    g.st32((at << 2) + g.ld32(ring), node);
    setReg(ctx, 3, g.ld32(ring + 8u) + 1u);
    g.st32(ring + 8u, g.ld32(ring + 8u) + 1u);
    retVoid(ctx);
}
