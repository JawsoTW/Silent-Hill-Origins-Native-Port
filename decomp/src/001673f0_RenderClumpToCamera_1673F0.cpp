// 0x1673F0 RenderClumpToCamera_1673F0(obj): when obj->+0x24 (a clump) is set: RwCameraClear (0x225070)(camera
// obj->+0x28, &black, 1), RwCameraBeginUpdate (0x224E88)(camera), func_1D8340 (0x1D8340)(), RpClumpRender
// (0x2550E0)(clump), RwCameraEndUpdate (0x224E68)(camera)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1673F0, RenderClumpToCamera_1673F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t clump = g.ld32(obj + 0x24);
    setReg(ctx, 2, clump);
    if (clump == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(frame.at(i), 0); // RwRGBA {0, 0, 0, 0}
    call(rdram, ctx, runtime, 0x225070u, {g.ld32(obj + 0x28), frame.at(0), 1});
    call(rdram, ctx, runtime, 0x224E88u, {g.ld32(obj + 0x28)});
    call(rdram, ctx, runtime, 0x1D8340u); // a0 left as RwCameraBeginUpdate left it
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(frame.at(0x10 + i), 0); // a second RwRGBA {0, 0, 0, 0}, not used
    call(rdram, ctx, runtime, 0x2550E0u, {g.ld32(obj + 0x24)});
    call(rdram, ctx, runtime, 0x224E68u, {g.ld32(obj + 0x28)});
    retVoid(ctx);
}
