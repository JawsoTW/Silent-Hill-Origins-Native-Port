// 0x1B6980 Forward_1AE9B0(): calls the base handler 0x1AE9B0 with the same arguments (a thunk)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B6980, Forward_1AE9B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1AE9B0);
    retVoid(ctx);
}
