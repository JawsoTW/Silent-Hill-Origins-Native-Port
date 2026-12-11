// 0x25E558 GetPluginWord25E558(obj): the word at obj + the plugin offset kept at gp-0x7A04.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E558, GetPluginWord25E558, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7A04u)));
}
