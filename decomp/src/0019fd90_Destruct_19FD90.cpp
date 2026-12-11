// 0x19FD90 Destruct_19FD90(obj, flags): deletes the chains of the *(obj+0x804) buckets at obj+0x844 (each node's next
// at +4; OperatorDelete 0x2022E0), then the arrays +0x808, +0x844, +0x84C and +0x848 (OperatorDeleteArray 0x202350),
// clears +0x800/+0x804/+0x808/+0x844/+0x848/+0x84C and with flags bit 0 deletes obj itself.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19FD90, Destruct_19FD90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(g.ld32(obj + 0x804))); ++i)
    {
        for (uint32_t node = g.ld32(g.ld32(obj + 0x844) + i * 4); node != 0;)
        {
            const uint32_t next = g.ld32(node + 4);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            node = next;
        }
    }
    if (const uint32_t a = g.ld32(obj + 0x808); a != 0)
        call(rdram, ctx, runtime, 0x202350u, {a});
    const uint32_t b = g.ld32(obj + 0x844);
    g.st32(obj + 0x808, 0);
    if (b != 0)
        call(rdram, ctx, runtime, 0x202350u, {b});
    const uint32_t c = g.ld32(obj + 0x84C);
    g.st32(obj + 0x844, 0);
    if (c != 0)
        call(rdram, ctx, runtime, 0x202350u, {c});
    const uint32_t d = g.ld32(obj + 0x848);
    g.st32(obj + 0x84C, 0);
    if (d != 0)
        call(rdram, ctx, runtime, 0x202350u, {d});
    g.st32(obj + 0x848, 0);
    g.st32(obj + 0x804, 0);
    g.st32(obj + 0x800, 0);
    g.st32(obj + 0x84C, 0);
    setReg(ctx, 2, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
