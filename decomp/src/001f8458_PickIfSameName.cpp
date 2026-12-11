// 0x1F8458 PickIfSameName(a, b, value): value when strcmp(a, b) (0x31287C) is 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8458, PickIfSameName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 2);
    const uint32_t diff = call(rdram, ctx, runtime, 0x31287Cu);
    ret(ctx, diff == 0 ? value : 0u);
}
