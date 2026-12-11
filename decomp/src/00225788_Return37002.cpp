// 0x225788 Return37002(): returns 0x37002 (a constant; what it means is not known yet).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225788, Return37002, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x37002u);
}
