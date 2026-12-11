// 0x2D8520 InstallCollisionHook(): puts the handler 0x2D8540 into the hook word 0x684080 and sets the flag at
// gp-0x74C4. Returns 1.
// Reached only through a pointer; its funcs2 entry 0x2D8518 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D8520, InstallCollisionHook, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x684080u, 0x2D8540u);
    g.st32(reg(ctx, 28) - 0x74C4u, 1);
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
