// 0x24E560 RwPluginRegistryInitObject(registry, object) (RenderWare): runs each plugin's constructor (+0x20) as
// constructor(object, offset +0, size +4), plugins from the registry's first (+0x10) along next (+0x30). If one
// fails (NULL), runs the destructors (+0x24, same arguments) of the plugins before it, walking back along prev
// (+0x34), and returns NULL. Returns registry when all of them work.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24E560, RwPluginRegistryInitObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t registry = reg64(ctx, 4), object = reg64(ctx, 5);
    for (uint32_t plugin = g.ld32(static_cast<uint32_t>(registry) + 0x10u); plugin != 0;
         plugin = g.ld32(plugin + 0x30u))
    {
        const uint32_t constructor = g.ld32(plugin + 0x20u);
        setReg64(ctx, 4, object);
        setReg(ctx, 5, g.ld32(plugin));
        setReg(ctx, 6, g.ld32(plugin + 4u));
        call(rdram, ctx, runtime, constructor);
        if (reg64(ctx, 2) != 0)
            continue;
        for (uint32_t undo = g.ld32(plugin + 0x34u); undo != 0; undo = g.ld32(undo + 0x34u))
        {
            const uint32_t destructor = g.ld32(undo + 0x24u);
            setReg64(ctx, 4, object);
            setReg(ctx, 5, g.ld32(undo));
            setReg(ctx, 6, g.ld32(undo + 4u));
            call(rdram, ctx, runtime, destructor);
        }
        return ret(ctx, 0);
    }
    setReg64(ctx, 2, registry);
    ctx->pc = reg(ctx, 31);
}
