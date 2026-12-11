// 0x25B7A8 RegisterPlugin5C1280(size, pluginID, constructCB, destructCB, copyCB) (RenderWare): adds a plugin to the
// plugin registry at 0x5C1280 with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID, constructCB,
// destructCB, copyCB). Returns the plugin's offset (or -1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B7A8, RegisterPlugin5C1280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    // the five arguments move up one register to make room for the registry
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7),
                   copy = reg64(ctx, 8);
    setReg64(ctx, 2, size); // the game's own copies, left for the callee
    setReg64(ctx, 3, pluginId);
    setReg64(ctx, 10, construct);
    setReg64(ctx, 11, destruct);
    setReg64(ctx, 4, 0x5C1280u);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, copy);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
