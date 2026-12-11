// 0x10F140 InitVtable68A2D0(obj): +0 = 0 and +4 = 0x68A2D0 (looks like a C++ object's table of methods); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F140, InitVtable68A2D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0, 0);
    g.st32(obj + 4, 0x68A2D0u);
    ret(ctx, obj);
}
