// 0x2BDD88 ResetStream2BDD88(obj): zeroes 26 fields of obj (+4 to +0x108); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2BDD88, ResetStream2BDD88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x108, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x5C, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x8C, 0);
    g.st32(obj + 0xB0, 0);
    g.st32(obj + 0xBC, 0);
    g.st32(obj + 0xEC, 0);
    g.st32(obj + 0xE0, 0);
    g.st32(obj + 0xD4, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xA4, 0);
    g.st32(obj + 0x98, 0);
    g.st32(obj + 0x78, 0);
    g.st32(obj + 0x84, 0);
    g.st32(obj + 0xF4, 0);
    g.st32(obj + 0xFC, 0);
    g.st32(obj + 0xF8, 0);
    g.st32(obj + 0x100, 0);
    g.st32(obj + 0x104, 0);
    retVoid(ctx);
}
