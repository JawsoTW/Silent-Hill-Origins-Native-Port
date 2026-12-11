// 0x17E3B8 InitObject697A18(obj): zeroes obj+0 to +0x48 except +0x1C = 0x68F7A8 and +0x30 = 0x697A18 (two tables of
// methods; +0x30 written twice); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E3B8, InitObject697A18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 0x30, 0x6A32D0u);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x1C, 0x68F7A8u);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x30, 0x697A18u);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
