// 0x199440 DoNothing_199440(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199440, DoNothing_199440, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
