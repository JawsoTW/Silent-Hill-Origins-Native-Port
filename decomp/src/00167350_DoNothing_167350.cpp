// 0x167350 DoNothing_167350(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x167350, DoNothing_167350, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
