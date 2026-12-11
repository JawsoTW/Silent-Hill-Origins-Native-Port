// 0x187C98 Destruct_187C98(obj, flags): sets the vtables obj+0x3C = 0x698978 and obj+0x34 = 0x698930, releases the
// refs obj+0x44, 0x6CBD10, 0x6CBD08, 0x6CBCF8 and 0x6F8878 from the holder obj+0x38 (ReleaseRef (0x1FEC30)), clears
// the refs obj+0x44, obj+0x4C, 0x6CBD10, 0x6CBD08, 0x6CBD00, 0x6CBCF0 and 0x6CBCF8 (func_1FEB08 (0x1FEB08)), deletes
// the object obj+0x94 (DeleteObject_185B98 (0x185B98), then clears it), destroys the refs obj+0x4C / +0x44
// (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x187C98, Destruct_187C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x90);
    const uint32_t holder = obj + 0x38, refA = obj + 0x44, refB = obj + 0x4C;
    g.st32(obj + 0x3C, 0x698978u);
    g.st32(obj + 0x34, 0x698930u);
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, refA});
    call(rdram, ctx, runtime, 0x1FEB08u, {refA});
    call(rdram, ctx, runtime, 0x1FEB08u, {refB});
    for (uint32_t ref : {0x6CBD10u, 0x6CBD08u, 0x6CBCF8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, ref});
    for (uint32_t ref : {0x6CBD10u, 0x6CBD08u, 0x6CBD00u, 0x6CBCF0u, 0x6CBCF8u})
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8878u});
    if (g.ld32(obj + 0x94) != 0)
    {
        call(rdram, ctx, runtime, 0x185B98u, {g.ld32(obj + 0x94)});
        g.st32(obj + 0x94, 0);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {refB, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {refA, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
