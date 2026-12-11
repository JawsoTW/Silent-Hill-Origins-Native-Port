// 0x1AAA38 CallFreeAllNodes_1AAA38(obj): FreeAllNodes10_1A9DA0(obj) (the other registers passed on as they are). (funcs2 starts it 2 words
// early, a dead tail.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AAA38, CallFreeAllNodes_1AAA38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A9DA0u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    retVoid(ctx);
}
