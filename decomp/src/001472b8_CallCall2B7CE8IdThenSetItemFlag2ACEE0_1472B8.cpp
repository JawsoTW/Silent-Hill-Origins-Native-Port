// 0x1472B8 CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8(obj, value): res1 = Call2B7CE8Id
// (0x2AD5C8)(obj->+0x54->+0x24, obj->+0x54), then obj->+0x60 = value, then SetItemFlag2ACEE0
// (0x2ACEE0)(obj->+0x54->+0x24, obj->+0x54, value & 0xFFFF), then returns res1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1472B8, CallCall2B7CE8IdThenSetItemFlag2ACEE0_1472B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x54);
    const uint32_t res1 = call(rdram, ctx, runtime, 0x2AD5C8u, {g.ld32(t1 + 0x24), t1});
    const uint32_t t2 = g.ld32(obj + 0x54);
    g.st32(obj + 0x60, value);
    call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(t2 + 0x24), t2, value & 0xFFFFu});
    ret(ctx, res1);
}
