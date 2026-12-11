// 0x27E380 ClearPluginEntry(object, index): the index-th 0x40-byte entry of the object's plugin table (plugin at
// object + the offset at gp - 0x7810, its entries at +4): frees its three buffers (+4, +0x10, +0x1C; RwEngineInstance
// free 0x7310D4) and zeroes it (0x3124F4 memset); returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27E380, ClearPluginEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t plugin = g.ld32(object + g.ld32(reg(ctx, 28) - 0x7810u));
    const uint32_t entry = g.ld32(plugin + 4u) + (arg(ctx, 1) << 6);
    for (uint32_t o : {0x04u, 0x10u, 0x1Cu})
    {
        const uint32_t buffer = g.ld32(entry + o);
        if (buffer != 0)
            call(rdram, ctx, runtime, g.ld32(0x7310D4u), {buffer});
    }
    call(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x40});
    return ret(ctx, object);
}
