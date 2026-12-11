// 0x12BA50 UpdateBodyFlag_12BA50(obj): a method: UpdateFlag_126010 on the body +0x40 (funcs2 starts it 2 words early,
// a dead tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BA50, UpdateBodyFlag_12BA50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x126010u, {arg(ctx, 0) + 0x40});
    retVoid(ctx);
}
