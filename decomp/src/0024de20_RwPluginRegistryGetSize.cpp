// 0x24DE20 RwPluginRegistryGetSize(registry, object) (RenderWare, the plugin stream size): adds up, for each plugin
// on the registry's list (first +0x10, next +0x30) that has a stream get-size callback (+0x14), 12 (a chunk
// header) + what callback(object, offset (+0), size (+4)) returns, when that is above 0. Returns the total.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24DE20, RwPluginRegistryGetSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 5);
    uint32_t total = 0;
    for (uint32_t plugin = g.ld32(arg(ctx, 0) + 0x10u); plugin != 0; plugin = g.ld32(plugin + 0x30u))
    {
        const uint32_t getSize = g.ld32(plugin + 0x14u);
        setReg(ctx, 2, getSize);
        setReg64(ctx, 4, object);
        if (getSize == 0)
            continue;
        setReg(ctx, 5, g.ld32(plugin));
        setReg(ctx, 6, g.ld32(plugin + 4u));
        call(rdram, ctx, runtime, getSize);
        const int64_t size = static_cast<int64_t>(reg64(ctx, 2));
        setReg(ctx, 2, total + 0xCu);
        if (size > 0)
            total = total + 0xCu + static_cast<uint32_t>(size);
    }
    ret(ctx, total);
}
