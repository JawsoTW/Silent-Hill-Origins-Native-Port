// 0x25E7D8 GetPluginWord25E7D8(obj): the word at obj + the plugin offset kept at gp-0x7A00.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E7D8, GetPluginWord25E7D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7A00u)));
}
