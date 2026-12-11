// 0x2C0328 PackedSize(desc): bytes for a block of desc->+8 16-byte items and desc->+0x10 - 1 0x28-byte records, each
// part rounded up to 16, plus a 0x30 header.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C0328, PackedSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    const uint32_t records = ((g.ld32(desc + 0x10) - 1) * 0x28u + 0xF) & ~0xFu;
    const uint32_t items = ((g.ld32(desc + 8) << 4) + 0xF) & ~0xFu;
    ret(ctx, records + 0x30 + items);
}
