// 0x27E428 GetPluginObjectFirstWord(object): the plugin pointer at object + (offset kept at gp - 0x7810); returns
// the first word it points to, or 0 when it is null.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27E428, GetPluginObjectFirstWord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7810u);
    setReg(ctx, 4, slot);
    const uint32_t plugin = g.ld32(slot);
    if (plugin == 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(plugin));
}
