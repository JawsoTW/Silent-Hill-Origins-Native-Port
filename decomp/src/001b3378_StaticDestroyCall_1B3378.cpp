// 0x1B3378 StaticDestroyCall_1B3378(): the module's static destructors: 0x1B30C8(0, 0xFFFF)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3378, StaticDestroyCall_1B3378, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B30C8, {0u, 0xFFFFu});
    retVoid(ctx);
}
