// 0x17D9F0 Destruct_17D9F0(obj, flags): puts back the vtables 0x697550 (+0x3C) and 0x697570 (+0x34), leaves the list
// +0x58 if any (ReleaseRef (0x1FEC30)(obj + 0x38, it)), unlinks 0x6B46A0 (func_1FEB08 (0x1FEB08)), and empties the
// list at obj+0x44 {count, head +4, tail +8, vtable 0x6899C0 +0xC; node {?, next +4, prev +8}} by unlinking and freeing
// (OperatorDelete (0x2022E0)) its head until none are left; ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D9F0, Destruct_17D9F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), list = obj + 0x44;
    const Frame frame(ctx, 0x40);
    g.st32(obj + 0x3C, 0x697550u);
    g.st32(obj + 0x34, 0x697570u);
    if (const uint32_t other = g.ld32(obj + 0x58); other != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, other});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46A0u});
    g.st32(list + 0xC, 0x6899C0u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        const uint32_t prev = g.ld32(node + 8);
        g.st32(prev == 0 ? list + 4 : prev + 4, g.ld32(node + 4));
        const uint32_t next = g.ld32(node + 4);
        g.st32(next == 0 ? list + 8 : next + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
