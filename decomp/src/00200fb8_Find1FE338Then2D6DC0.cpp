// 0x200FB8 Find1FE338Then2D6DC0(a): r = 0x1FE338(a, 0x6A36B8); 0 when r is 0, else 0x2D6DC0(r).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200FB8, Find1FE338Then2D6DC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t found = call(rdram, ctx, runtime, 0x1FE338u, {arg(ctx, 0), 0x6A36B8u});
    if (found == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x2D6DC0u, {found});
    ret(ctx, result);
}
