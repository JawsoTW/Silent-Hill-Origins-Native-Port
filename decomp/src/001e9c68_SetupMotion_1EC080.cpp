// 0x1E9C68 SetupMotion_1EC080(obj, arg): nothing without obj+0x24 (state). state+4 = motion (table (obj+4)+8,
// index obj+0xC), state+0x58 = arg, state+0 = motion+0x14, state+8 = 0x1EC080(obj, table, arg), then
// 0x24B9F0(state+0x10, that); state+0x50 = 1. Then for every second k below state+0x6C, the item (0xA0 bytes from
// state+0x70) gets +0 = *(rec+4), +8 = rec+4's word... (rec = 8-byte record k of (src+0x28)+0x1C, src = table[obj+8])
// and +0xC = 0x226528(item+4's +4, rec, item+4), then 0x24B9F0(item+0x10, it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E9C68, SetupMotion_1EC080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), arg64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t state = g.ld32(obj + 0x24u);
    setReg64(ctx, 6, arg64);
    if (state == 0)
        return retVoid(ctx);
    const uint32_t table = g.ld32(g.ld32(obj + 4u) + 8u);
    const uint32_t motion = g.ld32((g.ld32(obj + 0xCu) << 2) + table);
    g.st32(state + 4u, motion);
    const uint32_t first = g.ld32(motion + 0x14u);
    g.st32(state + 0x58u, static_cast<uint32_t>(arg64));
    g.st32(state, first);
    setReg(ctx, 5, table);
    call(rdram, ctx, runtime, 0x1EC080u);
    const uint32_t r = reg(ctx, 2);
    g.st32(state + 8u, r);
    setReg(ctx, 4, state + 0x10u);
    setReg64(ctx, 5, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x24B9F0u);
    const int32_t count = static_cast<int32_t>(g.ld32(state + 0x6Cu));
    g.st32(state + 0x50u, 1);
    const uint32_t items = g.ld32(state + 0x70u);
    const uint32_t srcAt = (g.ld32(obj + 8u) << 2) + g.ld32(g.ld32(obj + 4u) + 8u);
    const uint32_t src = g.ld32(srcAt);
    if (count <= 0)
        return ret(ctx, srcAt);
    uint32_t item = items;
    for (int32_t k = 0; k < count; k += 2, item += 0xA0u)
    {
        const uint32_t off = static_cast<uint32_t>(k) << 3;
        const uint32_t other = g.ld32(item + 4u);
        g.st32(item, g.ld32(g.ld32(off + g.ld32(g.ld32(src + 0x28u) + 0x1Cu) + 4u)));
        const uint32_t rec = off + g.ld32(g.ld32(src + 0x28u) + 0x1Cu);
        g.st32(item + 8u, g.ld32(rec + 4u));
        setReg(ctx, 4, g.ld32(other + 4u));
        setReg(ctx, 5, rec);
        setReg(ctx, 6, other);
        call(rdram, ctx, runtime, 0x226528u);
        g.st32(item + 0xCu, reg(ctx, 2));
        setReg(ctx, 4, item + 0x10u);
        setReg64(ctx, 5, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x24B9F0u);
    }
    ret(ctx, 0);
}
