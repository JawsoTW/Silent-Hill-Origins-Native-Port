// 0x1A8CC8 ClearStack_1A8CC8(stack): empties it (count +0x200 = 0) and returns it. The function list runs this entry
// on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8CC8, ClearStack_1A8CC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stack = arg(ctx, 0);
    g.st32(stack + 0x200u, 0);
    ret(ctx, stack);
}
