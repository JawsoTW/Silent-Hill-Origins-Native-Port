// 0x24E5F8 RwPluginRegistryDeInitObject(registry, object) (RenderWare): calls each registered plugin's destructor
// (+0x24) with (object, offset (+0), size (+4)), walking the registry's entries (first +0x14, next +0x34). Returns
// registry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24E5F8, RwPluginRegistryDeInitObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t registry = reg64(ctx, 4), object = reg64(ctx, 5);
    for (uint32_t plugin = g.ld32(static_cast<uint32_t>(registry) + 0x14u); plugin != 0;
         plugin = g.ld32(plugin + 0x34u))
    {
        const uint32_t destructor = g.ld32(plugin + 0x24u);
        setReg(ctx, 2, destructor);
        setReg64(ctx, 4, object);
        setReg(ctx, 5, g.ld32(plugin));
        setReg(ctx, 6, g.ld32(plugin + 4u));
        call(rdram, ctx, runtime, destructor);
    }
    setReg64(ctx, 2, registry);
    ctx->pc = reg(ctx, 31);
}
