// 0x24DDB0 RwPluginRegistryInvokeRights(registry, pluginID, object, extra) (RenderWare): finds the plugin with that
// id on the registry's list (first +0x10, next +0x30, id +8; compared as whole registers) and calls its rights
// callback (+0x1C)(object, offset (+0), size (+4), extra). Returns registry when the callback returned nonzero;
// NULL when it returned 0 or there is no such plugin or callback.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24DDB0, RwPluginRegistryInvokeRights, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t registry = reg64(ctx, 4), pluginId = reg64(ctx, 5), object = reg64(ctx, 6);
    setReg64(ctx, 3, pluginId);
    setReg64(ctx, 4, object);
    uint32_t plugin = g.ld32(static_cast<uint32_t>(registry) + 0x10u);
    while (plugin != 0 && sext(g.ld32(plugin + 8u)) != pluginId)
        plugin = g.ld32(plugin + 0x30u);
    if (plugin == 0)
        return ret(ctx, 0);
    const uint32_t rights = g.ld32(plugin + 0x1Cu);
    if (rights == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, rights);
    setReg(ctx, 6, g.ld32(plugin + 4u));
    setReg(ctx, 5, g.ld32(plugin));
    call(rdram, ctx, runtime, rights);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : registry);
    ctx->pc = reg(ctx, 31);
}
