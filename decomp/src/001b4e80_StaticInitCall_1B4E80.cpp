// 0x1B4E80 StaticInitCall_1B4E80(): the module's static constructors: 0x1B4B78(1, 0xFFFF)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4E80, StaticInitCall_1B4E80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1B4B78, {1u, 0xFFFFu});
    retVoid(ctx);
}
