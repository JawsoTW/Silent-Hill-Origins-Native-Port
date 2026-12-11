// 0x252918 UpdateWorldSector735618(): for the object at 0x735618 (its plugin offset at 0x73561C): stores
// 0x253270(obj) at plugin data +8, the float 0x252530(obj + 0x50) at 0x735630, calls 0x252580(obj +0x1C, obj +
// 0x50) and finally 0x25CBC8(obj, 0x2526B0 callback, 0), whose result it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252918, UpdateWorldSector735618, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t obj = g.ld32(0x735618u);
    const uint32_t data = obj + g.ld32(0x73561Cu);
    const uint32_t value = call(rdram, ctx, runtime, 0x253270u, {obj});
    g.st32(data + 8, value);
    call(rdram, ctx, runtime, 0x252530u, {g.ld32(0x735618u) + 0x50});
    g.stf(0x735630u, ctx->f[0]);
    const uint32_t o2 = g.ld32(0x735618u);
    call(rdram, ctx, runtime, 0x252580u, {g.ld32(o2 + 0x1C), o2 + 0x50});
    call(rdram, ctx, runtime, 0x25CBC8u, {g.ld32(0x735618u), 0x2526B0u, 0});
    ctx->pc = reg(ctx, 31);
}
