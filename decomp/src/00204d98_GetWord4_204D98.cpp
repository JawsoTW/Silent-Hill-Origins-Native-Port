// 0x204D98 GetWord4_204D98(obj): the word at obj+4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204D98, GetWord4_204D98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, ld32(rdram, arg(ctx, 0) + 4u));
}
