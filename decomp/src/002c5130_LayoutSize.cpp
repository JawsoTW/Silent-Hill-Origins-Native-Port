// 0x2C5130 LayoutSize(desc): bytes for desc->+0x34 = a 0x120-byte parts (+ 32 * (a + 8)) and desc->+0x38 = b
// 0x4C-byte and 0x60-byte records (each of those two rounded up to 16).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C5130, LayoutSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    const uint32_t b = g.ld32(desc + 0x38), a = g.ld32(desc + 0x34);
    const uint32_t r4c = (b * 0x4Cu + 0xF) & ~0xFu, r60 = (b * 0x60u + 0xF) & ~0xFu;
    ret(ctx, a * 0x120u + ((a + 8) << 5) + r4c + r60);
}
