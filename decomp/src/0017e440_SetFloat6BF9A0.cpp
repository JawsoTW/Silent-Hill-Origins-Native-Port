// 0x17E440 SetFloat6BF9A0(i, value in f12): float i of the table at 0x6BF9A0 = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E440, SetFloat6BF9A0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x6BF9A0u + arg(ctx, 0) * 4, farg(ctx, 0));
    retVoid(ctx);
}
