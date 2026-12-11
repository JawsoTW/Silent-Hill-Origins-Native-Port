// 0x27F1F0 ClearPluginWords7804(object) (reached through a pointer; its funcs2 entry 0x27F1E0 starts with the tail
// of the function before): clears the three words at object + the plugin offset at gp - 0x7804 (+8, +0, +4, in the
// game's order). Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F1F0, ClearPluginWords7804, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    const uint32_t words = object + g.ld32(reg(ctx, 28) - 0x7804u);
    g.st32(words + 8u, 0);
    g.st32(words, 0);
    g.st32(words + 4u, 0);
    return ret(ctx, object);
}
