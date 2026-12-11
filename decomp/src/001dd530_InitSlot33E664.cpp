// 0x1DD530 InitSlot33E664(obj): the plugin constructor: if the offset at 0x33E664 is above 0, the slot at obj + it
// (offset read again for each store) gets +0 = 0xFF and +4, +8, +0xC, +0x10, +0x14, +0x1C, +0x2C, +0x18, +0x20 = 0.
// If the hook at 0x33E670 is not set yet it becomes obj+0x48's word. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD530, InitSlot33E664, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    if (static_cast<int32_t>(g.ld32(0x33E664u)) > 0)
    {
        g.st32(obj + g.ld32(0x33E664u), 0xFFu);
        for (const uint32_t off : {0x4u, 0x8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x2Cu, 0x18u, 0x20u})
            g.st32(obj + g.ld32(0x33E664u) + off, 0);
    }
    if (g.ld32(0x33E670u) == 0)
        g.st32(0x33E670u, g.ld32(obj + 0x48u));
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
