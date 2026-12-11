// 0x179C80 RenderAll_179C80(obj, camera): SetGlobal338850To1 (0x17D120), then for each node of the list obj->+0xC
// (next +0xB4, read first) that BeginCameraAt_178AC8 (0x178AC8)(node, camera) accepts: func_1D8340 (0x1D8340), the
// pass for its mode +0xC0 (jump table 0x696E20: 0 RenderWithFog_1794D0 (0x1794D0)(node, camera), 2 / 5 func_178FF0
// (0x178FF0)(node, camera), 3 / 4 func_1792E8 (0x1792E8)(node, camera, 1 / 0), others nothing), func_1D8340,
// RenderPass_179558 (0x179558)(node, camera), UpdateAll_146880 (0x146880)(camera), func_1E43B0 (0x1E43B0)(camera),
// func_1D8340 and ReleaseFlagC_178B50 (0x178B50)(node, camera).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x179C80, RenderAll_179C80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), camera = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x17D120u);
    for (uint32_t node = g.ld32(obj + 0xC); node != 0;)
    {
        const uint32_t next = g.ld32(node + 0xB4);
        if (call(rdram, ctx, runtime, 0x178AC8u, {node, camera}) != 0)
        {
            call(rdram, ctx, runtime, 0x1D8340u);
            const uint32_t mode = g.ld32(node + 0xC0);
            setReg(ctx, 3, mode);
            setReg(ctx, 2, 0x690000u);
            if (mode < 6)
            {
                setReg(ctx, 2, 0x696E20u);
                setReg(ctx, 3, 0x696E20u + mode * 4);
                setReg(ctx, 4, g.ld32(0x696E20u + mode * 4)); // the jr target, still in a0
            }
            switch (mode)
            {
            case 0: call(rdram, ctx, runtime, 0x1794D0u, {node, camera}); break;
            case 2:
            case 5: call(rdram, ctx, runtime, 0x178FF0u, {node, camera}); break;
            case 3: call(rdram, ctx, runtime, 0x1792E8u, {node, camera, 1}); break;
            case 4: call(rdram, ctx, runtime, 0x1792E8u, {node, camera, 0}); break;
            default: break;
            }
            call(rdram, ctx, runtime, 0x1D8340u);
            call(rdram, ctx, runtime, 0x179558u, {node, camera});
            call(rdram, ctx, runtime, 0x146880u, {camera});
            call(rdram, ctx, runtime, 0x1E43B0u, {camera});
            call(rdram, ctx, runtime, 0x1D8340u);
            call(rdram, ctx, runtime, 0x178B50u, {node, camera});
        }
        node = next;
    }
    retVoid(ctx);
}
