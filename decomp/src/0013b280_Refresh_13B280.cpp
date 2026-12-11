// 0x13B280 Refresh_13B280(obj): a method (vtable 0x68F124; funcs2 starts it 2 words early, a dead tail):
// Refresh_12BA90, then clears +0x2DB8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B280, Refresh_13B280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x12BA90u, {obj});
    g.st32(obj + 0x2DB8, 0);
    retVoid(ctx);
}
