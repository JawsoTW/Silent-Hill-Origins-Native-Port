// 0x283C68 MaterialPluginStreamWrite(stream, data): writes the plugin data's three counts (+0x2C, +0x30, +0x34, 4
// bytes each, 0x249E08 RwStreamWrite) and, when +0x30 isn't 0, its table (0x24D6A8(stream, +0x38, base +0 + 2 *
// (+0x30) + 2 * (+0x34))); returns stream, or 0 when a write fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283C68, MaterialPluginStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), data = arg(ctx, 1);
    for (uint32_t o : {0x2Cu, 0x30u, 0x34u})
        if (call(rdram, ctx, runtime, 0x249E08u, {stream, data + o, 4}) == 0)
            return ret(ctx, 0);
    if (g.ld32(data + 0x30u) == 0)
        return ret(ctx, stream);
    const uint32_t table = g.ld32(data) + (g.ld32(data + 0x30u) << 1) + (g.ld32(data + 0x34u) << 1);
    const uint32_t written = call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(data + 0x38u), table});
    return ret(ctx, written != 0 ? stream : 0u);
}
