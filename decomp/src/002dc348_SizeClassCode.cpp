// 0x2DC348 SizeClassCode (size): maps a power-of-two size to a small code, exactly as the game's table:
// 1, 2 -> 1; 4, 8 -> 2; 0x10, 0x20 -> 4; 0x40, 0x80 -> 8; 0x100, 0x200 -> 0x10; 0x400 .. 0x2000 -> 4; anything else -> 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DC348, SizeClassCode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    switch (arg(ctx, 0))
    {
    case 0x1: case 0x2: ret(ctx, 1); return;
    case 0x4: case 0x8: ret(ctx, 2); return;
    case 0x10: case 0x20: ret(ctx, 4); return;
    case 0x40: case 0x80: ret(ctx, 8); return;
    case 0x100: case 0x200: ret(ctx, 0x10); return;
    case 0x400: case 0x800: case 0x1000: case 0x2000: ret(ctx, 4); return;
    default: ret(ctx, 0); return;
    }
}
