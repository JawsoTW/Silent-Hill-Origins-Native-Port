// 0x317630 StrCat16 (dst, src): appends the 16-bit string src to dst (lengths from 0x317700, copy with 0x1D7F70) and ends it;
// returns dst
#include "decomp_d.h"

PS2X_DECOMP(0x317630, StrCat16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t end = (jal(rdram, ctx, runtime, 0x317700u, {dst}) << 1) + dst;
    const uint32_t bytes = jal(rdram, ctx, runtime, 0x317700u, {src}) << 1;
    jal(rdram, ctx, runtime, 0x1D7F70u, {end, src, bytes});
    g.st16(bytes + end, 0);
    ret(ctx, dst);
}
