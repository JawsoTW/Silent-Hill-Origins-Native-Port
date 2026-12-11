// 0x1FAAF0 BadAllocWhat(): bad_alloc::what(): the string "bad_alloc" at 0x6A2E00.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAAF0, BadAllocWhat, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0x6A2E00u);
}
