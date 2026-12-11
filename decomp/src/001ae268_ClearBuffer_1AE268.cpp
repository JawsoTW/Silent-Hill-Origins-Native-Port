// 0x1AE268 ClearBuffer_1AE268(a0, buf {+0, +4 data, +8}): clears +0, frees the data (0x2022E0), clears +8 and +4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE268, ClearBuffer_1AE268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 1);
    g.st32(buf, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(buf + 4u)});
    g.st32(buf + 8u, 0);
    g.st32(buf + 4u, 0);
    retVoid(ctx);
}
