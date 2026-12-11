// 0x1B3358 StaticInitCall_1B3358(): the module's static constructors: 0x1B30C8(1, 0xFFFF) (initialize, all priorities)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3358, StaticInitCall_1B3358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B30C8, {1u, 0xFFFFu});
    retVoid(ctx);
}
