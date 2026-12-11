// 0x1A5308 CallDoNothing_1A5308(): calls DoNothing_13C2F0 with the registers as they are. Reached only through a table.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5308, CallDoNothing_1A5308, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x13C2F0u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    retVoid(ctx);
}
