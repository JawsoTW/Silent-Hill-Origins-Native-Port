// 0x1F4998 NewAndInit1F4A90(p): obj = 0x2023C0(0x28, 2) (allocate), then 0x1F4A90(obj, 0, p, 0, 0, -1) (tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4998, NewAndInit1F4A90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x28u, 2u});
    call(rdram, ctx, runtime, 0x1F4A90u, {obj, 0u, p, 0u, 0u, 0xFFFFFFFFu});
    retVoid(ctx);
}
