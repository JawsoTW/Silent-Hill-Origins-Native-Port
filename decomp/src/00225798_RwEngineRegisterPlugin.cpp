// 0x225798 RwEngineRegisterPlugin(size, pluginID, constructCB, destructCB) (RenderWare): adds a plugin to the
// engine's plugin registry (0x5C02E8) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, NULL). Returns the plugin's offset (or -1).
#include "ps2x_decomp.h"

namespace
{
    const uint32_t kEngineRegistry = 0x5C02E8u;
}

PS2X_DECOMP(0x225798, RwEngineRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7);
    setReg64(ctx, 4, kEngineRegistry);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, 0); // no copy callback
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31);
}
