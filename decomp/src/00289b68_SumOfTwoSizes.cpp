// 0x289B68 SumOfTwoSizes(obj): 0x2896C8(obj) + 0x288CA8(obj->field_B0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289B68, SumOfTwoSizes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t first = call(rdram, ctx, runtime, 0x2896C8u);
    const uint32_t second = call(rdram, ctx, runtime, 0x288CA8u, {g.ld32(obj + 0xB0u)});
    ret(ctx, first + second);
}
