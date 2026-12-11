// 0x20B918 EmitAndAdvance(obj, a, &count, unused, table, &index): calls the function at (word obj+0x1C4)+0xC with
// (obj, a, count, &table[index]) (t0 / t1 passed on), then index and count both go up by 1 (the new index is
// returned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20B918, EmitAndAdvance, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), countPtr = arg(ctx, 2), table = arg(ctx, 4), indexPtr = arg(ctx, 5);
    const uint32_t state = ld32(rdram, obj + 0x1C4u);
    const uint32_t index = ld32(rdram, indexPtr);
    const uint32_t fn = ld32(rdram, state + 0xCu);
    setReg(ctx, 2, state);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn, {obj, arg(ctx, 1), ld32(rdram, countPtr), table + (index << 2), table, indexPtr});
    const uint32_t newIndex = ld32(rdram, indexPtr) + 1u;
    st32(rdram, indexPtr, newIndex);
    const uint32_t newCount = ld32(rdram, countPtr) + 1u;
    st32(rdram, countPtr, newCount);
    setReg(ctx, 3, newCount);
    ret(ctx, newIndex);
}
