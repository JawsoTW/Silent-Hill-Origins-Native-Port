// 0x247990 DoNothing_247990(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x247990, DoNothing_247990, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
