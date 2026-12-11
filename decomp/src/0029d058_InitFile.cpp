// 0x29D058 InitFile(obj, value): looks like a libio FILE (0xFBAD0000 is libio's magic): flags +0 = 0xFBAD0000 | mode,
// the other fields 0; returns 0xFBAD0000 (as the code leaves it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D058, InitFile, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st16(obj + 0x48, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj, value | 0xFBAD0000u);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x30, 0);
    ret(ctx, 0xFBAD0000u);
}
