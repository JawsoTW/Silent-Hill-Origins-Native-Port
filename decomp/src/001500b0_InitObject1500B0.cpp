// 0x1500B0 InitObject1500B0(obj): zeroes obj+0 to +0xA0 and puts the marker 0xDEADFACE in +0x6C, +0x70, +0x7C;
// returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1500B0, InitObject1500B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x3C, 0);
    g.st32(obj + 0x40, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x4C, 0);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x58, 0);
    g.st32(obj + 0x5C, 0);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x74, 0);
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0x84, 0);
    g.st32(obj + 0x88, 0);
    g.st32(obj + 0x8C, 0);
    g.st32(obj + 0x90, 0);
    g.st32(obj + 0x98, 0);
    g.st32(obj + 0x9C, 0);
    g.st32(obj + 0xA0, 0);
    g.st32(obj + 0x6C, 0xDEADFACEu);
    g.st32(obj + 0x70, 0xDEADFACEu);
    g.st32(obj + 0x7C, 0xDEADFACEu);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
