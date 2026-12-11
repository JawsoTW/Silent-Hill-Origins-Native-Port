// 0x265168 Find5C1424Field10(key): the +0x10 word of 0x267A30 FindEntry14ByKey8(0x5C1424, key), or 0 when not found.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x265168, Find5C1424Field10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = call(rdram, ctx, runtime, 0x267A30u, {0x5C1424u, arg(ctx, 0)});
    ret(ctx, e != 0 ? g.ld32(e + 0x10) : 0);
}
