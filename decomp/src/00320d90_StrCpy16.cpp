// 0x320D90 StrCpy16 (dst, src): copies the 16-bit string src (length from 0x317700) with 0x1D7F70 (a memcpy) and ends it
// with a 0 char; returns dst
#include "decomp_d.h"

PS2X_DECOMP(0x320D90, StrCpy16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t bytes = jal(rdram, ctx, runtime, 0x317700u, {src}) << 1;
    jal(rdram, ctx, runtime, 0x1D7F70u, {dst, src, bytes});
    g.st16(bytes + dst, 0);
    ret(ctx, dst);
}
