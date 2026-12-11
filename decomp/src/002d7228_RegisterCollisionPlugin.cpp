// 0x2D7228 RegisterCollisionPlugin(): registers a 4-byte atomic plugin, id 0x901 (RpAtomicRegisterPlugin
// 0x255E78(4, 0x901, constructor 0x2D7338, destructor 0x2D7350, copy 0x2D7358)), keeps its offset at gp-0x74D4 and
// puts 0x2D72F8 into the hook word 0x684058. Returns 1. 0x10-byte frame: ra +0.
// Reached only through a pointer; its funcs2 entry 0x2D7220 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D7228, RegisterCollisionPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 4, 4);
    setReg(ctx, 5, 0x901u);
    setReg(ctx, 6, 0x2D7338u);
    setReg(ctx, 7, 0x2D7350u);
    setReg(ctx, 8, 0x2D7358u);
    call(rdram, ctx, runtime, 0x255E78u);
    g.st32(reg(ctx, 28) - 0x74D4u, reg(ctx, 2));
    setReg(ctx, 3, 0x2D72F8u);
    g.st32(0x684058u, 0x2D72F8u);
    setReg64(ctx, 31, g.ld64(sp));
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
