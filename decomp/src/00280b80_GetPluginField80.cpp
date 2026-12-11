// 0x280B80 GetPluginField80(object): the plugin pointer at object + (offset at gp - 0x77E8); its +0x80 word, or 0
// when it is null.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280B80, GetPluginField80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plugin = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    setReg(ctx, 4, plugin);
    if (plugin == 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(plugin + 0x80u));
}
