// 0x1A9410 Nothing_1A9410(): does nothing (an empty function in the game).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9410, Nothing_1A9410, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
