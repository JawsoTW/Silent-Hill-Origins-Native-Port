// 0x153808 ResetState153808(obj): resets a block of fields of obj (0 mostly, +0x9C = 1, +0xA8 = 3, +0xBC = 1) and the
// words at 0x3385EC / 0x3385F0; returns 3.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153808, ResetState153808, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x7C, 0);
    g.st32(obj + 0x84, 0);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x88, 0);
    g.st32(obj + 0x9C, 1);
    g.st32(obj + 0xA4, 0);
    g.st32(0x3385ECu, 0);
    g.st32(0x3385F0u, 0);
    g.st32(obj + 0xA8, 3);
    g.st32(obj + 0xBC, 1);
    g.st32(obj + 0xC0, 0);
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0xC4, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x70, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x4C, 0);
    ret(ctx, 3);
}
