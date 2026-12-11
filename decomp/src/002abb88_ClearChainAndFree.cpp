// 0x2ABB88 ClearChainAndFree (obj): clears the first word of every node on the chain at obj->+0x2C (next at +0x10), then clears
// obj->+0x2C, frees obj->+0x10 and, if set, obj->+0x18 (free hook 0x7310D4, read before each call); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2ABB88, ClearChainAndFree, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t node = g.ld32(obj + 0x2C); node != 0; node = g.ld32(node + 0x10))
        g.st32(node, 0);
    const uint32_t first = g.ld32(obj + 0x10);
    g.st32(obj + 0x2C, 0);
    jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {first});
    const uint32_t second = g.ld32(obj + 0x18);
    if (second != 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {second});
    ret(ctx, 1);
}
