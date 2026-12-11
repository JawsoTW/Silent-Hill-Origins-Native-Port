// 0x307130 Address686910(): returns 0x686910 (the address of a game object).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x307130, Address686910, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x686910u);
}
