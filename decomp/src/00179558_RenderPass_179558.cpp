// 0x179558 RenderPass_179558(obj, x): in mode 4 (obj->+0xC0) with fog: EnableFog_1795E8 (0x1795E8)(obj) and fog colour
// 0 (SetRenderState at 0x730FE8 (0xF, 0)); then func_1DC6E8 (0x1DC6E8)(1); in mode 4 also CallHook730FE8_179660
// (0x179660)(obj); then func_1605E0 (0x1605E0)(x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x179558, RenderPass_179558, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), x = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    if (g.ld32(obj + 0xC0) == 4)
    {
        call(rdram, ctx, runtime, 0x1795E8u);
        setReg(ctx, 3, 0x730000u);
        const uint32_t setRenderState = g.ld32(0x730FE8u);
        setReg(ctx, 2, setRenderState);
        call(rdram, ctx, runtime, setRenderState, {0xF, 0});
    }
    call(rdram, ctx, runtime, 0x1DC6E8u, {1});
    if (g.ld32(obj + 0xC0) == 4)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x179660u);
    }
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x1605E0u);
    retVoid(ctx);
}
