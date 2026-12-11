// 0x1B5250 Forward_1B90D8(): calls 0x1B90D8 with the same arguments (a thunk)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5250, Forward_1B90D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B90D8);
    retVoid(ctx);
}
