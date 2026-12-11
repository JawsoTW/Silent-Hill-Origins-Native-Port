// 0x248058 ClearCurrentRecord48(): in the current record (0x730FC8 + the offset at 0x6B4188): if its +0x4C is set,
// memset(+0x48, 0, 0x3C) and returns 1; else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x248058, ClearCurrentRecord48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(0x6B4188u);
    if (g.ld32(off + 0x730FC8u + 0x4C) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {off + 0x730FC8u + 0x48, 0, 0x3C});
    ret(ctx, 1);
}
