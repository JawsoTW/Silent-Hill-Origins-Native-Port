// 0x27F4E0 Return1_27F4E0(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F4E0, Return1_27F4E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
