// 0x136E08 Attach_136E08(obj): a method (vtable 0x68E1B4; funcs2 starts it 4 words early, dead tails) that only
// calls Attach_126C58 with the same arguments.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136E08, Attach_136E08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x126C58u, {arg(ctx, 0)});
    retVoid(ctx);
}
