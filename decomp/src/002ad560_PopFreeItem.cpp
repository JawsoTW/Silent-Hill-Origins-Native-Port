// 0x2AD560 PopFreeItem(owner): takes the last item of owner's free stack (pointers at owner->+0x38, count +0x3C),
// marks it as owner's (+0 = owner, 16-bit +4 = 0xFFFF) and returns it; 0 if the stack is empty.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AD560, PopFreeItem, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t count = g.ld32(owner + 0x3C);
    if (count == 0)
        return ret(ctx, 0);
    const uint32_t n = count - 1;
    const uint32_t stack = g.ld32(owner + 0x38);
    g.st32(owner + 0x3C, n);
    const uint32_t item = g.ld32(stack + n * 4);
    g.st32(item, owner);
    g.st16(item + 4, 0xFFFF);
    ret(ctx, item);
}
