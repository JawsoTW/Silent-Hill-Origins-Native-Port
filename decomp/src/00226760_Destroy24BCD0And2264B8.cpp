// 0x226760 Destroy24BCD0And2264B8(obj): 0x24BCD0(obj + 0x10), then 0x2264B8(obj); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226760, Destroy24BCD0And2264B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24BCD0u, {obj + 0x10u});
    call(rdram, ctx, runtime, 0x2264B8u, {obj});
    return ret(ctx, obj);
}
