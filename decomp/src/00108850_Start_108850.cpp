// 0x108850 Start_108850(obj, f): obj->+0 = f, +0x24 = 0, picks m = rand() % 4 (func_316030 (0x316030),
// again while it equals the old obj->+4), then +0xC = 1, +0x44 = 2, +4 = m, +0x14, +0x10, +8 = 0, and with the object
// at *0x339168 func_1B29C8 (0x1B29C8)(it, 1, 2) and func_1B2AB8 (0x1B2AB8)(it, m)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108850, Start_108850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj, ctx->f[12]);
    g.st32(obj + 0x24, 0);
    int32_t m;
    do
    {
        const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u));
        m = r - ((r < 0 ? r + 3 : r) >> 2 << 2);
    } while (static_cast<uint32_t>(m) == g.ld32(obj + 4));
    g.st32(obj + 0xC, 1);
    g.st32(obj + 0x44, 2);
    g.st32(obj + 4, static_cast<uint32_t>(m));
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 8, 0);
    call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 1, 2});
    call(rdram, ctx, runtime, 0x1B2AB8u, {g.ld32(0x339168u), g.ld32(obj + 4)});
    retVoid(ctx);
}
