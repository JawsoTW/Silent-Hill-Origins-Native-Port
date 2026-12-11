// 0x1A7320 ClearField1000(obj): obj+0x1000 = 0 after an empty wait loop of 256 turns (the loop does nothing here);
// returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7320, ClearField1000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x1000, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
