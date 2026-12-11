// 0x28B6D8 ForEachRecord110(object, callback, data): calls callback(record, object, data) for each of the object's
// records (0x110 bytes each; the array is 0x24A4A8(+0xB0), the count +0xB4); returns the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28B6D8, ForEachRecord110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), callback = arg(ctx, 1), data = arg(ctx, 2);
    const uint32_t first = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u)});
    const uint32_t end = first + g.ld32(object + 0xB4u) * 0x110u;
    for (uint32_t record = first; record != end; record += 0x110u)
        call(rdram, ctx, runtime, callback, {record, object, data});
    return ret(ctx, object);
}
