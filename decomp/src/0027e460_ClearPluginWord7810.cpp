// 0x27E460 ClearPluginWord7810(object) (reached through a pointer; its funcs2 entry 0x27E450 starts with the tail of
// the function before): the delta morph plugin's constructor for a geometry: clears the word at object + the plugin
// offset at gp - 0x7810 (the morph data pointer). Returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27E460, ClearPluginWord7810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    g.st32(object + g.ld32(reg(ctx, 28) - 0x7810u), 0);
    return ret(ctx, object);
}
