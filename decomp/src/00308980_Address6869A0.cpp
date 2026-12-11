// 0x308980 Address6869A0(): returns 0x6869A0 (the address of a game object).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x308980, Address6869A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6869A0u);
}
