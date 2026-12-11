// 0x274838 SetState2Return0(object): object->+0x3C = 2; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274838, SetState2Return0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 3, 2);
    g.st32(arg(ctx, 0) + 0x3Cu, 2);
    return ret(ctx, 0);
}
