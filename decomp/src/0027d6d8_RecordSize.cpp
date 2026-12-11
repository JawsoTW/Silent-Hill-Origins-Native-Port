// 0x27D6D8 RecordSize(record): 0x30 + 16 bytes for each of its halfword +0x1E entries, plus 2 bytes for each of its
// halfword +0x1C extras when flags (+0) bit 1 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27D6D8, RecordSize, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t record = arg(ctx, 0);
    uint32_t size = (static_cast<uint32_t>(g.ld16(record + 0x1Eu)) << 4) + 0x30u;
    setReg(ctx, 3, g.ld32(record) & 1u);
    setReg(ctx, 2, static_cast<uint32_t>(g.ld16(record + 0x1Eu)) << 4);
    if (g.ld32(record) & 1u)
    {
        setReg(ctx, 2, static_cast<uint32_t>(g.ld16(record + 0x1Cu)) << 1);
        size += static_cast<uint32_t>(g.ld16(record + 0x1Cu)) << 1;
    }
    setReg(ctx, 5, size);
    return ret(ctx, size);
}
