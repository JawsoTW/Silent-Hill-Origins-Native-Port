// 0x24B650 ClearFlags20003(obj): clears bits 0x20003 of the flags word at +0xC; returns obj. (Name from what it does.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24B650, ClearFlags20003, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC, g.ld32(obj + 0xC) & ~0x20003u);
    ret(ctx, obj);
}
