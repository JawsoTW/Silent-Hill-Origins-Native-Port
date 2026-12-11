// 0x2EDA08 PoolBlockAddress(id): if the word at 0x686280 is set, id itself; else the pool at 0x70E890 (block size
// +0x14, base +0xC, index bits u8 +8) gives base + (id & ((1 << bits) - 1)) * size.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EDA08, PoolBlockAddress, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = arg(ctx, 0);
    if (g.ld32(0x686280u) != 0)
        return ret(ctx, id);
    const uint32_t pool = 0x70E890u;
    const uint32_t bits = g.ld8(pool + 8), size = g.ld32(pool + 0x14), base = g.ld32(pool + 0xC);
    ret(ctx, (id & ((1u << (bits & 31)) - 1)) * size + base);
}
