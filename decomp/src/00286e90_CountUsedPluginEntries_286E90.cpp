// 0x286E90 CountUsedPluginEntries(object): how many of the object's plugin entries (plugin at object + the offset at
// gp - 0x775C: count +0, 16-byte entries at +4) have their +0x0C word set. (The game's loop is unrolled four times.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x286E90, CountUsedPluginEntries_286E90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plugin = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x775Cu);
    const int32_t count = static_cast<int32_t>(g.ld32(plugin));
    uint32_t used = 0;
    if (count > 0)
    {
        const uint32_t entries = g.ld32(plugin + 4u);
        for (int32_t i = 0; i < count; ++i)
            if (g.ld32(entries + 0x0Cu + static_cast<uint32_t>(i) * 16u) != 0)
                ++used;
    }
    setReg(ctx, 3, used);
    return ret(ctx, used);
}
