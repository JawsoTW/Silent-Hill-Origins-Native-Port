// 0x1B8310 StaticInitCall_1B8310(): the module's static constructors: 0x1B80C0(1, 0xFFFF)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B8310, StaticInitCall_1B8310, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B80C0, {1u, 0xFFFFu});
    retVoid(ctx);
}
