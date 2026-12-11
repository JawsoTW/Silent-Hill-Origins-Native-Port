// 0x307200 Nothing307200 (): does nothing (an empty function)
#include "decomp_d.h"

PS2X_DECOMP(0x307200, Nothing307200, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
