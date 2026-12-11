// 0x1687C8 Destruct_1687C8(obj, flags): vtables 0x694080 (+0x3C) / 0x6940A0 (+0x34), unregisters +0x38 from 0x6F8898,
// 0x6F8880 and its refs +0x74 / +0x7C (ReleaseRef 0x1FEC30, func_1FEB08 0x1FEB08), takes obj out of the list at
// 0x3386AC (next +0x4C; the list is rebuilt, in reverse order, without it), deletes the refs (DeletingDtor_1FEFB0
// 0x1FEFB0 with 2) and +0x44 (DeletingDtor_1E4930 0x1E4930 with 0) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1687C8, Destruct_1687C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t listener = obj + 0x38, first = obj + 0x74, second = obj + 0x7C;
    g.st32(obj + 0x3C, 0x694080u);
    g.st32(obj + 0x34, 0x6940A0u);
    setReg(ctx, 2, 0x694080u);
    setReg(ctx, 3, 0x6940A0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    uint32_t node = g.ld32(0x3386ACu);
    g.st32(0x3386ACu, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0x4C);
        if (node != obj)
        {
            g.st32(node + 0x4C, g.ld32(0x3386ACu));
            g.st32(0x3386ACu, node);
        }
        node = next;
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    call(rdram, ctx, runtime, 0x1E4930u, {obj + 0x44, 0});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
