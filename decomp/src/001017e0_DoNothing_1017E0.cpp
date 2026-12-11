// 0x1017E0 DoNothing_1017E0(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1017E0, DoNothing_1017E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
