// 0x107A68 InitObject689BB0(obj): zeroes obj+0 to +0x34 except +0x2C = 1 and +0x38 = 0x689BB0 (a table of methods);
// returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107A68, InitObject689BB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x2C, 1);
    g.st32(obj + 0x38, 0x689BB0u);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x34, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
