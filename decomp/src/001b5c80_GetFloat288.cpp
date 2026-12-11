// 0x1B5C80 GetFloat288(obj): returns the float +0x288
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5C80, GetFloat288, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    fret(ctx, g.ldf(arg(ctx, 0) + 0x288u));
}
