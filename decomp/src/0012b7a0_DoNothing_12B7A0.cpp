// 0x12B7A0 DoNothing_12B7A0(): an empty method (funcs2 starts it 2 words early, a dead tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B7A0, DoNothing_12B7A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
