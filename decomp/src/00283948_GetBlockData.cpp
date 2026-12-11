// 0x283948 GetBlockData(obj): b = *(obj + the offset at 0x67E6E8); returns (b->+0 * 64 + 0x14 + b->+4) + 0x10 +
// 0x283D20(b).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283948, GetBlockData, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = g.ld32(arg(ctx, 0) + g.ld32(0x67E6E8u));
    const uint32_t base = (g.ld32(b) << 6) + 0x14 + g.ld32(b + 4);
    const uint32_t v = call(rdram, ctx, runtime, 0x283D20u, {b});
    ret(ctx, base + 0x10 + v);
}
